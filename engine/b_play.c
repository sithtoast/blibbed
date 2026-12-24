// doom-blood: new file. The game logic's variables, for as long as other C files share them.
#include "doomdef.h"
#include "p_local.h"
#include "b_play.h"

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

// p_enemy.c still looks for bodies with this.
boolean P_BlockThingsIterator(int x, int y, boolean (*func)(mobj_t *))
{
    if (x < 0 || y < 0 || x >= bmapwidth || y >= bmapheight) return true;
    for (mobj_t *m = blocklinks[y * bmapwidth + x]; m; m = m->bnext)
        if (!func(m)) return false;
    return true;
}
