/* dos_open_mode_test.c - INT 21h/3Dh must honour the access mode in AL.
 *
 * Saving a game over an existing dinosg.NNN opens it for writing (AL=1 or 2)
 * and then writes. When every open used "rb", those writes wrote nothing and
 * the save never reached disk. */
#include "cpu.h"
#include "runtime16.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static int fails;
#define CHECK(c, msg) do { if (!(c)) { printf("FAIL: %s\n", msg); fails++; } } while (0)

static void put_name(CPU *cpu, uint16_t seg, uint16_t off, const char *s)
{
    uint32_t a = ((uint32_t)seg << 4) + off;
    memcpy(&cpu->mem[a], s, strlen(s) + 1);
}

static int dos_open(CPU *cpu, uint8_t mode, const char *name)
{
    cpu->ah = 0x3D; cpu->al = mode;
    cpu->ds = 0x2000; cpu->dx = 0x0100;
    put_name(cpu, cpu->ds, cpu->dx, name);
    cpu->flags = 0;
    dos_int21(cpu);
    if (cpu->flags & 1) return -1;
    return cpu->ax;
}

static void dos_write(CPU *cpu, int fh, const char *data, uint16_t n)
{
    cpu->ah = 0x40; cpu->bx = (uint16_t)fh; cpu->cx = n;
    cpu->ds = 0x2000; cpu->dx = 0x0200;
    memcpy(&cpu->mem[((uint32_t)cpu->ds << 4) + cpu->dx], data, n);
    dos_int21(cpu);
}

static void dos_close(CPU *cpu, int fh)
{
    cpu->ah = 0x3E; cpu->bx = (uint16_t)fh;
    dos_int21(cpu);
}

static void dos_read(CPU *cpu, int fh, uint16_t n)
{
    cpu->ah = 0x3F; cpu->bx = (uint16_t)fh; cpu->cx = n;
    cpu->ds = 0x2000; cpu->dx = 0x0300;
    dos_int21(cpu);
}

static void make_file(const char *name, const char *content)
{
    FILE *f = fopen(name, "wb");
    fwrite(content, 1, strlen(content), f);
    fclose(f);
}

static void read_file(const char *name, char *out, size_t n)
{
    FILE *f = fopen(name, "rb");
    size_t got = f ? fread(out, 1, n - 1, f) : 0;
    out[got] = 0;
    if (f) fclose(f);
}

int main(void)
{
    char dir[] = "/tmp/dos_open_mode_XXXXXX";
    if (!mkdtemp(dir) || chdir(dir)) { perror("tmpdir"); return 1; }

    CPU cpu;
    memset(&cpu, 0, sizeof cpu);
    if (cpu_alloc_mem(&cpu)) return 1;

    char buf[64];

    /* Read/write open, as the save code does for an existing slot. */
    make_file("dinosg.000", "DINOSGpetet-old-tail");
    int fh = dos_open(&cpu, 2, "dinosg.000");
    CHECK(fh >= 5, "read/write open succeeds");
    dos_write(&cpu, fh, "DINOSGsaved", 11);
    dos_close(&cpu, fh);
    read_file("dinosg.000", buf, sizeof buf);
    CHECK(strncmp(buf, "DINOSGsaved", 11) == 0, "read/write open lets writes reach the file");
    CHECK(strcmp(buf, "DINOSGsaved-old-tail") == 0, "open for read/write does not truncate");

    /* Write-only open. */
    make_file("dinosg.001", "DINOSGpetet");
    fh = dos_open(&cpu, 1, "dinosg.001");
    CHECK(fh >= 5, "write-only open succeeds");
    dos_write(&cpu, fh, "DINOSGother", 11);
    dos_close(&cpu, fh);
    read_file("dinosg.001", buf, sizeof buf);
    CHECK(strcmp(buf, "DINOSGother") == 0, "write-only open lets writes reach the file");

    /* Read-only open still reads, and a write to it changes nothing. */
    make_file("dinosg.002", "DINOSGkeepme");
    fh = dos_open(&cpu, 0, "dinosg.002");
    CHECK(fh >= 5, "read-only open succeeds");
    dos_read(&cpu, fh, 12);
    CHECK(cpu.ax == 12 && memcmp(&cpu.mem[((uint32_t)0x2000 << 4) + 0x0300], "DINOSGkeepme", 12) == 0,
          "read-only open reads the file");
    dos_write(&cpu, fh, "XXXXXXXXXXXX", 12);
    dos_close(&cpu, fh);
    read_file("dinosg.002", buf, sizeof buf);
    CHECK(strcmp(buf, "DINOSGkeepme") == 0, "write to a read-only handle leaves the file alone");

    /* Missing file still fails. */
    CHECK(dos_open(&cpu, 2, "nosuch.000") < 0, "opening a missing file fails");

    cpu_free(&cpu);
    unlink("dinosg.000"); unlink("dinosg.001"); unlink("dinosg.002");
    chdir("/"); rmdir(dir);
    if (fails) { printf("dos_open_mode_test: %d failure(s)\n", fails); return 1; }
    printf("dos_open_mode_test: ok\n");
    return 0;
}
