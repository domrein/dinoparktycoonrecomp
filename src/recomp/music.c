/*
 * music.c - an XMI player, for the sequences the game registers with AIL.
 *
 * XMI is IFF: a `FORM XDIR` holding a count, then a `CAT XMID` of one
 * `FORM XMID` per sequence, each with a `TIMB` of patches and an `EVNT` of
 * events. Chunk lengths are big-endian and padded to even.
 *
 * The event stream is MIDI with two differences, and both matter here:
 *
 *   - Delays are a run of bytes below 0x80 whose values add up, chaining while
 *     each is 0x7F. Not the variable-length quantity MIDI files use.
 *   - Note-on carries a DURATION after the velocity, and there is no note-off
 *     in the stream at all. The player owes every note its own note-off, which
 *     is why the events are collected and sorted rather than streamed: the
 *     note-off belongs at a tick the stream has not reached yet.
 *
 * Timing is a fixed 120 ticks per second. That is what the Miles player ran at,
 * and XMI files are written for it; the tempo meta events some of them carry
 * are not what set the rate. DINO_MUSIC_HZ overrides it if a piece sounds off.
 */
#include "music.h"
#include "settings.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TICKS_PER_SEC 120
#define MAX_EVENTS    16384

typedef struct { uint32_t tick; uint32_t order; uint8_t msg[3]; } Ev;

static Ev      *g_ev;
static unsigned g_ev_n;

/* ---- IFF walking ------------------------------------------------------- */

static uint32_t be32(const uint8_t *p)
{
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) |
           ((uint32_t)p[2] << 8)  | p[3];
}

/* The first chunk with this tag, anywhere inside [p, end). FORM, CAT and LIST
 * carry a four-character type before their contents; everything else is a leaf.
 * Depth is bounded because a malformed file must not recurse forever. */
static const uint8_t *find_chunk(const uint8_t *p, const uint8_t *end,
                                 const char *tag, uint32_t *out_len, int depth)
{
    while (p + 8 <= end && depth < 8) {
        uint32_t len = be32(p + 4);
        const uint8_t *body = p + 8;
        if (len > (uint32_t)(end - body)) len = (uint32_t)(end - body);

        if (!memcmp(p, tag, 4)) { *out_len = len; return body; }

        if (!memcmp(p, "FORM", 4) || !memcmp(p, "CAT ", 4) ||
            !memcmp(p, "LIST", 4)) {
            const uint8_t *hit = find_chunk(body + 4, body + len, tag,
                                            out_len, depth + 1);
            if (hit) return hit;
        }
        p = body + len + (len & 1);           /* chunks pad to even */
    }
    return NULL;
}

/* ---- the event stream -------------------------------------------------- */

static uint32_t varlen(const uint8_t **pp, const uint8_t *end)
{
    uint32_t v = 0;
    while (*pp < end) {
        uint8_t b = *(*pp)++;
        v = (v << 7) | (b & 0x7F);
        if (!(b & 0x80)) break;
    }
    return v;
}

static void emit(uint32_t tick, uint8_t a, uint8_t b, uint8_t c)
{
    if (g_ev_n >= MAX_EVENTS) return;
    Ev *e = &g_ev[g_ev_n];
    e->tick = tick;
    e->order = g_ev_n;
    e->msg[0] = a; e->msg[1] = b; e->msg[2] = c;
    g_ev_n++;
}

static int ev_cmp(const void *a, const void *b)
{
    const Ev *x = a, *y = b;
    if (x->tick != y->tick) return x->tick < y->tick ? -1 : 1;
    /* Stable: a note-off generated for an earlier note must not overtake the
     * note-on of a later one at the same tick. */
    return x->order < y->order ? -1 : 1;
}

static int parse_evnt(const uint8_t *p, const uint8_t *end)
{
    uint32_t tick = 0;
    g_ev_n = 0;

    while (p < end) {
        /* Delay: values below 0x80 accumulate, chaining while each is 0x7F. */
        while (p < end && *p < 0x80) {
            uint8_t b = *p++;
            tick += b;
            if (b < 0x7F) break;
        }
        if (p >= end) break;

        uint8_t st = *p++;
        if (st == 0xFF) {                              /* meta */
            if (p >= end) break;
            uint8_t type = *p++;
            uint32_t len = varlen(&p, end);
            if (type == 0x2F) break;                   /* end of track */
            if (len > (uint32_t)(end - p)) break;
            p += len;
        } else if (st == 0xF0 || st == 0xF7) {         /* sysex */
            uint32_t len = varlen(&p, end);
            if (len > (uint32_t)(end - p)) break;
            p += len;
        } else if ((st & 0xF0) == 0x90) {              /* note on + duration */
            if (p + 2 > end) break;
            uint8_t note = *p++, vel = *p++;
            uint32_t dur = varlen(&p, end);
            emit(tick, st, note, vel);
            emit(tick + dur, (uint8_t)(0x80 | (st & 0x0F)), note, 0);
        } else if (st >= 0x80) {                       /* other channel voice */
            int n = ((st & 0xF0) == 0xC0 || (st & 0xF0) == 0xD0) ? 1 : 2;
            if (p + n > end) break;
            emit(tick, st, p[0], n > 1 ? p[1] : 0);
            p += n;
        } else {
            break;                                     /* not a status byte */
        }
    }

    if (g_ev_n) qsort(g_ev, g_ev_n, sizeof *g_ev, ev_cmp);
    return g_ev_n > 0;
}

