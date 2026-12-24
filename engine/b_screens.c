// doom-blood: new file. The status bar and the menus are Blood (src/bar.blood, src/menu.blood). This is
// where the engine calls them, and what it still shares with them.
#include <stdint.h>
#include <stdlib.h>
#include "am_map.h"
#include "i_system.h"
#include "m_menu.h"
#include "st_stuff.h"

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

static void *bar, *menu;

// What you choose in the menus, and whether one is open.
int mouseSensitivity = 5, showMessages = 1, detailLevel = 0, screenblocks = 10;
boolean menuactive, inhelpscreens;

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
    if (ev->type == ev_keyup && ev->data1 == AM_MSGENTERED) blood_bar_refresh(bar);
    if (ev->type == ev_keydown) blood_bar_key(bar, (uint8_t)ev->data2);
    return false;
}

void M_Init(void) { menu = make(blood_menu_size()); blood_menu_open(menu); }
void M_Ticker(void) { blood_menu_tic(menu); }
void M_Drawer(void) { blood_menu_draw(menu); }
void M_StartControlPanel(void) { blood_menu_show(menu); }
boolean M_Responder(event_t *ev) { return ev->type == ev_keydown && blood_menu_key(menu, ev->data1, ev->data2); }
