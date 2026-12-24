// A tour of the game's rules for tests: DOOM_BLOOD_REPLAY's "60 tour 15" starts one at frame 60.
// The recorded demos never use most switches or meet every monster, so this makes it all happen.
// The number adds up what to do:
//   1  try every kind of line special, on the level's tagged lines
//   2  bring in every kind of monster, angry with the player
//   4  put every kind of item under the player
//   8  give the player every weapon in turn
//   16 now and then hurt the player, who otherwise can't die
//   32 now and then kill every monster of some kind
//   64 save and load the game
//   128 rare things: every kind of floor, the end of the last boss, and two overflows that the
//      engine imitates, where the original wrote past the end of a list
//   256 leave the level by each of the four kinds of exit, and by the time limit
// It also hashes the state of the game, to compare more than what shows on the screen.
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "../engine/doomdef.h"
#include "../engine/doomstat.h"
#include "../engine/d_player.h"
#include "../engine/b_play.h"
#include "../engine/d_event.h"
#include "../engine/m_random.h"
#include "../engine/p_local.h"
#include "../engine/p_mobj.h"
#include "../engine/p_saveg.h"
#include "../engine/r_state.h"
#include "../engine/info.h"

extern int prndindex;
extern int numlines, numsides, gametic;
extern boolean levelTimer;
extern int levelTimeCount;
void P_SpawnFireFlicker(sector_t *sector);
static int modes, started, seed;

void tour_start(int what) { modes = what; started = gametic; seed = 12345; }

static int pick(int n) { seed = (int)((seed * 1103515245u + 12345u) & 0x7fffffff); return (seed >> 8) % n; }

// The replay's "say 2 5 104 105 13" makes player 2, counting from 0, send those characters to the others,
// one each tic. They arrive 128 tics later, when the engine comes back to the same place in its ring of
// commands.
static struct { int player, letter; } said[4096];
static int say_in, say_out;

void tour_say(const char *text) {
    int player, letter, used;
    if (sscanf(text, "%d%n", &player, &used) != 1 || player < 0 || player >= MAXPLAYERS) return;
    for (text += used; sscanf(text, "%d%n", &letter, &used) == 1 && say_in < 4096; text += used) {
        said[say_in].player = player;
        said[say_in++].letter = letter;
    }
}

static void speak(void) {
    static int last;
    if (!say_in || gametic == last || !gametic) return;
    last = gametic;
    ticcmd_t *netcmds = commands[(gametic - 1) % COMMANDS];
    for (int i = 0; i < MAXPLAYERS; i++) if (i != consoleplayer) netcmds[i].chatchar = 0;
    if (say_out < say_in) { netcmds[said[say_out].player].chatchar = said[say_out].letter; say_out++; }
}

// The replay's "finish 1 77" ends the level, by the secret exit if the first number is 1, or not if it's 2. The second,
// unless it's 0, makes up what everyone did in it: how much they killed and found, whom, and for how long.
void tour_finish(const char *text) {
    int secret = 0, made_up = 0;
    if (sscanf(text, "%d %d", &secret, &made_up) < 1 || gamestate != GS_LEVEL) return;
    if (made_up) {
        seed = made_up * 7919;
        if (pick(5) == 0) totalkills = 0;
        for (int i = 0; i < MAXPLAYERS; i++) {
            player_t *p = &players[i];
            p->killcount = pick(4) ? pick(totalkills + 1) : totalkills;
            p->itemcount = pick(4) ? pick(totalitems + 1) : totalitems;
            p->secretcount = pick(4) ? pick(totalsecret + 1) : totalsecret;
            p->didsecret = pick(2);
            for (int j = 0; j < MAXPLAYERS; j++) p->frags[j] = made_up % 4 == 0 ? 0 : pick(3) ? pick(14) - 3 : pick(260) - 130;
        }
        leveltime = made_up % 5 == 0 ? TICRATE * (3585 + pick(30)) : TICRATE * pick(400);
    }
    if (secret == 2) return;
    if (secret) G_SecretExitLevel(); else G_ExitLevel();
}

