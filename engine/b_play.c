// doom-blood: new file. The game logic's variables, for as long as other C files share them.
#include <stdio.h>
#include "doomdef.h"
#include "doomstat.h"
#include "dstrings.h"
#include "i_system.h"
#include "m_misc.h"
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

// d_loop.c
int gametic;
boolean singletics; // one tic to a frame, for timing demos
ticcmd_t commands[COMMANDS][MAXPLAYERS];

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

sector_t *glue_null_sector(void)
{
    static sector_t sector;
    static boolean done;
    if (!done) {
        done = true;
        I_GetMemoryValue(0, &sector.floorheight, 4);
        I_GetMemoryValue(4, &sector.ceilingheight, 4);
    }
    return &sector;
}

// d_main.c. The program is already in the folder that src/main.blood chooses.
char *savegamedir = "./.savegame/";

// p_saveg.c
FILE *save_stream;
boolean savegame_error;

char *P_TempSaveGameFile(void)
{
    static char *name;
    if (!name) name = M_StringJoin(savegamedir, "temp.dsg", NULL);
    return name;
}

char *P_SaveGameFile(int slot)
{
    static char name[4096];
    M_snprintf(name, sizeof name, "%s" SAVEGAMENAME "%d.dsg", savegamedir, slot);
    return name;
}

// p_enemy.c
mobj_t *soundtarget, *braintargets[32];
int numbraintargets, braintargeton, brain_rests;

// p_pspr.c and p_user.c
fixed_t bulletslope;
boolean onground;
