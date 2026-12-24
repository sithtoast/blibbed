// Scripted input for tests, timed in drawn frames. Does nothing unless DOOM_BLOOD_REPLAY is set:
//   "60 down 13, 63 up 13, 70 tour 15, 200 shot /tmp/a.ppm, 210 quit"
// Key numbers are SDL key codes, in decimal or 0x form.
//
// "tour" is in tour.c. DOOM_BLOOD_HASHES=FILE writes two hashes for each frame there, of the picture
// and of the state of the game, and opens no window.
// Either one replaces the clock with one that only moves when the engine sleeps or draws, so two
// runs of the same input give the same frames however fast the machine is.
#include "host.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void I_Quit(void);
void tour_start(int what);
void tour_step(void);
uint64_t tour_hash(void);
static const char *next;
static long frame;
static int ready;
static uint32_t ms;
static FILE *hashes;

static void begin(void) {
    if (ready) return;
    ready = 1;
    next = getenv("DOOM_BLOOD_REPLAY");
    const char *path = getenv("DOOM_BLOOD_HASHES");
    if (path && !(hashes = fopen(path, "w"))) { perror(path); exit(2); }
}

int replay_hidden(void) { begin(); return hashes != NULL; }
int replay_active(void) { begin(); return hashes != NULL || getenv("DOOM_BLOOD_REPLAY") != NULL; }
uint32_t replay_ms(void) { return ms; }
void replay_sleep(uint32_t n) { ms += n; }

static int peek(long *at, char *verb, char *arg, int *used) {
    begin();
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
    begin();
    frame++;
    ms++;
    if (hashes) {
        uint64_t hash = 0xcbf29ce484222325u;
        for (int i = 0; i < w * h; i++) hash = (hash ^ pixels[i]) * 0x100000001b3u;
        fprintf(hashes, "%ld %016llx %016llx\n", frame, (unsigned long long)hash, (unsigned long long)tour_hash());
    }
    tour_step();
    while (peek(&at, verb, arg, &used) && at <= frame) {
        if (!strcmp(verb, "tour")) { tour_start(atoi(arg)); step(); continue; }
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
