// doom-blood: new file. Start-up, the title screen, demos and the drawing of each frame are Blood (src/start.blood,
// src/title.blood, src/demos.blood, src/display.blood, src/melt.blood). This is where the engine and host.c call them, and
// what it shares with them.
#include <stdint.h>
#include <stdlib.h>
#include "d_event.h"
#include "d_loop.h"
#include "d_main.h"
#include "doomgeneric.h"
#include "doomstat.h"
#include "g_game.h"
#include "i_system.h"
#include "i_video.h"
#include "m_argv.h"
#include "m_menu.h"
#include "r_local.h"
#include "s_sound.h"
#include "v_video.h"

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
extern int blood_miss_players(const boolean *here);
extern uint64_t blood_display_size(void);
extern void blood_display_open(void *d, int hidden);
extern void blood_display_draw(void *d);
extern uint64_t blood_melt_size(void);
extern void blood_melt_keep_old(void *m, const uint8_t *screen, uint64_t size);
extern void blood_melt_start(void *m, uint8_t *screen, uint64_t size);
extern int blood_melt_run(void *m, int tics, uint8_t *screen, uint64_t size);

static void *demo, *title, *display, *melt;

// What the options say.
boolean nomonsters, respawnparm, fastparm;
// The screen the last frame showed. A melt starts when it's not the one to show now.
gamestate_t wipegamestate = GS_DEMOSCREEN;
// The title screen's next part is due.
boolean advancedemo;
boolean timingdemo;
// Doom II without its first level is a demonstration for shops, and takes no input.
boolean storedemo;
ticcmd_t *netcmds;
pixel_t *DG_ScreenBuffer;

int32_t glue_argument_count(void) { return myargc; }
char *glue_argument(int32_t i) { return myargv[i]; }

static void *make(uint64_t size)
{
    void *p = calloc(1, size);
    if (!p) I_Error("b_start: out of memory");
    return p;
}

static void take_events(void)
{
    event_t *ev;
    if (storedemo) return;
    while ((ev = D_PopEvent())) if (!M_Responder(ev)) G_Responder(ev);
}

static void run_tic(ticcmd_t *cmds, boolean *here)
{
    if (blood_miss_players(here) && demorecording) G_CheckDemoStatus();
    netcmds = cmds;
    if (advancedemo) blood_title_next(title, demo);
    G_Ticker();
}

// Gives the loop in d_loop.c what it runs, for a game of one player.
void glue_join(void)
{
    static loop_interface_t loop = { take_events, G_BuildTiccmd, run_tic, M_Ticker };
    net_gamesettings_t settings = { 0 };
    D_RegisterLoopCallbacks(&loop);
    D_StartNetGame(&settings, NULL);
}

void G_DoPlayDemo(void) { blood_demo_play(demo); }
void G_ReadDemoTiccmd(ticcmd_t *cmd) { blood_demo_read(demo, cmd); }
void G_WriteDemoTiccmd(ticcmd_t *cmd) { blood_demo_write(demo, cmd); }
void G_CheckDemoStatus(void) { blood_demo_finish(demo); }

void D_StartTitle(void) { blood_title_restart(title); }
void D_PageTicker(void) { blood_title_tic(title); }
void D_PageDrawer(void) { blood_title_draw(title); }

void melt_keep_old(void) { blood_melt_keep_old(melt, I_VideoBuffer, SCREENWIDTH * SCREENHEIGHT); }
void melt_start(void) { blood_melt_start(melt, I_VideoBuffer, SCREENWIDTH * SCREENHEIGHT); }
int melt_run(int tics) { return blood_melt_run(melt, tics, I_VideoBuffer, SCREENWIDTH * SCREENHEIGHT); }

void engine_frame(void)
{
    TryRunTics();
    S_UpdateSounds(players[consoleplayer].mo);
    blood_display_draw(display);
}

void engine_start(int count, char **arguments)
{
    myargc = count;
    myargv = arguments;
    DG_ScreenBuffer = make(DOOMGENERIC_RESX * DOOMGENERIC_RESY * sizeof *DG_ScreenBuffer);
    demo = make(blood_demo_size());
    title = make(blood_title_size());
    display = make(blood_display_size());
    melt = make(blood_melt_size());
    I_AtExit(G_CheckDemoStatus, true);
    blood_display_open(display, blood_start(demo, title));
    TryRunTics();
    I_InitGraphics();
    V_RestoreBuffer();
    R_ExecuteSetViewSize();
    D_StartGameLoop();
    engine_frame();
}
