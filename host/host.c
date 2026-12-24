// The platform layer the Blood program calls (Host in src/engine.blood). SDL2 lives here and nowhere else.
#include <SDL2/SDL.h>
#include <limits.h>
#include <stdint.h>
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

enum { WIDTH = 640, HEIGHT = 400, SOUND_RATE = 44100, SOUND_AHEAD = 2048 };

// The game's variables: Blood has none outside functions. src/play/layout.blood says what is where.
_Alignas(64) uint8_t host_memory[2 << 20];
uint64_t host_memory_size(void) { return sizeof host_memory; }

static SDL_Window *window;
static SDL_Renderer *renderer;
static SDL_Texture *texture;
static SDL_AudioDeviceID speakers;

static char *copy(const uint8_t *text, size_t len) {
    char *s = malloc(len + 1);
    if (!s) abort();
    memcpy(s, text, len);
    s[len] = 0;
    return s;
}

void host_print(const uint8_t *text, size_t len) { printf("%.*s", (int)len, text); }
void host_warn(const uint8_t *text, size_t len) { fprintf(stderr, "%.*s", (int)len, text); }

// Gets the program ready for paths and messages in any language, and finds its console on Windows.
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

void host_alert(const uint8_t *text, size_t len) {
    if (!no_console) return;
    char *s = copy(text, len);
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Doom Blood", s, window);
    free(s);
}
#else
void host_begin(void) {}
void host_alert(const uint8_t *text, size_t len) { (void)text; (void)len; }
#endif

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

int32_t host_open(int32_t fullscreen) {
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
        WIDTH, HEIGHT);
    if (!texture) goto fail;
    atexit(SDL_Quit);
    return 1;
fail:
    fprintf(stderr, "doom-blood: %s\n", SDL_GetError());
    host_alert((const uint8_t *)SDL_GetError(), strlen(SDL_GetError()));
    return 0;
}

void host_title(const uint8_t *text, size_t len) {
    if (!window) return;
    char *s = copy(text, len);
    SDL_SetWindowTitle(window, s);
    free(s);
}

void host_show(const uint32_t *pixels) {
    SDL_UpdateTexture(texture, NULL, pixels, WIDTH * 4);
    SDL_RenderClear(renderer);
    SDL_RenderCopy(renderer, texture, NULL, NULL);
    SDL_RenderPresent(renderer);
}

uint32_t host_ticks(void) { return SDL_GetTicks(); }
void host_sleep(int32_t ms) { SDL_Delay(ms); }

// The kinds are named in src/events.blood.
int32_t host_event(int32_t *what, size_t len) {
    SDL_Event e;
    (void)len;
    while (SDL_PollEvent(&e)) {
        switch (e.type) {
        case SDL_QUIT:
            return 1;
        case SDL_KEYDOWN:
        case SDL_KEYUP:
            if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_RETURN && (e.key.keysym.mod & KMOD_ALT)) {
                if (e.key.repeat) continue;
                int full = SDL_GetWindowFlags(window) & SDL_WINDOW_FULLSCREEN_DESKTOP;
                SDL_SetWindowFullscreen(window, full ? 0 : SDL_WINDOW_FULLSCREEN_DESKTOP);
                continue;
            }
            what[0] = e.type == SDL_KEYDOWN;
            what[1] = e.key.keysym.sym;
            return 2;
        case SDL_MOUSEMOTION:
            what[0] = e.motion.xrel;
            what[1] = e.motion.yrel;
            return 3;
        case SDL_MOUSEBUTTONDOWN:
        case SDL_MOUSEBUTTONUP:
            what[0] = e.button.button;
            what[1] = e.type == SDL_MOUSEBUTTONDOWN;
            return 4;
        case SDL_MOUSEWHEEL:
            what[0] = e.wheel.y;
            return 5;
        case SDL_WINDOWEVENT:
            if (e.window.event == SDL_WINDOWEVENT_FOCUS_LOST) return 6;
        }
    }
    return 0;
}

void host_keep_pointer(int32_t yes) { SDL_SetRelativeMouseMode(yes ? SDL_TRUE : SDL_FALSE); }
void host_hide_pointer(int32_t yes) { SDL_ShowCursor(yes ? SDL_DISABLE : SDL_ENABLE); }

int32_t host_pointer(int32_t *at, size_t len) {
    (void)len;
    if (SDL_GetKeyboardFocus() != window) return 0;
    SDL_GetMouseState(&at[0], &at[1]);
    SDL_GetWindowSize(window, &at[2], &at[3]);
    return 1;
}

int32_t host_sound_open(void) {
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

int32_t host_sound_wanted(void) {
    return speakers ? SOUND_AHEAD - (int)(SDL_GetQueuedAudioSize(speakers) / 4) : 0;
}

void host_sound_play(const int16_t *samples, int32_t count) { SDL_QueueAudio(speakers, samples, (Uint32)count * 4); }