static uint8_t *g_keep;
static size_t g_keep_len;

static void remember_xmi(const uint8_t *data, size_t len)
{
    if (!data || !len || data == g_keep) return;
    uint8_t *n = (uint8_t *)realloc(g_keep, len);
    if (!n) return;
    memcpy(n, data, len);
    g_keep = n;
    g_keep_len = len;
}

#ifdef _WIN32
#include <windows.h>
#include <mmsystem.h>

static HMIDIOUT g_midi;
static HANDLE   g_thread;
static volatile LONG g_stop;

static void all_notes_off(void)
{
    if (!g_midi) return;
    for (int ch = 0; ch < 16; ch++) {
        midiOutShortMsg(g_midi, (DWORD)(0xB0 | ch) | (123u << 8));  /* all notes off */
        midiOutShortMsg(g_midi, (DWORD)(0xB0 | ch) | (121u << 8));  /* reset controllers */
    }
}

static DWORD WINAPI player(LPVOID unused)
{
    (void)unused;
    int hz = TICKS_PER_SEC;
    { const char *e = getenv("DINO_MUSIC_HZ"); if (e && atoi(e) > 0) hz = atoi(e); }

    /* Sleep to absolute deadlines from one start time rather than to a delta
     * per event: a few hundred events of rounding is audible drift otherwise. */
    DWORD t0 = GetTickCount();
    for (unsigned i = 0; i < g_ev_n && !g_stop; i++) {
        DWORD due = t0 + (DWORD)((uint64_t)g_ev[i].tick * 1000 / (unsigned)hz);
        for (;;) {
            DWORD now = GetTickCount();
            if (g_stop || (long)(now - due) >= 0) break;
            DWORD wait = due - now;
            Sleep(wait > 20 ? 20 : wait);
        }
        if (g_stop) break;
        const uint8_t *m = g_ev[i].msg;
        midiOutShortMsg(g_midi, (DWORD)m[0] | ((DWORD)m[1] << 8) | ((DWORD)m[2] << 16));
    }
    all_notes_off();
    return 0;
}

void music_stop(void)
{
    if (g_thread) {
        InterlockedExchange(&g_stop, 1);
        WaitForSingleObject(g_thread, 2000);
        CloseHandle(g_thread);
        g_thread = NULL;
    }
    all_notes_off();
}

int music_play_xmi(const uint8_t *data, size_t len)
{
    remember_xmi(data, len);
    if (!settings_music()) return 0;

    music_stop();

    uint32_t elen = 0;
    const uint8_t *evnt = find_chunk(data, data + len, "EVNT", &elen, 0);
    if (!evnt) return 0;

    if (!g_ev) { g_ev = calloc(MAX_EVENTS, sizeof *g_ev); if (!g_ev) return 0; }
    if (!parse_evnt(evnt, evnt + elen)) return 0;

    if (!g_midi && midiOutOpen(&g_midi, MIDI_MAPPER, 0, 0, CALLBACK_NULL) != MMSYSERR_NOERROR) {
        g_midi = NULL;
        fprintf(stderr, "[music] no MIDI output available\n");
        return 0;
    }

    InterlockedExchange(&g_stop, 0);
    g_thread = CreateThread(NULL, 0, player, NULL, 0, NULL);
    if (!g_thread) return 0;

    fprintf(stderr, "[music] %u events, %u ticks\n",
            g_ev_n, g_ev_n ? g_ev[g_ev_n - 1].tick : 0);
    return 1;
}

void music_sync(void)
{
    if (!settings_music()) { music_stop(); return; }
    if (!g_thread && g_keep) music_play_xmi(g_keep, g_keep_len);
}

#elif defined(__APPLE__)   /* Mac: the same events, out of the system General MIDI synth */

#include <AudioToolbox/AudioToolbox.h>
#include <pthread.h>
#include <stdatomic.h>
#include <time.h>

static AudioUnit        g_synth;
static AudioUnit        g_out;
static pthread_t        g_thread;
static int              g_live;
static atomic_int       g_stop;

static void all_notes_off(void)
{
    if (!g_synth) return;
    for (int ch = 0; ch < 16; ch++) {
        MusicDeviceMIDIEvent(g_synth, (UInt32)(0xB0 | ch), 123, 0, 0);
        MusicDeviceMIDIEvent(g_synth, (UInt32)(0xB0 | ch), 121, 0, 0);
    }
}