// More for a replay to do at a given frame. Players and starts count from 0; deathmatch starts from 10.
//   die PLAYER            stand PLAYER START     moves them there, if there's room
//   block START           puts a barrel there    aim ANGLE      turns every start that way
//   spots NUMBER          leaves the level that many deathmatch starts
//   crowd NUMBER          adds that many things  load SLOT      loads a saved game, there or not
int tour_do(const char *verb, const char *text) {
    int a = 0, b = 0;
    sscanf(text, "%d %d", &a, &b);
    if (!strcmp(verb, "load")) { G_LoadGame(a); return 1; }
    int die = !strcmp(verb, "die"), stand = !strcmp(verb, "stand"), block = !strcmp(verb, "block"),
        aim = !strcmp(verb, "aim"), spots = !strcmp(verb, "spots"), crowd = !strcmp(verb, "crowd");
    if (!die && !stand && !block && !aim && !spots && !crowd) return 0;
    if (gamestate != GS_LEVEL) return 1;
    int start = block ? a : b;
    mapthing_t *at = start < 10 ? &playerstarts[start & 3] : &deathmatchstarts[(start - 10) % 10];
    if ((die || stand) && !players[a & 3].mo) return 1;
    if (die) P_DamageMobj(players[a & 3].mo, NULL, NULL, 10000);
    if (stand) P_TryMove(players[a & 3].mo, at->x << FRACBITS, at->y << FRACBITS);
    if (block) P_SpawnMobj(at->x << FRACBITS, at->y << FRACBITS, ONFLOORZ, MT_BARREL);
    if (aim) for (int i = 0; i < 10; i++) { deathmatchstarts[i].angle = a; playerstarts[i & 3].angle = a; }
    if (spots) deathmatch_p = deathmatchstarts + a;
    if (crowd) for (int i = 0; i < a; i++) P_SpawnMobj(players[consoleplayer].mo->x, players[consoleplayer].mo->y, ONFLOORZ, MT_MISC2);
    return 1;
}

static uint64_t h;
static void mix(int64_t v) { h = (h ^ (uint64_t)v) * 0x100000001b3u; h ^= h >> 29; }

#ifdef THINK_MOBJ
static int kind(thinker_t *t) { return (int)(intptr_t)t->function.acv; }
#else
static int kind(thinker_t *t) {
    void *f = (void *)t->function.acv;
    void *all[] = { P_MobjThinker, T_MoveCeiling, T_VerticalDoor, T_MoveFloor, T_PlatRaise, T_LightFlash, T_StrobeFlash, T_Glow };
    if (!f) return 0;
    if (f == (void *)-1) return -1;
    for (int i = 0; i < 8; i++) if (f == all[i]) return i + 1;
    return 9; // T_FireFlicker, which no header names
}
#endif

static int place(mobj_t *m) { return m ? m->x ^ m->y ^ (m->type << 8) : 1; }
static int sector(sector_t *s) { return s ? (int)(s - sectors) : -1; }

