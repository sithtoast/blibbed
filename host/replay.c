// Scripted input for tests, timed in drawn frames. Does nothing unless DOOM_BLOOD_REPLAY is set:
//   "60 down 13, 63 up 13, 70 tour 15, 200 shot /tmp/a.ppm, 210 quit"
// Key numbers are SDL key codes, in decimal or 0x form. For the mouse there are "60 move 40 -3" (right
// and down), "60 press 1", "62 release 1" (2 is the middle button and 3 the right) and "60 wheel 1" (up).
//
// "60 wait 200" makes the frame take that many ms more. "60 late 200 3" does so when the engine has looked at
// the clock 3 more times, which can be in the middle of anything.
// "tour", "say", "finish" and what tour_do knows are in tour.c. DOOM_BLOOD_HASHES=FILE writes two hashes for each frame there, of the picture
// and of the state of the game, and opens no window. DOOM_BLOOD_SOUNDS=FILE writes a line for each
// sound that starts, changes or stops, after the frame's number. DOOM_BLOOD_WAV=FILE records it all.
// Either one replaces the clock with one that only moves when the engine sleeps or draws, so two
// runs of the same input give the same frames however fast the machine is.
#include "host.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void I_Quit(void);
void tour_start(int what);
void tour_say(const char *text);
void tour_finish(const char *text);
int tour_do(const char *verb, const char *text);
void tour_step(void);
uint64_t tour_hash(void);
static const char *next;
static long frame;
static int ready;
static uint32_t ms;
static FILE *hashes, *sounds, *wav;
static uint64_t played;

static void wav_header(uint32_t bytes) {
    struct { char riff[4]; uint32_t size; char wave[8]; uint32_t length; uint16_t pcm, sides; uint32_t rate, speed;
        uint16_t block, bits; char data[4]; uint32_t bytes; } h = { "RIFF", bytes + 36, "WAVEfmt ", 16, 1, 2,
        SOUND_RATE, SOUND_RATE * 4, 4, 16, "data", bytes };
    fwrite(&h, sizeof h, 1, wav);
}

static void wav_end(void) {
    long size = ftell(wav);
    rewind(wav);
    wav_header((uint32_t)size - 44);
    fclose(wav);
}

static void begin(void) {
    if (ready) return;
    ready = 1;
    next = getenv("DOOM_BLOOD_REPLAY");
    const char *path = getenv("DOOM_BLOOD_HASHES");
    if (path && !(hashes = fopen(path, "wb"))) { perror(path); exit(2); }
    path = getenv("DOOM_BLOOD_SOUNDS");
    if (path && !(sounds = fopen(path, "wb"))) { perror(path); exit(2); }
    path = getenv("DOOM_BLOOD_WAV");
    if (path && !(wav = fopen(path, "wb"))) { perror(path); exit(2); }
    if (wav) { wav_header(0); atexit(wav_end); }
}

int replay_hidden(void) { begin(); return hashes != NULL; }
int replay_active(void) { begin(); return hashes != NULL || getenv("DOOM_BLOOD_REPLAY") != NULL; }
static int late, late_reads;
uint32_t replay_ms(void) {
    if (late && --late_reads <= 0) { ms += late; late = 0; }
    return ms;
}
void replay_sleep(uint32_t n) { ms += n; }

void host_note(int32_t kind, int32_t a, int32_t b, int32_t c, int32_t d) {
    static const char *names[] = { "", "start", "adjust", "stop", "volume", "music", "end-music", "pause" };
    begin();
    if (sounds) fprintf(sounds, "%ld %s %d %d %d %d\n", frame, names[kind], a, b, c, d);
}

// Plays as much as the replay's clock has moved.
void replay_sound(void) {
    static int16_t out[2048];
    uint64_t due = (uint64_t)ms * SOUND_RATE / 1000;
    while (played < due) {
        int n = due - played > 1024 ? 1024 : (int)(due - played);
        sound_mix(wav ? out : NULL, n);
        if (wav) fwrite(out, 4, n, wav);
        played += n;
    }
}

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

int replay_mouse(int *x, int *y) {
    long at; char verb[16], arg[256]; int used;
    if (!peek(&at, verb, arg, &used) || at > frame) return 0;
    if (strcmp(verb, "move") && strcmp(verb, "press") && strcmp(verb, "release") && strcmp(verb, "wheel")) return 0;
    *x = *y = 0;
    sscanf(arg, "%d %d", x, y);
    step();
    return verb[0];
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
        if (!strcmp(verb, "finish")) { tour_finish(arg); step(); continue; }
        if (!strcmp(verb, "say")) { tour_say(arg); step(); continue; }
        if (!strcmp(verb, "wait")) { ms += atoi(arg); step(); continue; }
        if (!strcmp(verb, "late")) { sscanf(arg, "%d %d", &late, &late_reads); step(); continue; }
        if (tour_do(verb, arg)) { step(); continue; }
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
