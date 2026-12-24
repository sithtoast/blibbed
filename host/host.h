// The platform layer the Blood program calls. SDL2 lives here and nowhere else.
#ifndef DOOM_BLOOD_HOST_H
#define DOOM_BLOOD_HOST_H
#include <stddef.h>
#include <stdint.h>

int32_t host_data_dir(const uint8_t *path, size_t len);
int32_t host_resolve(const uint8_t *path, size_t len, uint8_t *out, size_t cap);
void host_arg(const uint8_t *text, size_t len);
int32_t host_open(int32_t fullscreen);
void host_start(void);
void host_tick(void);

// Implemented in Blood (src/keys.blood).
typedef uint8_t (*key_fn)(int32_t sym);
void host_set_keys(key_fn f);

// host/replay.c: scripted keys, frame dumps and frame hashes, for tests.
int replay_active(void);
int replay_hidden(void);
uint32_t replay_ms(void);
void replay_sleep(uint32_t ms);
void replay_frame(const uint32_t *pixels, int w, int h);
int replay_key(int *pressed, int32_t *sym);
#endif
