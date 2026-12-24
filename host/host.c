#include "host.h"
#include <SDL2/SDL.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "../engine/doomgeneric.h"

void I_Quit(void);

enum { MAX_ARGS = 64, QUEUE = 256 };

static char *args[MAX_ARGS + 1];
static int arg_count;
static SDL_Window *window;
static SDL_Renderer *renderer;
static SDL_Texture *texture;
static uint16_t queue[QUEUE];
static unsigned queue_in, queue_out;
static key_fn doom_key;

static char *copy(const uint8_t *text, size_t len) {
    char *s = malloc(len + 1);
    if (!s) abort();
    memcpy(s, text, len);
    s[len] = 0;
    return s;
}

// Saves and settings go in the current folder, so the program moves to its own.
int32_t host_data_dir(const uint8_t *path, size_t len) {
    char *s = copy(path, len);
    int r = chdir(s);
    free(s);
    return r == 0;
}

// The absolute form of a path, before host_data_dir changes what a relative one means.
int32_t host_resolve(const uint8_t *path, size_t len, uint8_t *out, size_t cap) {
    char full[PATH_MAX], *s = copy(path, len);
    char *r = realpath(s, full);
    free(s);
    if (!r || strlen(full) > cap) return 0;
    memcpy(out, full, strlen(full));
    return (int32_t)strlen(full);
}

void host_arg(const uint8_t *text, size_t len) {
    if (arg_count < MAX_ARGS) args[arg_count++] = copy(text, len);
}

int32_t host_open(int32_t fullscreen) {
    if (replay_hidden()) return 1;
    if (SDL_Init(SDL_INIT_VIDEO) != 0) goto fail;
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "nearest");
    // Doom's 320x200 picture was made for a 4:3 screen, so its pixels are taller than wide.
    window = SDL_CreateWindow("Doom Blood", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 960, 720,
        SDL_WINDOW_RESIZABLE | (fullscreen ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0));
    if (!window) goto fail;
    renderer = SDL_CreateRenderer(window, -1, 0);
    if (!renderer) goto fail;
    SDL_RenderSetLogicalSize(renderer, 640, 480);
    texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGB888, SDL_TEXTUREACCESS_STREAMING,
        DOOMGENERIC_RESX, DOOMGENERIC_RESY);
    if (!texture) goto fail;
    atexit(SDL_Quit);
    return 1;
fail:
    fprintf(stderr, "doom-blood: %s\n", SDL_GetError());
    return 0;
}

void host_set_keys(key_fn f) { doom_key = f; }
void host_start(void) { doomgeneric_Create(arg_count, args); }
void host_tick(void) { doomgeneric_Tick(); }

static void push(int pressed, int32_t sym) {
    uint8_t key = doom_key(sym);
    if (!key || queue_in - queue_out == QUEUE) return;
    queue[queue_in++ % QUEUE] = (uint16_t)(pressed << 8 | key);
}

static void pump(void) {
    SDL_Event e;
    int pressed;
    int32_t sym;
    while (!replay_hidden() && SDL_PollEvent(&e)) {
        if (e.type == SDL_QUIT) {
            I_Quit();
        } else if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_RETURN && (e.key.keysym.mod & KMOD_ALT)) {
            if (!e.key.repeat) {
                int full = SDL_GetWindowFlags(window) & SDL_WINDOW_FULLSCREEN_DESKTOP;
                SDL_SetWindowFullscreen(window, full ? 0 : SDL_WINDOW_FULLSCREEN_DESKTOP);
            }
        } else if (e.type == SDL_KEYDOWN || e.type == SDL_KEYUP) {
            push(e.type == SDL_KEYDOWN, e.key.keysym.sym);
        }
    }
    while (replay_key(&pressed, &sym)) push(pressed, sym);
}

// What the engine calls.
void DG_Init(void) {}

void DG_DrawFrame(void) {
    replay_frame(DG_ScreenBuffer, DOOMGENERIC_RESX, DOOMGENERIC_RESY);
    if (replay_hidden()) { pump(); return; }
    SDL_UpdateTexture(texture, NULL, DG_ScreenBuffer, DOOMGENERIC_RESX * 4);
    SDL_RenderClear(renderer);
    SDL_RenderCopy(renderer, texture, NULL, NULL);
    SDL_RenderPresent(renderer);
    pump();
}

void DG_SleepMs(uint32_t ms) {
    if (replay_active()) replay_sleep(ms); else SDL_Delay(ms);
}

uint32_t DG_GetTicksMs(void) { return replay_active() ? replay_ms() : SDL_GetTicks(); }

int DG_GetKey(int *pressed, unsigned char *key) {
    if (queue_in == queue_out) return 0;
    uint16_t k = queue[queue_out++ % QUEUE];
    *pressed = k >> 8;
    *key = k & 0xff;
    return 1;
}

void DG_SetWindowTitle(const char *title) {
    if (window) SDL_SetWindowTitle(window, title);
}
