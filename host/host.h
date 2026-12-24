// The platform layer the Blood program calls. SDL2 lives here and nowhere else.
#ifndef DOOM_BLOOD_HOST_H
#define DOOM_BLOOD_HOST_H
#include <stddef.h>
#include <stdint.h>

enum { SOUND_RATE = 44100 };

// Gets the program ready for paths and messages in any language, and finds its console on Windows.
void host_begin(void);
// Says why the game can't go on. On Windows, without a console, that's in a box.
void host_alert(const uint8_t *text, size_t len);
void host_complain(const uint8_t *text, size_t len);
int32_t host_data_dir(const uint8_t *path, size_t len);
int32_t host_resolve(const uint8_t *path, size_t len, uint8_t *out, size_t cap);
// Adds a word to the engine's command line, and reads it back.
void host_arg(const uint8_t *text, size_t len);
int32_t host_argument_count(void);
const char *host_argument(int32_t i);
int32_t host_open(int32_t fullscreen);
void host_start(void);
void host_tick(void);
// Shows a picture of 640 by 400 pixels, each 0xRRGGBB.
void host_show(const uint32_t *pixels);
uint32_t host_ticks(void); // in thousandths of a second
void host_sleep(int32_t ms);
// The next key pressed or let go, as src/keys.blood numbers them, and 256 more if it was pressed. -1 when there's none.
int32_t host_key(void);
void host_note(int32_t kind, int32_t a, int32_t b, int32_t c, int32_t d);

// Opens the speakers. After that the host asks for sound_mix (engine/b_sound.c) as they need it:
// `count` samples for each side, or none when `out` is NULL, to only move on.
int host_sound_open(void);
void host_sound_close(void);
void sound_mix(int16_t *out, int count);

// Implemented in Blood (src/keys.blood).
typedef uint8_t (*key_fn)(int32_t sym);
void host_set_keys(key_fn f);

// The mouse since the last call, as src/mouse.blood has it. Returns 0 when it did nothing.
int32_t host_mouse(int32_t *event, size_t len);

// host/replay.c: scripted keys and mouse, frame dumps and frame hashes, for tests.
int replay_active(void);
int replay_hidden(void);
uint32_t replay_ms(void);
void replay_sleep(uint32_t ms);
void replay_frame(const uint32_t *pixels, int w, int h);
int replay_key(int *pressed, int32_t *sym);
void replay_sound(void);
// What the mouse did: 'm' moved by x and y, 'p' pressed or 'r' released button x, 'w' turned its wheel by x.
int replay_mouse(int *x, int *y);
#endif