uint64_t tour_hash(void) {
    static int last = -1;
    if (gametic == last) return h;
    last = gametic;
    h = 0xcbf29ce484222325u;
    mix(gamestate); mix(gamemap); mix(rndindex); mix(prndindex); mix(leveltime);
    mix(totalkills); mix(totalitems); mix(totalsecret);
    mix(gameepisode); mix(gameskill); mix(respawnmonsters); mix(paused); mix(usergame); mix(viewactive); mix(netgame); mix(deathmatch);
    mix(demoplayback); mix(consoleplayer); mix(displayplayer);
    for (int i = 0; i < (int)(sizeof wminfo / sizeof(int)); i++) mix(((int *)&wminfo)[i]);
    if (gamestate != GS_LEVEL || !thinkercap.next) return h;
    for (int i = 0; i < MAXPLAYERS; i++) {
        player_t *p = &players[i];
        if (!playeringame[i]) continue;
        ticcmd_t *c = &p->cmd;
        mix(c->forwardmove); mix(c->sidemove); mix(c->angleturn); mix(c->buttons); mix(c->chatchar); mix(c->consistancy);
        mix(place(p->mo)); mix(p->playerstate); mix(p->viewz); mix(p->viewheight); mix(p->deltaviewheight);
        mix(p->bob); mix(p->health); mix(p->armorpoints); mix(p->armortype); mix(p->backpack);
        for (int j = 0; j < NUMPOWERS; j++) mix(p->powers[j]);
        for (int j = 0; j < NUMCARDS; j++) mix(p->cards[j]);
        for (int j = 0; j < MAXPLAYERS; j++) mix(p->frags[j]);
        for (int j = 0; j < NUMWEAPONS; j++) mix(p->weaponowned[j]);
        for (int j = 0; j < NUMAMMO; j++) { mix(p->ammo[j]); mix(p->maxammo[j]); }
        mix(p->readyweapon); mix(p->pendingweapon); mix(p->attackdown); mix(p->usedown); mix(p->cheats); mix(p->refire);
        mix(p->killcount); mix(p->itemcount); mix(p->secretcount); mix(p->damagecount); mix(p->bonuscount);
        mix(p->extralight); mix(p->fixedcolormap);
        // Whoever hurt the player last may have been in the level before this one, and be gone.
        mix(p->damagecount ? place(p->attacker) : 1);
        for (const char *c = p->message; c && *c; c++) mix(*c);
        if (p->cmd.chatchar) mix(p->cmd.chatchar); // what the player sends to the others
        for (int j = 0; j < NUMPSPRITES; j++) {
            pspdef_t *s = &p->psprites[j];
            mix(s->state ? s->state - states : -1);
            if (s->state) { mix(s->tics); mix(s->sx); mix(s->sy); }
        }
    }
    for (int i = 0; i < numsectors; i++) {
        sector_t *s = &sectors[i];
        mix(s->floorheight); mix(s->ceilingheight); mix(s->floorpic); mix(s->ceilingpic); mix(s->lightlevel);
        mix(s->special); mix(s->tag); mix(s->soundtraversed); mix(place(s->soundtarget)); mix(s->specialdata != 0);
        for (mobj_t *m = s->thinglist; m; m = m->snext) mix(place(m));
    }
    for (int i = 0; i < numlines; i++) { mix(lines[i].special); mix(lines[i].flags); mix(lines[i].tag); }
    for (int i = 0; i < numsides; i++) {
        side_t *s = &sides[i];
        mix(s->toptexture); mix(s->midtexture); mix(s->bottomtexture); mix(s->textureoffset); mix(s->rowoffset);
    }
    for (thinker_t *t = thinkercap.next; t != &thinkercap; t = t->next) {
        int k = kind(t);
        mix(k);
        if (k == 1) {
            mobj_t *m = (mobj_t *)t;
            mix(m->x); mix(m->y); mix(m->z); mix(m->angle); mix(m->sprite); mix(m->frame); mix(m->floorz); mix(m->ceilingz);
            mix(m->radius); mix(m->height); mix(m->momx); mix(m->momy); mix(m->momz); mix(m->type); mix(m->tics);
            mix(m->state - states); mix(m->flags); mix(m->health); mix(m->movedir); mix(m->movecount); mix(m->reactiontime);
            mix(m->threshold); mix(m->lastlook); mix(place(m->target)); mix(m->tracer != 0);
            mix(m->spawnpoint.x); mix(m->spawnpoint.y); mix(m->spawnpoint.type); mix(m->spawnpoint.options);
        } else if (k == 2) {
            ceiling_t *c = (ceiling_t *)t;
            mix(c->type); mix(sector(c->sector)); mix(c->bottomheight); mix(c->topheight); mix(c->speed); mix(c->crush);
            mix(c->direction); mix(c->tag); mix(c->olddirection);
        } else if (k == 3) {
            vldoor_t *d = (vldoor_t *)t;
            mix(d->type); mix(sector(d->sector)); mix(d->topheight); mix(d->speed); mix(d->direction); mix(d->topwait); mix(d->topcountdown);
        } else if (k == 4) {
            floormove_t *f = (floormove_t *)t;
            mix(f->type); mix(f->crush); mix(sector(f->sector)); mix(f->direction); mix(f->newspecial); mix(f->texture);
            mix(f->floordestheight); mix(f->speed);
        } else if (k == 5) {
            plat_t *p = (plat_t *)t;
            mix(sector(p->sector)); mix(p->speed); mix(p->low); mix(p->high); mix(p->wait); mix(p->count); mix(p->status);
            mix(p->oldstatus); mix(p->crush); mix(p->tag); mix(p->type);
        } else if (k == 6) {
            lightflash_t *f = (lightflash_t *)t;
            mix(sector(f->sector)); mix(f->count); mix(f->maxlight); mix(f->minlight); mix(f->maxtime); mix(f->mintime);
        } else if (k == 7) {
            strobe_t *s = (strobe_t *)t;
            mix(sector(s->sector)); mix(s->count); mix(s->minlight); mix(s->maxlight); mix(s->darktime); mix(s->brighttime);
        } else if (k == 8) {
            glow_t *g = (glow_t *)t;
            mix(sector(g->sector)); mix(g->minlight); mix(g->maxlight); mix(g->direction);
        } else if (k == 9) {
            fireflicker_t *f = (fireflicker_t *)t;
            mix(sector(f->sector)); mix(f->count); mix(f->maxlight); mix(f->minlight);
        }
    }
    return h;
}

