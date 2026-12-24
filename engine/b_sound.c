// doom-blood: new file. Sound and music are Blood (src/sound/). This is where the engine calls them.
// Without speakers there is no `sound`, and nothing here does anything.
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "i_sound.h"
#include "i_system.h"
#include "s_sound.h"
#include "../host/host.h"

extern uint64_t blood_sound_size(void);
extern void blood_sound_open(void *s);
extern void blood_sound_mix(void *s, int16_t *out, size_t len);
extern void blood_sound_skip(void *s, uint64_t count);
extern void blood_sound_prepare(void *s, int volume, int music_volume);
extern void blood_sound_volume(void *s, int volume);
extern void blood_music_volume(void *s, int volume);
extern void blood_begin_level(void *s);
extern void blood_make_sound(void *s, void *from, int id);
extern void blood_hush(void *s, void *from);
extern void blood_update_sounds(void *s, mobj_t *ears);
extern void blood_change_music(void *s, int song, int looping);
extern void blood_end_music(void *s);
extern void blood_pause_music(void *s, int paused);

static void *sound;

// The menu's volumes, from 0 to 15.
int sfxVolume = 8, musicVolume = 8;

void sound_mix(int16_t *out, int count)
{
    if (!sound) { if (out) memset(out, 0, count * 4); }
    else if (out) blood_sound_mix(sound, out, (size_t)count * 2);
    else blood_sound_skip(sound, count);
}

void I_InitSound(boolean prefix)
{
    if (!host_sound_open()) return;
    sound = calloc(1, blood_sound_size());
    if (!sound) I_Error("I_InitSound: out of memory");
    blood_sound_open(sound);
}

void S_Init(int volume, int music_volume)
{
    if (sound) blood_sound_prepare(sound, volume, music_volume);
    I_AtExit(host_sound_close, true);
}

void S_Start(void) { if (sound) blood_begin_level(sound); }
void S_StartSound(void *from, int id) { if (sound) blood_make_sound(sound, from, id); }
void S_StopSound(mobj_t *from) { if (sound) blood_hush(sound, from); }
void S_UpdateSounds(mobj_t *ears) { if (sound) blood_update_sounds(sound, ears); }
void S_StartMusic(int song) { S_ChangeMusic(song, false); }
void S_ChangeMusic(int song, int looping) { if (sound) blood_change_music(sound, song, looping); }
void S_StopMusic(void) { if (sound) blood_end_music(sound); }
void S_PauseSound(void) { if (sound) blood_pause_music(sound, 1); }
void S_ResumeSound(void) { if (sound) blood_pause_music(sound, 0); }
void S_SetSfxVolume(int volume) { if (sound) blood_sound_volume(sound, volume); }
void S_SetMusicVolume(int volume) { if (sound) blood_music_volume(sound, volume); }
