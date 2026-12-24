// doom-blood: new file. What the Blood code keeps in C's memory, and the parts of C's library that it can't call itself.
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "b_glue.h"
#include "w_wad.h"

static lumpinfo_t *lumps;
static uint32_t lump_count;
static lumpinfo_t **lump_hash;

lumpinfo_t *glue_lumps(void) { return lumps; }
uint32_t glue_lump_count(void) { return lump_count; }
void glue_set_lumps(lumpinfo_t *all, uint32_t count) { lumps = all; lump_count = count; }
lumpinfo_t **glue_hash(void) { return lump_hash; }
void glue_set_hash(lumpinfo_t **hash) { lump_hash = hash; }

void glue_print(const uint8_t *text, size_t len) { printf("%.*s", (int)len, text); }
void glue_warn(const uint8_t *text, size_t len) { fprintf(stderr, "%.*s", (int)len, text); }

// Keeps a function that only C calls: Blood would drop it, if nothing asked for its address.
void glue_keep(uint64_t address) { (void)address; }

// The zone (src/zone.blood), and what src/patches.blood draws on.
static uint8_t *zone, *canvas;
uint8_t *glue_screen_at;
uint8_t *glue_zone(void) { return zone; }
void glue_set_zone(uint8_t *at) { zone = at; }
uint8_t *glue_screen(void) { return glue_screen_at; }
void glue_set_screen(uint8_t *at) { glue_screen_at = at; }
uint8_t *glue_canvas(void) { return canvas; }
void glue_set_canvas(uint8_t *at) { canvas = at; }

// For src/video.blood.
static uint32_t colours[256], pixels[640 * 400];
static int32_t scale;
uint32_t *glue_colours(void) { return colours; }
uint32_t *glue_pixels(void) { return pixels; }
int32_t glue_scale(void) { return scale; }
void glue_set_scale(int32_t n) { scale = n; }

void *glue_make(uint64_t size)
{
    void *p = calloc(1, size);
    if (!p) { fprintf(stderr, "doom-blood: out of memory\n"); exit(1); }
    return p;
}
