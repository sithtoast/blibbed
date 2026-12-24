// Scripted input for tests, timed in drawn frames. Does nothing unless DOOM_BLOOD_REPLAY is set:
//   "60 down 13, 63 up 13, 200 shot /tmp/a.ppm, 210 quit"
// Key numbers are SDL key codes, in decimal or 0x form.
#include "host.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void I_Quit(void);
static const char *next;
static long frame;
static int ready;

static int peek(long *at, char *verb, char *arg, int *used) {
    if (!ready) { next = getenv("DOOM_BLOOD_REPLAY"); ready = 1; }
    if (!next) return 0;
    arg[0] = 0;
    return sscanf(next, " %ld %15[a-z] %255[^,]%n", at, verb, arg, used) >= 2;
}

static void step(void) { next = strchr(next, ','); if (next) next++; }

int replay_key(int *pressed, int32_t *sym) {
    long at; char verb[16], arg[256]; int used;
    if (!peek(&at, verb, arg, &used) || at > frame) return 0;
    if (strcmp(verb, "down") && strcmp(verb, "up")) return 0;
    *pressed = !strcmp(verb, "down");
    *sym = (int32_t)strtol(arg, NULL, 0);
    step();
    return 1;
}

void replay_frame(const uint32_t *pixels, int w, int h) {
    long at; char verb[16], arg[256]; int used;
    frame++;
    while (peek(&at, verb, arg, &used) && at <= frame) {
        if (!strcmp(verb, "quit")) { step(); I_Quit(); return; }
        if (strcmp(verb, "shot")) return;
        FILE *f = fopen(arg, "wb");
        if (f) {
            fprintf(f, "P6\n%d %d\n255\n", w, h);
            for (int i = 0; i < w * h; i++) {
                uint32_t p = pixels[i];
                unsigned char c[3] = { p >> 16, p >> 8, p };
                fwrite(c, 1, 3, f);
            }
            fclose(f);
        }
        step();
    }
}
