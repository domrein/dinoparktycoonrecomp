/*
 * music.h - play the XMI the game hands to Miles AIL.
 *
 * DinoPark drives Miles through INT 66h and registers a sequence with function
 * 0x704, whose argument turned out to be the loaded file itself -- the trace
 * showed `FORM....XDIR` sitting at the far pointer it passed. That is enough to
 * play: hand the bytes here and they go out of the host's MIDI port.
 *
 * Windows sends the events to the MIDI mapper. Mac sends them to the system
 * DLS synth. DINO_MUSIC=0 leaves the game silent either way.
 */
#ifndef DINO_MUSIC_H
#define DINO_MUSIC_H

#include <stddef.h>
#include <stdint.h>

/* Take a copy of an XMI and start playing its first sequence. Any sequence
 * already playing is stopped. Returns 1 if playback started. */
int  music_play_xmi(const uint8_t *data, size_t len);

/* Silence the output and stop the player. */
void music_stop(void);

/* Start or stop to match the title-screen music switch. */
void music_sync(void);

#endif
