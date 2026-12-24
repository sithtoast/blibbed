// doom-blood: new file. The status bar, menus, map, messages and the screens after a level are Blood (src/bar.blood,
// src/menu.blood, src/map.blood, src/messages.blood, src/scores.blood, src/ending.blood). This is where the engine calls them, and what it shares with them.
#include <stdint.h>
#include <stdlib.h>
#include "am_map.h"
#include "f_finale.h"
#include "hu_stuff.h"
#include "i_system.h"
#include "i_video.h"
#include "m_menu.h"
#include "st_stuff.h"
#include "v_patch.h"
#include "wi_stuff.h"

extern uint64_t blood_bar_size(void);
extern void blood_bar_open(void *b);
extern void blood_bar_start(void *b);
extern void blood_bar_tic(void *b);
extern void blood_bar_draw(void *b, int full, int refresh);
extern void blood_bar_refresh(void *b);
extern void blood_bar_key(void *b, uint8_t key);
extern uint64_t blood_menu_size(void);
extern void blood_menu_open(void *m);
extern void blood_menu_tic(void *m);
extern void blood_menu_show(void *m);
extern void blood_menu_draw(void *m);
extern int blood_menu_key(void *m, int key, int typed);
extern uint64_t blood_map_size(void);
extern void blood_map_open(void *m);
extern void blood_map_tic(void *m);
extern void blood_map_close(void *m);
extern void blood_map_draw(void *m, uint8_t *screen, uint64_t size);
extern int blood_map_key(void *m, int key, uint8_t typed, int down);
extern uint64_t blood_messages_size(void);
extern void blood_messages_open(void *m);
extern void blood_messages_start(void *m);
extern void blood_messages_tic(void *m);
extern void blood_messages_draw(void *m);
extern void blood_messages_erase(void *m);
extern int blood_messages_key(void *m, int key, uint8_t typed, int down);
extern uint8_t blood_messages_next(void *m);
extern uint64_t blood_scores_size(void);
extern void blood_scores_start(void *s);
extern void blood_scores_tic(void *s);
extern void blood_scores_draw(void *s);
extern uint64_t blood_ending_size(void);
extern void blood_ending_start(void *e);
extern void blood_ending_tic(void *e);
extern void blood_ending_draw(void *e, uint8_t *screen, uint64_t size);
extern int blood_ending_key(void *e);

static void *bar, *menu, *map, *messages, *scores, *ending;

// What you choose in the menus, and whether one is open.
int mouseSensitivity = 5, showMessages = 1, detailLevel = 0, screenblocks = 10;
boolean menuactive, inhelpscreens;

boolean automapactive, chat_on;
// The next message shows even if messages are off.
boolean message_dontfuckwithme;
patch_t *hu_font[HU_FONTSIZE];

static void *make(uint64_t size)
{
    void *p = calloc(1, size);
    if (!p) I_Error("b_screens: out of memory");
    return p;
}

void ST_Init(void) { bar = make(blood_bar_size()); blood_bar_open(bar); }
void ST_Start(void) { blood_bar_start(bar); }
void ST_Ticker(void) { blood_bar_tic(bar); }
void ST_Drawer(boolean full, boolean refresh) { blood_bar_draw(bar, full, refresh); }

boolean ST_Responder(event_t *ev)
{
    if (ev->type == ev_keydown) blood_bar_key(bar, (uint8_t)ev->data2);
    return false;
}

void M_Init(void) { menu = make(blood_menu_size()); blood_menu_open(menu); }
void M_Ticker(void) { blood_menu_tic(menu); }
void M_Drawer(void) { blood_menu_draw(menu); }
void M_StartControlPanel(void) { blood_menu_show(menu); }
boolean M_Responder(event_t *ev) { return ev->type == ev_keydown && blood_menu_key(menu, ev->data1, ev->data2); }

static int is_key(event_t *ev) { return ev->type == ev_keydown || ev->type == ev_keyup; }

// What the map tells the status bar.
void screens_map_opened(void) { blood_bar_refresh(bar); }
void screens_map_closed(void) { blood_bar_key(bar, 0); }

void AM_Ticker(void) { blood_map_tic(map); }
void AM_Drawer(void) { blood_map_draw(map, I_VideoBuffer, SCREENWIDTH * SCREENHEIGHT); }
void AM_Stop(void) { blood_map_close(map); }
boolean AM_Responder(event_t *ev) { return is_key(ev) && blood_map_key(map, ev->data1, (uint8_t)ev->data2, ev->type == ev_keydown); }

void HU_Init(void)
{
    messages = make(blood_messages_size());
    blood_messages_open(messages);
    map = make(blood_map_size());
    blood_map_open(map);
}
void HU_Start(void) { blood_messages_start(messages); }
void HU_Ticker(void) { blood_messages_tic(messages); }
void HU_Drawer(void) { blood_messages_draw(messages); }
void HU_Erase(void) { blood_messages_erase(messages); }
char HU_dequeueChatChar(void) { return blood_messages_next(messages); }
boolean HU_Responder(event_t *ev) { return is_key(ev) && blood_messages_key(messages, ev->data1, (uint8_t)ev->data2, ev->type == ev_keydown); }

void WI_Start(void) { if (!scores) scores = make(blood_scores_size()); blood_scores_start(scores); }
void WI_Ticker(void) { blood_scores_tic(scores); }
void WI_Drawer(void) { blood_scores_draw(scores); }

void F_StartFinale(void) { if (!ending) ending = make(blood_ending_size()); blood_ending_start(ending); }
void F_Ticker(void) { blood_ending_tic(ending); }
void F_Drawer(void) { blood_ending_draw(ending, I_VideoBuffer, SCREENWIDTH * SCREENHEIGHT); }
boolean F_Responder(event_t *ev) { return ev->type == ev_keydown && blood_ending_key(ending); }
