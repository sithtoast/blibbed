// doom-blood: new file. The renderer is Blood (src/view.blood and the files it names). This holds what other
// C files share with it, and gathers what it needs from the game.
#include <stddef.h>
#include <stdlib.h>
#include "doomdef.h"
#include "doomstat.h"
#include "d_loop.h"
#include "m_menu.h"
#include "p_local.h"
#include "r_local.h"
#include "r_sky.h"
#include "i_system.h"
#include "i_video.h"

int viewwidth, scaledviewwidth, viewheight, viewwindowx, viewwindowy;
int viewangleoffset, validcount = 1;
int skyflatnum, skytexture, skytexturemid;
int firstspritelump, numflats, numsprites;
int *flattranslation, *texturetranslation;
fixed_t *textureheight;
spritedef_t *sprites;
boolean setsizeneeded;
static int setblocks, setdetail;

// The same as World in src/view.blood.
typedef struct {
    const fixed_t *sine, *tangent;
    const angle_t *arctan;
    seg_t *segs;
    side_t *sides;
    sector_t *sectors;
    subsector_t *subsectors;
    node_t *nodes;
    byte *colormaps, *translations;
    void *textures;
    void *sprite_sizes;
    int *flattranslation, *texturetranslation;
    fixed_t *textureheight;
    spritedef_t *sprites;
    int numsides, numsectors, numsubsectors, numnodes;
    int validcount, skyflatnum, skytexture;
    int numtextures, firstflat, numflats, firstspritelump, numspritelumps, numsprites;
    int commercial;
} world_t;

// The same as Eye in src/view.blood: where the player looks from, and what's in their hands.
typedef struct {
    fixed_t x, y, z;
    angle_t angle;
    int extralight, fixedcolormap, light, shadowed;
    struct { int active, sprite, frame; fixed_t sx, sy; } hands[NUMPSPRITES];
} eye_t;

// The same as View in src/view.blood.
typedef struct { int width, scaled, height, x, y; } view_t;

extern uint64_t blood_render_size(void);
extern void blood_render_init(void *r, world_t *w);
extern void blood_render_resize(void *r, const world_t *w, int blocks, int low, view_t *out);
extern void blood_render_begin(void *r, const world_t *w, const eye_t *eye);
extern void blood_render_walls(void *r, uint8_t *screen, size_t len, const world_t *w);
extern void blood_render_planes(void *r, uint8_t *screen, size_t len, const world_t *w);
extern void blood_render_masked(void *r, uint8_t *screen, size_t len, const world_t *w, const eye_t *eye, int hands);
extern void blood_init_sprites(world_t *w, char **names, int modified);
extern void blood_precache(const world_t *w);
extern int blood_flat_number(const world_t *w, const char *name);
extern int blood_texture_number(const world_t *w, const char *name);
extern angle_t blood_point_to_angle(const world_t *w, fixed_t x1, fixed_t y1, fixed_t x2, fixed_t y2);
extern int blood_find_subsector(const world_t *w, fixed_t x, fixed_t y);
extern void blood_fill_border(void *r, const world_t *w);
extern void blood_draw_border(const void *r, uint8_t *screen, size_t len);
extern void blood_erase(const void *r, uint8_t *screen, size_t len, uint32_t from, int count);

static void *render;
static world_t world;

// The Blood code reads these structures by layout, so a change here must be made there too.
#define AT(type, field, offset) _Static_assert(offsetof(type, field) == offset, #type "." #field)
AT(seg_t, offset, 16); AT(seg_t, sidedef, 24); AT(seg_t, backsector, 48);
AT(side_t, toptexture, 8); AT(side_t, sector, 16); AT(line_t, flags, 24);
AT(sector_t, lightlevel, 12); AT(sector_t, validcount, 88); AT(sector_t, thinglist, 96);
AT(subsector_t, numlines, 8); AT(node_t, bbox, 16); AT(node_t, children, 48);
AT(mobj_t, x, 24); AT(mobj_t, snext, 40); AT(mobj_t, angle, 56); AT(mobj_t, frame, 64); AT(mobj_t, flags, 160);
AT(spritedef_t, spriteframes, 8); AT(spriteframe_t, lump, 4); AT(spriteframe_t, flip, 20);
_Static_assert(sizeof(seg_t) == 56 && sizeof(side_t) == 24 && sizeof(sector_t) == 128 && sizeof(subsector_t) == 16
    && sizeof(node_t) == 52 && sizeof(spritedef_t) == 16 && sizeof(spriteframe_t) == 28
    && sizeof(world_t) == 184 && sizeof(eye_t) == 72 && sizeof(view_t) == 20, "sizes");

