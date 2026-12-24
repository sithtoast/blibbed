#include "host.h"
#include <SDL2/SDL.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <direct.h>
#include <fcntl.h>
#include <io.h>
#include <locale.h>
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#define chdir _chdir
#define realpath(path, full) (_access(path, 4) == 0 ? _fullpath(full, path, sizeof full) : NULL)
#undef PATH_MAX
#define PATH_MAX 4096
#else
#include <unistd.h>
#endif
#include "../engine/doomgeneric.h"

void I_Quit(void);
uint32_t D_GrabMouseCallback(void);
void engine_start(int count, char **arguments);
void engine_frame(void);
extern int32_t blood_mouse(int32_t x, int32_t y, int32_t down, int32_t wheel, int32_t edge,
    int32_t *event, size_t len);

enum { MAX_ARGS = 64, QUEUE = 256, SOUND_AHEAD = 2048 };

static char *args[MAX_ARGS + 1];
static int arg_count;
static SDL_Window *window;
static SDL_Renderer *renderer;
static SDL_Texture *texture;
static uint16_t queue[QUEUE];
static unsigned queue_in, queue_out;
static key_fn doom_key;
static SDL_AudioDeviceID speakers;
// What the mouse did since the engine last asked. `clicked` has every button pressed since then, so
// that a click between two tics still counts.
static struct { int32_t x, y, down, clicked, wheel; } mouse;
static int grabbed;
// Windows doesn't let a Linux window keep the pointer, so there the game follows it instead, and turns
// for as long as it's past the left (-1) or right (1) edge.
static struct { int on, started, x, y, edge; } follow;

static char *copy(const uint8_t *text, size_t len) {
    char *s = malloc(len + 1);
    if (!s) abort();
    memcpy(s, text, len);
    s[len] = 0;
    return s;
}

#ifdef _WIN32
static int no_console;

// The program is a windowed one, so Windows opens no console for it. Started from one, it prints there.
static void find_stream(FILE *stream, DWORD which) {
    if (GetFileType(GetStdHandle(which)) != FILE_TYPE_UNKNOWN) { no_console = 0; return; }
    if (freopen("CONOUT$", "w", stream)) SetStdHandle(which, (HANDLE)_get_osfhandle(_fileno(stream)));
    else freopen("NUL", "w", stream);
}

void host_begin(void) {
    setlocale(LC_CTYPE, ".UTF8");
    no_console = !AttachConsole(ATTACH_PARENT_PROCESS);
    find_stream(stdout, STD_OUTPUT_HANDLE);
    find_stream(stderr, STD_ERROR_HANDLE);
}

void host_alert(const char *text) {
    if (no_console && !replay_active()) SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Doom Blood", text, window);
}
#else
void host_begin(void) {}
void host_alert(const char *text) { (void)text; }
#endif

void host_complain(const uint8_t *text, size_t len) {
    char *s = copy(text, len);
    fprintf(stderr, "doom-blood: %s\n", s);
    host_alert(s);
    free(s);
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
    // As sharp as the screen, and as big as other programs.
    SDL_SetHint(SDL_HINT_WINDOWS_DPI_SCALING, "1");
    if (SDL_Init(SDL_INIT_VIDEO) != 0) goto fail;
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "nearest");
    // Doom's 320x200 picture was made for a 4:3 screen, so its pixels are taller than wide.
    window = SDL_CreateWindow("Doom Blood", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 960, 720,
        SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI | (fullscreen ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0));
    if (!window) goto fail;
    // As far as the mouse moved, whatever the size of the window. The renderer reads this as it starts.
    SDL_SetHint(SDL_HINT_MOUSE_RELATIVE_SCALING, "0");
    renderer = SDL_CreateRenderer(window, -1, 0);
    if (!renderer) goto fail;
    SDL_RenderSetLogicalSize(renderer, 640, 480);
    texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGB888, SDL_TEXTUREACCESS_STREAMING,
        DOOMGENERIC_RESX, DOOMGENERIC_RESY);
    if (!texture) goto fail;
#ifndef _WIN32
    follow.on = access("/mnt/wslg", F_OK) == 0;
#endif
    atexit(SDL_Quit);
    return 1;
fail:
    host_complain((const uint8_t *)SDL_GetError(), strlen(SDL_GetError()));
    return 0;
}

void host_set_keys(key_fn f) { doom_key = f; }
void host_start(void) { engine_start(arg_count, args); }
void host_tick(void) { engine_frame(); }

void host_title(const uint8_t *text, size_t len) {
    if (!window) return;
    char *s = copy(text, len);
    SDL_SetWindowTitle(window, s);
    free(s);
}

static void push(int pressed, int32_t sym) {
    uint8_t key = doom_key(sym);
    if (!key || queue_in - queue_out == QUEUE) return;
    queue[queue_in++ % QUEUE] = (uint16_t)(pressed << 8 | key);
}

static void button(int number, int pressed) {
    if (number < 1 || number > 3) return;
    int32_t bit = 1 << (number - 1);
    if (pressed) { mouse.down |= bit; mouse.clicked |= bit; } else mouse.down &= ~bit;
}

