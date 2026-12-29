/* Every dino species handler pointer (species record +4, copied to dino +0x3C)
 * must be present in the indirect-call dispatch table. A missing entry makes
 * dispatch_far return without running the handler, so the animation table
 * pointer at dino +0x34 stays 0000:0000.
 *
 * Linear addresses are seg*16+off for the far pointers in the species table
 * at ds:0x453A, stride 0x1A, 19 species.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const struct { const char *name; unsigned addr; } species[] = {
    {"Albertosaurus", 0x15764},
    {"Allosaurus", 0x1590A},
    {"Ankylosaurus", 0x15ABA},
    {"Apatosaurus", 0x16DD5},
    {"Coelophysis", 0x15BE6},
    {"Corythosaurus", 0x15CBF},
    {"Deinonychus", 0x169B3},
    {"Diplodocus", 0x15E16},
    {"Edmontosaurus", 0x15F9E},
    {"Hadrosaurus", 0x16B49},
    {"Hypsilophodon", 0x16A9A},
    {"Iguanodon", 0x16C7B},
    {"Ornithomimus", 0x16FF2},
    {"Panaplosaurus", 0x160F9},
    {"Pentaceratops", 0x161C8},
    {"Saurolophus", 0x163B8},
    {"Stegosaurus", 0x16527},
    {"Triceratops", 0x16897},
    {"Tyrannosaurus", 0x16692},
};

int main(void)
{
    FILE *f = fopen("src/recomp/gen/recomp_dispatch.c", "r");
    if (!f) {
        perror("src/recomp/gen/recomp_dispatch.c");
        return 1;
    }
    char *buf = NULL;
    size_t n = 0, cap = 0;
    int c;
    while ((c = fgetc(f)) != EOF) {
        if (n + 1 >= cap) {
            cap = cap ? cap * 2 : 4096;
            buf = realloc(buf, cap);
            if (!buf) return 1;
        }
        buf[n++] = (char)c;
    }
    fclose(f);
    if (!buf) return 1;
    buf[n] = 0;

    int decl = -1, ndisp = -1, entries = 0;
    const char *p = strstr(buf, "static const DispEntry g_disp[");
    if (p) decl = atoi(p + strlen("static const DispEntry g_disp["));
    p = strstr(buf, "#define N_DISP ");
    if (p) ndisp = atoi(p + strlen("#define N_DISP "));
    for (p = buf; (p = strstr(p, "{0x")) != NULL; p += 3) {
        const char *q = p + 3;
        while ((*q >= '0' && *q <= '9') || (*q >= 'A' && *q <= 'F') || (*q >= 'a' && *q <= 'f')) q++;
        if (*q == ',') entries++;
    }

    int rc = 0;
    if (decl != entries || ndisp != entries) {
        fprintf(stderr, "dispatch table size mismatch: declared %d, N_DISP %d, entries %d\n", decl, ndisp, entries);
        rc = 1;
    }
    for (size_t i = 0; i < sizeof species / sizeof species[0]; i++) {
        char key[16];
        snprintf(key, sizeof key, "{0x%05X,", species[i].addr);
        if (!strstr(buf, key)) {
            fprintf(stderr, "species %zu %s handler %05X is not in the dispatch table\n",
                    i, species[i].name, species[i].addr);
            rc = 1;
        }
    }
    if (rc == 0)
        printf("species dispatch: all %zu species handlers resolve, table %d entries\n",
               sizeof species / sizeof species[0], entries);
    free(buf);
    return rc;
}