// Whether this WAD has pictures for it: Doom has none for Doom II's monsters.
static int drawn(int state) { return !state || sprites[states[state].sprite].numframes; }

static int known(int type) {
    mobjinfo_t *i = &mobjinfo[type];
    return drawn(i->spawnstate) && drawn(i->seestate) && drawn(i->missilestate) && drawn(i->deathstate);
}

// Some monster, or the player.
static mobj_t *somebody(mobj_t *player) {
    int n = pick(8);
    for (thinker_t *t = thinkercap.next; t != &thinkercap; t = t->next) {
        mobj_t *m = (mobj_t *)t;
        if (kind(t) == 1 && (m->flags & MF_COUNTKILL) && m->health > 0 && n-- == 0) return m;
    }
    return player;
}

static void try_line(int n, mobj_t *player) {
    int special = n % 141 + 1;
    // Ones that end the level, and ones that never stop: a level only has room for 30.
    if (special == 11 || special == 51 || special == 52 || special == 124) return;
    if ((special == 53 || special == 87) && n > 141) return;
    int found = 0, from = pick(numlines);
    for (int i = 0; i < numlines && !found; i++) {
        line_t *l = &lines[(from + i) % numlines];
        if (!l->tag || l->sidenum[1] == -1) continue;
        found = 1;
        int keep = l->special;
        mobj_t *who = pick(4) ? player : somebody(player);
        l->special = special;
        P_CrossSpecialLine(l - lines, pick(6) == 0, who);
        if (l->special) P_ShootSpecialLine(who, l);
        if (l->special) P_UseSpecialLine(who, l, 0);
        l->special = keep;
    }
}

// A new thing somewhere `far` units from the player, in sight if there's room.
static mobj_t *bring(mobj_t *player, int type, int far) {
    extern const fixed_t *finecosine;
    for (int tries = 0;; tries++) {
        int a = pick(8192);
        fixed_t x = player->x + far * finecosine[a], y = player->y + far * finesine[a];
        mobj_t *m = P_SpawnMobj(x, y, mobjinfo[type].flags & MF_SPAWNCEILING ? ONCEILINGZ : ONFLOORZ, type);
        // Deathmatch puts picked-up items back by these.
        m->spawnpoint.x = x >> FRACBITS; m->spawnpoint.y = y >> FRACBITS; m->spawnpoint.type = mobjinfo[type].doomednum;
        if (!far || tries == 20 || (P_CheckPosition(m, x, y) && P_CheckSight(m, player))) return m;
        P_RemoveMobj(m);
    }
}

