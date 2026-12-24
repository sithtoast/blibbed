// doom-blood: new file. Start-up, the loop that runs the tics, the title screen, demos and the drawing
// of each frame are Blood (src/start.blood, src/loop.blood, src/game.blood, src/input.blood,
// src/title.blood, src/demos.blood, src/display.blood, src/melt.blood). This is where the engine and host.c call them, and
// what it shares with them.
#include <stdint.h>
#include <stdlib.h>
#include "b_glue.h"
#include "d_event.h"
#include "d_main.h"
#include "doomstat.h"
#include "b_play.h"
#include "m_menu.h"
#include "r_local.h"
#include "s_sound.h"

void R_ExecuteSetViewSize(void);

extern int blood_start(void *demo, void *title);
extern uint64_t blood_demo_size(void);
extern void blood_demo_play(void *d);
extern void blood_demo_read(void *d, ticcmd_t *cmd);
extern void blood_demo_write(void *d, ticcmd_t *cmd);
extern void blood_demo_finish(void *d);
extern uint64_t blood_title_size(void);
extern void blood_title_restart(void *t);
extern void blood_title_tic(void *t);
extern void blood_title_draw(void *t);
extern void blood_title_next(void *t, void *demo);
extern uint64_t blood_loop_size(void);
extern void blood_loop_start(void *l);
extern void blood_loop_run(void *l);
extern void blood_loop_catch_up(void *l);
extern uint64_t blood_display_size(void);
extern void blood_display_open(void *d, int hidden);
extern void blood_display_draw(void *d);
extern void blood_video_open(void);
extern uint64_t blood_melt_size(void);
extern void blood_melt_keep_old(void *m, const uint8_t *screen, uint64_t size);
extern void blood_melt_start(void *m, uint8_t *screen, uint64_t size);
extern int blood_melt_run(void *m, int tics, uint8_t *screen, uint64_t size);

static void *demo, *title, *display, *melt, *loop;

// What the options say.
boolean nomonsters, respawnparm, fastparm;
// The screen the last frame showed. A melt starts when it's not the one to show now.
gamestate_t wipegamestate = GS_DEMOSCREEN;
// The title screen's next part is due.
boolean advancedemo;
boolean timingdemo;
// Doom II without its first level is a demonstration for shops, and takes no input.
boolean storedemo;

// Keys, and the tics that are due. Drawing calls it too, so that neither waits for the other.
void NetUpdate(void) { blood_loop_catch_up(loop); }

void title_next(void) { blood_title_next(title, demo); }
void G_DoPlayDemo(void) { blood_demo_play(demo); }
void G_ReadDemoTiccmd(ticcmd_t *cmd) { blood_demo_read(demo, cmd); }
void G_WriteDemoTiccmd(ticcmd_t *cmd) { blood_demo_write(demo, cmd); }
void G_CheckDemoStatus(void) { if (demo) blood_demo_finish(demo); }

void D_StartTitle(void) { blood_title_restart(title); }
void D_PageTicker(void) { blood_title_tic(title); }
void D_PageDrawer(void) { blood_title_draw(title); }

void melt_keep_old(void) { blood_melt_keep_old(melt, glue_screen_at, SCREEN_SIZE); }
void melt_start(void) { blood_melt_start(melt, glue_screen_at, SCREEN_SIZE); }
int melt_run(int tics) { return blood_melt_run(melt, tics, glue_screen_at, SCREEN_SIZE); }

void engine_frame(void)
{
    blood_loop_run(loop);
    S_UpdateSounds(players[consoleplayer].mo);
    blood_display_draw(display);
}

void engine_start(void)
{
    demo = glue_make(blood_demo_size());
    title = glue_make(blood_title_size());
    display = glue_make(blood_display_size());
    melt = glue_make(blood_melt_size());
    loop = glue_make(blood_loop_size());
    blood_display_open(display, blood_start(demo, title));
    blood_loop_run(loop);
    blood_video_open();
    R_ExecuteSetViewSize();
    blood_loop_start(loop);
    engine_frame();
}
