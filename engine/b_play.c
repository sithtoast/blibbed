// doom-blood: new file. The game logic's variables, for as long as other C files share them.
#include <stdio.h>
#include "doomdef.h"
#include "doomstat.h"
#include "info.h"
#include "tables.h"
#include "dstrings.h"
#include "d_event.h"
#include "p_local.h"
#include "b_play.h"

// g_game.c
gameaction_t gameaction;
gamestate_t gamestate;
skill_t gameskill;
int gameepisode, gamemap;
int timelimit; // in minutes, or 0
boolean respawnmonsters, paused, viewactive;
boolean usergame; // it can be saved
boolean netgame;
int deathmatch;
boolean playeringame[MAXPLAYERS];
player_t players[MAXPLAYERS];
int consoleplayer; // the one with the keyboard
int displayplayer; // and the one whose eyes you see through
int totalkills, totalitems, totalsecret;
boolean demorecording, demoplayback, netdemo, singledemo, lowres_turn;
boolean precache = true;
wbstartstruct_t wminfo;
fixed_t forwardmove[2] = { 0x19, 0x32 }, sidemove[2] = { 0x18, 0x28 }; // walking and running
mobj_t *bodyque[32];
int bodyqueslot;
plans_t plans;

// doomstat.c
GameMode_t gamemode = indetermined;
GameMission_t gamemission = doom;
GameVersion_t gameversion = exe_final2;
boolean modifiedgame; // it has WADs added

// d_loop.c and the system's part
int gametic;
unsigned basetime; // host_ticks when it started, or 0
boolean stopping; // because of an error
event_t event_now; // what a key or the mouse did
int mouse_walk = 1;
int usegamma; // F11: from 0 to 4
boolean singletics; // one tic to a frame, for timing demos
ticcmd_t commands[COMMANDS][MAXPLAYERS];

// tables.c. src/angles.blood fills these.
fixed_t finesine[5 * FINEANGLES / 4], finetangent[FINEANGLES / 2];
const fixed_t *finecosine = &finesine[FINEANGLES / 4];
angle_t tantoangle[SLOPERANGE + 1];

// info.c. src/play/states.blood and src/play/kinds.blood fill these.
state_t states[NUMSTATES];
mobjinfo_t mobjinfo[NUMMOBJTYPES];

// p_tick.c
int leveltime;
thinker_t thinkercap;

// m_random.c
int rndindex, prndindex;

// p_maputl.c
fixed_t opentop, openbottom, openrange, lowfloor;
intercept_t intercepts[MAXINTERCEPTS];
intercept_t *intercept_p;

// p_map.c
fixed_t tmbbox[4];
mobj_t *tmthing;
int tmflags;
fixed_t tmx, tmy;
boolean floatok;
fixed_t tmfloorz, tmceilingz, tmdropoffz;
line_t *ceilingline;
line_t *spechit[MAXSPECIALCROSS];
int numspechit;
fixed_t bestslidefrac;
line_t *bestslideline;
mobj_t *slidemo;
fixed_t tmxmove, tmymove;
mobj_t *linetarget, *shootthing;
fixed_t shootz;
int la_damage;
fixed_t attackrange, aimslope, topslope, bottomslope;
mobj_t *usething, *bombsource, *bombspot;
int bombdamage;
boolean crushchange, nofit;

// p_spec.c, p_switch.c, p_plats.c and p_ceilng.c
anim_t anims[32], *lastanim;
short numlinespecials;
line_t *linespeciallist[64];
boolean levelTimer;
int levelTimeCount;
int switchlist[MAXSWITCHES * 2], numswitches;
button_t buttonlist[MAXBUTTONS];
plat_t *activeplats[MAXPLATS];
ceiling_t *activeceilings[MAXCEILINGS];

// p_mobj.c and p_inter.c
mapthing_t itemrespawnque[ITEMQUESIZE];
int itemrespawntime[ITEMQUESIZE];
int iquehead, iquetail;
mobj_t nobody;
boolean donut_told; // that an option was wrong
int maxammo[NUMAMMO] = { 200, 50, 300, 50 };
int clipammo[NUMAMMO] = { 10, 4, 20, 1 };

// p_setup.c
int numvertexes, numsegs, numsectors, numsubsectors, numnodes, numlines, numsides;
vertex_t *vertexes;
seg_t *segs;
sector_t *sectors;
subsector_t *subsectors;
node_t *nodes;
line_t *lines;
side_t *sides;
int bmapwidth, bmapheight;
short *blockmap, *blockmaplump;
fixed_t bmaporgx, bmaporgy;
mobj_t **blocklinks;
byte *rejectmatrix;
mapthing_t deathmatchstarts[10], *deathmatch_p, playerstarts[MAXPLAYERS];

// The sector at address 0 in the original, for lines with nothing behind them.
sector_t null_sector;

// Room for the path of a saved game (src/files.blood).
char path_text[64];

FILE *save_stream;
boolean savegame_error;

// p_enemy.c
mobj_t *soundtarget, *braintargets[32];
int numbraintargets, braintargeton, brain_rests;

// p_pspr.c and p_user.c
fixed_t bulletslope;
boolean onground;
