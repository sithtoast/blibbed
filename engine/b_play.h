// doom-blood: new file. The game logic's variables, which the C files that were here once held.
#ifndef B_PLAY_H
#define B_PLAY_H
#include "d_ticcmd.h"
#include "r_defs.h"
typedef struct { boolean istexture; int picnum, basepic, numpics, speed; } anim_t;

// What `gameaction` is about, and what else waits for the next tic (src/game.blood).
typedef struct {
    int skill, episode, map, load_slot, save_slot;
    boolean saving;
    byte save_name[32];
    // Whether the level ended by its secret exit, and whether one started in this tic.
    boolean secret, started;
} plans_t;
extern plans_t plans;

// What each player does in each tic, for 128 of them, after which each is used again.
enum { COMMANDS = 128 };
extern ticcmd_t commands[COMMANDS][MAXPLAYERS];

// In src/game.blood, for tests (host/tour.c).
void G_ExitLevel(void);
void G_SecretExitLevel(void);
void G_WorldDone(void);
void G_LoadGame(int slot);
void G_SaveGame(int slot, const char *name);
#endif