static void rare(player_t *p, int n) {
    mobj_t *me = p->mo;
    int specials[] = { 5, 7, 16, 4, 9, 11 };
    sector_t *here = me->subsector->sector, *there = &sectors[pick(numsectors)];
    here->special = specials[n % 6];
    me->z = here->floorheight;
    if (n % 6 == 5) { p->health = me->health = 60; if (n != 41) here->special = 4; }
    if (n % 3 == 0) p->powers[pw_ironfeet] = 0;
    if (n % 5 == 0) p->powers[pick(NUMPOWERS)] = 1 + pick(200);
    p->pendingweapon = n % 4 == 1 ? wp_fist : p->pendingweapon;
    if (n % 4 == 3) p->attackdown = false;
    switch (pick(6)) {
    case 0: P_SpawnLightFlash(there); break;
    case 1: P_SpawnFireFlicker(there); break;
    case 2: P_SpawnGlowingLight(there); break;
    case 3: P_SpawnStrobeFlash(there, FASTDARK, pick(2)); break;
    case 4: if (!there->specialdata) { P_SpawnDoorCloseIn30(there); ((vldoor_t *)there->specialdata)->topcountdown = 20; } break;
    case 5: if (!there->specialdata) { P_SpawnDoorRaiseIn5Mins(there, 0); ((vldoor_t *)there->specialdata)->topcountdown = 20; } break;
    }
    if (n % 8 == 2) { // more things in a shot's way than the list has room for
        mobj_t *many[134];
        int far = 40 * FRACUNIT, a = me->angle >> ANGLETOFINESHIFT;
        for (int i = 0; i < 134; i++) many[i] = P_SpawnMobj(me->x + FixedMul(far, finecosine[a]), me->y + FixedMul(far, finesine[a]), ONFLOORZ, MT_MISC10);
        P_AimLineAttack(me, me->angle, 64 * FRACUNIT);
        for (int i = 0; i < 134; i++) P_RemoveMobj(many[i]);
    }
    if (n % 8 == 4) { // more special lines crossed at once than there's room for
        fixed_t r = me->radius;
        short keep[2000];
        extern int numspechit;
        for (int i = 0; i < numlines && i < 2000; i++) { keep[i] = lines[i].special; lines[i].special = 1; }
        for (int i = 0; i < 40; i++) {
            line_t *l = &lines[pick(numlines)];
            for (me->radius = r; me->radius < 200 * FRACUNIT; me->radius += 8 * FRACUNIT)
                if (!P_CheckPosition(me, l->v1->x + 1, l->v1->y + 1) || numspechit > 9) break;
        }
        for (int i = 0; i < numlines && i < 2000; i++) lines[i].special = keep[i];
        me->radius = r;
        P_CheckPosition(me, me->x, me->y);
    }
    for (int i = 0; i < MAXPLAYERS; i++)
        if (n % 9 == i && playeringame[i] && i != consoleplayer && players[i].mo) P_DamageMobj(players[i].mo, me, pick(3) ? me : 0, 10000);
    if (n % 16 == 15 && known(MT_KEEN)) P_DamageMobj(bring(me, MT_KEEN, 90), me, me, 10000);
    if (n % 16 == 9 && known(MT_BOSSBRAIN)) {
        mobj_t *brain = bring(me, MT_BOSSBRAIN, 200);
        P_SetMobjState(brain, pick(2) ? S_BRAIN_PAIN : S_BRAIN_DIE1);
    }
}

static void leave(player_t *p, int n) {
    int exits[] = { 11, 51, 52, 124 };
    line_t *l = &lines[pick(numlines)];
    if (n % 5 == 4) { levelTimer = true; levelTimeCount = 2; return; }
    l->special = exits[n % 5];
    if (n % 5 < 2) P_UseSpecialLine(p->mo, l, 0); else P_CrossSpecialLine(l - lines, 0, p->mo);
}