static void *player(void *unused)
{
    (void)unused;
    int hz = TICKS_PER_SEC;
    { const char *e = getenv("DINO_MUSIC_HZ"); if (e && atoi(e) > 0) hz = atoi(e); }

    struct timespec t0;
    clock_gettime(CLOCK_MONOTONIC, &t0);
    for (unsigned i = 0; i < g_ev_n && !atomic_load(&g_stop); i++) {
        uint64_t due = (uint64_t)g_ev[i].tick * 1000000000ull / (unsigned)hz;
        for (;;) {
            if (atomic_load(&g_stop)) break;
            struct timespec now;
            clock_gettime(CLOCK_MONOTONIC, &now);
            int64_t elapsed = (now.tv_sec - t0.tv_sec) * 1000000000ll +
                              (now.tv_nsec - t0.tv_nsec);
            if (elapsed >= (int64_t)due) break;
            uint64_t wait = due - (uint64_t)elapsed;
            if (wait > 20000000ull) wait = 20000000ull;
            struct timespec ts;
            ts.tv_sec = (time_t)(wait / 1000000000ull);
            ts.tv_nsec = (long)(wait % 1000000000ull);
            nanosleep(&ts, NULL);
        }
        if (atomic_load(&g_stop)) break;
        const uint8_t *m = g_ev[i].msg;
        MusicDeviceMIDIEvent(g_synth, m[0], m[1], m[2], 0);
    }
    return NULL;
}

static int open_synth(void)
{
    if (g_out) return 1;

    AudioComponentDescription od;
    memset(&od, 0, sizeof od);
    od.componentType = kAudioUnitType_Output;
    od.componentSubType = kAudioUnitSubType_DefaultOutput;
    od.componentManufacturer = kAudioUnitManufacturer_Apple;
    AudioComponent oc = AudioComponentFindNext(NULL, &od);
    if (!oc) {
        fprintf(stderr, "[music] no default output\n");
        return 0;
    }

    static const OSType subs[] = {
        kAudioUnitSubType_DLSSynth, kAudioUnitSubType_MIDISynth
    };
    static const char *names[] = { "DLS", "MIDI" };
    for (int i = 0; i < 2; i++) {
        AudioComponentDescription sd;
        memset(&sd, 0, sizeof sd);
        sd.componentType = kAudioUnitType_MusicDevice;
        sd.componentSubType = subs[i];
        sd.componentManufacturer = kAudioUnitManufacturer_Apple;
        AudioComponent sc = AudioComponentFindNext(NULL, &sd);
        if (!sc) continue;

        AudioUnit synth = NULL, out = NULL;
        if (AudioComponentInstanceNew(sc, &synth) != noErr) continue;
        if (AudioComponentInstanceNew(oc, &out) != noErr) {
            AudioComponentInstanceDispose(synth);
            continue;
        }
        AudioUnitConnection conn;
        conn.sourceAudioUnit = synth;
        conn.sourceOutputNumber = 0;
        conn.destInputNumber = 0;
        if (AudioUnitSetProperty(out, kAudioUnitProperty_MakeConnection,
                                 kAudioUnitScope_Input, 0, &conn, sizeof conn) != noErr
            || AudioUnitInitialize(synth) != noErr
            || AudioUnitInitialize(out) != noErr
            || AudioOutputUnitStart(out) != noErr) {
            AudioComponentInstanceDispose(out);
            AudioComponentInstanceDispose(synth);
            continue;
        }
        g_synth = synth;
        g_out = out;
        fprintf(stderr, "[music] %s synth\n", names[i]);
        return 1;
    }
    fprintf(stderr, "[music] no MIDI synth available\n");
    return 0;
}

void music_stop(void)
{
    if (g_live) {
        atomic_store(&g_stop, 1);
        pthread_join(g_thread, NULL);
        g_live = 0;
    }
    all_notes_off();
}

int music_play_xmi(const uint8_t *data, size_t len)
{
    remember_xmi(data, len);
    if (!settings_music()) return 0;

    music_stop();

    uint32_t elen = 0;
    const uint8_t *evnt = find_chunk(data, data + len, "EVNT", &elen, 0);
    if (!evnt) return 0;

    if (!g_ev) { g_ev = calloc(MAX_EVENTS, sizeof *g_ev); if (!g_ev) return 0; }
    if (!parse_evnt(evnt, evnt + elen)) return 0;
    if (!open_synth()) return 0;

    atomic_store(&g_stop, 0);
    if (pthread_create(&g_thread, NULL, player, NULL) != 0) return 0;
    g_live = 1;

    fprintf(stderr, "[music] %u events, %u ticks\n",
            g_ev_n, g_ev_n ? g_ev[g_ev_n - 1].tick : 0);
    return 1;
}

void music_sync(void)
{
    if (!settings_music()) { music_stop(); return; }
    if (!g_live && g_keep) music_play_xmi(g_keep, g_keep_len);
}

#else   /* Linux and other SDL hosts: no MIDI synth yet, so no music */

/* The game still hands over every XMI, and it is still kept so a later
 * backend can replay it from music_sync(). Nothing is played: the calls
 * return what the other hosts return when no synth can be opened. */

void music_stop(void)
{
}

int music_play_xmi(const uint8_t *data, size_t len)
{
    static int warned;
    remember_xmi(data, len);
    if (!settings_music()) return 0;
    if (!warned) {
        fprintf(stderr, "[music] no MIDI backend on this platform; music is silent\n");
        warned = 1;
    }
    return 0;
}

void music_sync(void)
{
}

#endif