// Keeps the pointer while you play, and lets go of it in the menu, when paused and between levels.
static void grab(void) {
    int want = D_GrabMouseCallback() != 0;
    if (want == grabbed) return;
    grabbed = want;
    if (follow.on) SDL_ShowCursor(want ? SDL_DISABLE : SDL_ENABLE);
    else if (!replay_active()) SDL_SetRelativeMouseMode(want ? SDL_TRUE : SDL_FALSE);
    mouse.x = mouse.y = 0;
    follow.started = follow.edge = 0;
}

static void follow_pointer(void) {
    if (!grabbed || SDL_GetKeyboardFocus() != window) { follow.started = follow.edge = 0; return; }
    int x, y, w;
    SDL_GetWindowSize(window, &w, NULL);
    SDL_GetMouseState(&x, &y);
    int dx = x - follow.x, dy = y - follow.y;
    if (follow.started && (dx || dy)) {
        mouse.x += dx;
        mouse.y += dy;
        // Nothing says when the pointer leaves, so it has if it was at the edge or about to pass it.
        int next = x + dx, margin = w / 50;
        follow.edge = next < margin ? -1 : next >= w - margin ? 1 : 0;
    }
    follow.x = x;
    follow.y = y;
    follow.started = 1;
}

int host_mouse(int32_t *event) {
    int wheel = mouse.wheel, any = blood_mouse(mouse.x, mouse.y, mouse.down | mouse.clicked, wheel,
        follow.edge, event, 3);
    mouse.x = mouse.y = mouse.clicked = mouse.wheel = 0;
    return any;
}

static void pump(void) {
    SDL_Event e;
    int pressed;
    int32_t sym;
    grab();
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
        } else if (e.type == SDL_MOUSEMOTION && grabbed && !follow.on) {
            mouse.x += e.motion.xrel;
            mouse.y += e.motion.yrel;
        } else if (e.type == SDL_MOUSEBUTTONDOWN || e.type == SDL_MOUSEBUTTONUP) {
            button(e.button.button, e.type == SDL_MOUSEBUTTONDOWN);
        } else if (e.type == SDL_MOUSEWHEEL) {
            mouse.wheel += e.wheel.y;
        } else if (e.type == SDL_WINDOWEVENT && e.window.event == SDL_WINDOWEVENT_FOCUS_LOST) {
            mouse.down = 0;
        }
    }
    if (follow.on) follow_pointer();
    for (int what = 1, x, y; what;) {
        if (replay_key(&pressed, &sym)) push(pressed, sym);
        else if ((what = replay_mouse(&x, &y)) == 'm') { if (grabbed) { mouse.x += x; mouse.y += y; } }
        else if (what == 'w') mouse.wheel += x;
        else if (what) button(x, what == 'p');
    }
}

int host_sound_open(void) {
    if (replay_active()) return 1;
    SDL_AudioSpec want = { .freq = SOUND_RATE, .format = AUDIO_S16SYS, .channels = 2, .samples = 1024 };
    if (SDL_InitSubSystem(SDL_INIT_AUDIO) == 0) speakers = SDL_OpenAudioDevice(NULL, 0, &want, NULL, 0);
    if (!speakers) { fprintf(stderr, "doom-blood: no sound: %s\n", SDL_GetError()); return 0; }
    SDL_PauseAudioDevice(speakers, 0);
    return 1;
}

void host_sound_close(void) {
    if (speakers) SDL_CloseAudioDevice(speakers);
    speakers = 0;
}

// Keeps SOUND_AHEAD samples waiting for the speakers: enough to last until the next frame.
static void feed(void) {
    static int16_t out[SOUND_AHEAD * 2];
    if (replay_active()) { replay_sound(); return; }
    if (!speakers) return;
    int need = SOUND_AHEAD - (int)(SDL_GetQueuedAudioSize(speakers) / 4);
    if (need <= 0) return;
    sound_mix(out, need);
    SDL_QueueAudio(speakers, out, (Uint32)need * 4);
}

// What the engine calls.
void DG_Init(void) {}

void DG_DrawFrame(void) {
    replay_frame(DG_ScreenBuffer, DOOMGENERIC_RESX, DOOMGENERIC_RESY);
    if (replay_hidden()) { feed(); pump(); return; }
    SDL_UpdateTexture(texture, NULL, DG_ScreenBuffer, DOOMGENERIC_RESX * 4);
    SDL_RenderClear(renderer);
    SDL_RenderCopy(renderer, texture, NULL, NULL);
    SDL_RenderPresent(renderer);
    feed();
    pump();
}

void DG_SleepMs(uint32_t ms) {
    if (replay_active()) { replay_sleep(ms); feed(); return; }
    for (; ms > 10; ms -= 10) { SDL_Delay(10); feed(); }
    SDL_Delay(ms);
    feed();
    // The engine sleeps until the next tic, so this is the latest it can hear of a move.
    pump();
}

uint32_t DG_GetTicksMs(void) { return replay_active() ? replay_ms() : SDL_GetTicks(); }

int DG_GetKey(int *pressed, unsigned char *key) {
    if (queue_in == queue_out) return 0;
    uint16_t k = queue[queue_out++ % QUEUE];
    *pressed = k >> 8;
    *key = k & 0xff;
    return 1;
}