void tour_step(void) {
    static int last;
    speak();
    if (!modes || gametic == last || paused) return;
    last = gametic;
    if (gamestate == GS_INTERMISSION && gametic % 40 == 0) G_WorldDone();
    if (gamestate != GS_LEVEL) return;
    player_t *p = &players[consoleplayer];
    mobj_t *me = p->mo;
    int t = gametic - started;
    if (!me || p->playerstate != PST_LIVE) return;
    if (!(modes & 16) || t % 40 > 2) p->cheats |= CF_GODMODE;
    if ((modes & 1) && t % 3 == 0) try_line(t / 3, me);
    if ((modes & 2) && t % 12 == 0) {
        int type = (t / 12) % NUMMOBJTYPES;
        if (mobjinfo[type].seestate && type != MT_PLAYER && known(type) && !(type == MT_BOSSSPIT && (modes & 64))) {
            // The thing that throws monsters needs places to throw them. The engine forgets to look for
            // them again when it loads a game, so it isn't in tours that do that.
            for (int i = 0; i < 3 && type == MT_BOSSSPIT; i++) bring(me, MT_BOSSTARGET, 100 + pick(300));
            mobj_t *m = bring(me, type, 60 + pick(400));
            m->target = me;
            P_SetMobjState(m, mobjinfo[type].seestate);
        }
    }
    if ((modes & 4) && t % 4 == 0) {
        int type = pick(NUMMOBJTYPES);
        if ((mobjinfo[type].flags & MF_SPECIAL) && known(type)) {
            if (pick(3) == 0) p->health = me->health = 1 + pick(120);
            if (pick(9) == 0) memset(p->cards, 0, sizeof p->cards);
            if (pick(9) == 0) memset(p->weaponowned + 2, 0, 7 * sizeof p->weaponowned[0]);
            if (pick(9) == 0) memset(p->ammo, 0, sizeof p->ammo);
            mobj_t *m = bring(me, type, 0);
            if (pick(4) == 0) m->flags |= MF_DROPPED;
            P_TryMove(me, me->x + 1, me->y);
        }
    }
    if ((modes & 8) && t % 50 == 0) {
        for (int i = 0; i < NUMWEAPONS; i++) p->weaponowned[i] = true;
        for (int i = 0; i < NUMAMMO; i++) p->ammo[i] = pick(5) ? p->maxammo[i] : pick(6);
        if (pick(3) == 0) p->cheats ^= CF_NOCLIP;
        p->pendingweapon = (t / 50) % (sprites[SPR_SHT2].numframes ? NUMWEAPONS : NUMWEAPONS - 1);
    }
    if ((modes & 16) && t % 40 < 3) {
        p->cheats &= ~CF_GODMODE;
        if (me->health < 60) p->health = me->health = 100;
        mobj_t *who = somebody(0);
        P_DamageMobj(me, who, who, 1 + pick(40));
    }
    if ((modes & 32) && t % 60 == 59) {
        mobj_t *first = somebody(0);
        int type = first ? first->type : -1;
        for (thinker_t *th = thinkercap.next, *next; th != &thinkercap; th = next) {
            mobj_t *m = (mobj_t *)th;
            next = th->next;
            if (kind(th) != 1 || m->type != type || m->health <= 0) continue;
            // One pick to a line: the order inside a call differs between Linux and Windows.
            mobj_t *by = pick(2) ? me : 0;
            P_DamageMobj(m, by, me, pick(2) ? 10000 : m->health + 1);
        }
    }
    if ((modes & 8) && t % 25 == 0) {
        p->attackdown = false;
        // Something to hit with a fist or a saw, in reach.
        if (p->readyweapon == wp_fist || p->readyweapon == wp_chainsaw) {
            mobj_t *m = bring(me, MT_SERGEANT, 48);
            m->target = me;
            P_SetMobjState(m, mobjinfo[MT_SERGEANT].seestate);
            me->angle = R_PointToAngle2(me->x, me->y, m->x, m->y) + (pick(400) - 200) * 1000000;
        }
    }
    if ((modes & 8) && t % 70 == 69) { p->cmd.buttons = BT_CHANGE | pick(8) << BT_WEAPONSHIFT; }
    if ((modes & 128) && t % 40 == 20) rare(p, t / 40);
    if ((modes & 256) && t % 200 == 199) leave(p, t / 200);
    if ((modes & 64) && t % 300 == 200) G_SaveGame(5, "TOUR");
    if ((modes & 64) && t % 300 == 280) G_LoadGame(5);
}