// The level changes and animations run between frames, so this is refreshed before each use.
static const world_t *now(void) {
    world.segs = segs; world.sides = sides; world.sectors = sectors;
    world.subsectors = subsectors; world.nodes = nodes;
    world.numsides = numsides; world.numsectors = numsectors;
    world.numsubsectors = numsubsectors; world.numnodes = numnodes;
    world.validcount = validcount; world.skyflatnum = skyflatnum; world.skytexture = skytexture;
    return &world;
}

void R_Init(void) {
    render = calloc(1, blood_render_size());
    if (!render) I_Error("R_Init: out of memory");
    world.sine = finesine; world.tangent = finetangent; world.arctan = tantoangle;
    world.commercial = gamemode == commercial;
    blood_render_init(render, &world);
    firstspritelump = world.firstspritelump;
    numflats = world.numflats;
    flattranslation = world.flattranslation;
    texturetranslation = world.texturetranslation;
    textureheight = world.textureheight;
    R_SetViewSize(screenblocks, detailLevel);
}

void R_SetViewSize(int blocks, int detail) { setsizeneeded = true; setblocks = blocks; setdetail = detail; }

void R_ExecuteSetViewSize(void) {
    view_t v;
    setsizeneeded = false;
    blood_render_resize(render, now(), setblocks, setdetail, &v);
    viewwidth = v.width; scaledviewwidth = v.scaled; viewheight = v.height;
    viewwindowx = v.x; viewwindowy = v.y;
}

void R_RenderPlayerView(player_t *player) {
    eye_t eye = {
        .x = player->mo->x, .y = player->mo->y, .z = player->viewz,
        .angle = player->mo->angle + viewangleoffset,
        .extralight = player->extralight, .fixedcolormap = player->fixedcolormap,
        .light = player->mo->subsector->sector->lightlevel,
        .shadowed = player->powers[pw_invisibility] > 4 * 32 || player->powers[pw_invisibility] & 8,
    };
    size_t len = SCREENWIDTH * SCREENHEIGHT;
    for (int i = 0; i < NUMPSPRITES; i++) {
        pspdef_t *p = &player->psprites[i];
        eye.hands[i].active = p->state != NULL;
        if (!p->state) continue;
        eye.hands[i].sprite = p->state->sprite;
        eye.hands[i].frame = p->state->frame;
        eye.hands[i].sx = p->sx;
        eye.hands[i].sy = p->sy;
    }
    validcount++;
    const world_t *w = now();
    blood_render_begin(render, w, &eye);
    NetUpdate();
    blood_render_walls(render, I_VideoBuffer, len, w);
    NetUpdate();
    blood_render_planes(render, I_VideoBuffer, len, w);
    NetUpdate();
    blood_render_masked(render, I_VideoBuffer, len, w, &eye, viewangleoffset == 0);
    NetUpdate();
}

void R_InitSprites(char **names) {
    blood_init_sprites(&world, names, modifiedgame);
    sprites = world.sprites;
    numsprites = world.numsprites;
}

void R_PrecacheLevel(void) { if (!demoplayback) blood_precache(now()); }
int R_FlatNumForName(char *name) { return blood_flat_number(&world, name); }
int R_CheckTextureNumForName(char *name) { return blood_texture_number(&world, name); }

int R_TextureNumForName(char *name) {
    int i = R_CheckTextureNumForName(name);
    if (i == -1) I_Error("R_TextureNumForName: %.8s not found", name);
    return i;
}

angle_t R_PointToAngle2(fixed_t x1, fixed_t y1, fixed_t x2, fixed_t y2) {
    return blood_point_to_angle(&world, x1, y1, x2, y2);
}

subsector_t *R_PointInSubsector(fixed_t x, fixed_t y) { return &subsectors[blood_find_subsector(now(), x, y)]; }
void R_FillBackScreen(void) { blood_fill_border(render, &world); }
void R_DrawViewBorder(void) { blood_draw_border(render, I_VideoBuffer, SCREENWIDTH * SCREENHEIGHT); }
void R_VideoErase(unsigned from, int count) { blood_erase(render, I_VideoBuffer, SCREENWIDTH * SCREENHEIGHT, from, count); }
