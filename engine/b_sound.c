// doom-blood: new file. Sound and music are Blood (src/sound/). This is where the engine calls them.
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "deh_str.h"
#include "i_sound.h"
#include "i_system.h"
#include "m_misc.h"
#include "sounds.h"
#include "w_wad.h"
#include "../host/host.h"

extern uint64_t blood_sound_size(void);
extern void blood_sound_open(void *s, int genmidi);
extern void blood_sound_load(void *s, int id, int lump);
extern void blood_sound_start(void *s, int slot, int id, int volume, int place);
extern void blood_sound_adjust(void *s, int slot, int volume, int place);
extern void blood_sound_stop(void *s, int slot);
extern int blood_sound_playing(const void *s, int slot);
extern void blood_sound_mix(void *s, int16_t *out, size_t len);
extern void blood_sound_skip(void *s, uint64_t count);
extern void blood_music_volume(void *s, int volume);
extern void blood_music_play(void *s, int lump, int looping);
extern void blood_music_stop(void *s);
extern void blood_music_pause(void *s, int paused);

static void *sound;
int snd_musicdevice = SNDDEVICE_SB;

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
    blood_sound_open(sound, W_CheckNumForName("GENMIDI"));
}

int I_GetSfxLumpNum(sfxinfo_t *sfx)
{
    char name[9];
    M_snprintf(name, sizeof name, "ds%s", DEH_String((sfx->link ? sfx->link : sfx)->name));
    return W_CheckNumForName(name);
}

void I_PrecacheSounds(sfxinfo_t *sounds, int count)
{
    for (int i = 1; sound && i < count; i++) blood_sound_load(sound, i, I_GetSfxLumpNum(&sounds[i]));
}

int I_StartSound(sfxinfo_t *sfx, int channel, int volume, int place)
{
    if (sound) blood_sound_start(sound, channel, sfx - S_sfx, volume, place);
    return channel;
}

void I_ShutdownSound(void) { host_sound_close(); }
void I_UpdateSound(void) {}
void I_UpdateSoundParams(int channel, int volume, int place) { if (sound) blood_sound_adjust(sound, channel, volume, place); }
void I_StopSound(int channel) { if (sound) blood_sound_stop(sound, channel); }
boolean I_SoundIsPlaying(int channel) { return sound && blood_sound_playing(sound, channel); }

void I_InitMusic(void) {}
void I_ShutdownMusic(void) {}
void I_SetMusicVolume(int volume) { if (sound) blood_music_volume(sound, volume); }
void I_PauseSong(void) { if (sound) blood_music_pause(sound, 1); }
void I_ResumeSong(void) { if (sound) blood_music_pause(sound, 0); }
void *I_RegisterSong(void *data, int length) { return data; }
void I_UnRegisterSong(void *song) {}
void I_PlaySong(void *song, boolean looping)
{
    for (int i = 1; i < NUMMUSIC; i++) if (S_music[i].data == song && sound) blood_music_play(sound, S_music[i].lumpnum, looping);
}
void I_StopSong(void) { if (sound) blood_music_stop(sound); }
boolean I_MusicIsPlaying(void) { return true; }
void I_BindSoundVariables(void) {}
