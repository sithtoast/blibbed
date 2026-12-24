// doom-blood: what the Blood code needs from C, for as long as other C files share it.
#include <stdint.h>
#include <stdio.h>
#include "i_system.h"
#include "w_wad.h"
#include "z_zone.h"

// The lump table. r_data.c, r_things.c, d_main.c and w_checksum.c still read it directly.
lumpinfo_t *lumpinfo;
unsigned int numlumps;
static lumpinfo_t **lumphash;

lumpinfo_t *glue_lumps(void) { return lumpinfo; }
uint32_t glue_lump_count(void) { return numlumps; }
void glue_set_lumps(lumpinfo_t *lumps, uint32_t count) { lumpinfo = lumps; numlumps = count; }
lumpinfo_t **glue_hash(void) { return lumphash; }
void glue_set_hash(lumpinfo_t **hash) { lumphash = hash; }

// Blood can't call functions that take a variable number of arguments, or macros.
void glue_error(const uint8_t *text, size_t len) { I_Error("%.*s", (int)len, text); }
void glue_print(const uint8_t *text, size_t len) { printf("%.*s", (int)len, text); }
void glue_change_tag(void *ptr, int32_t tag) { Z_ChangeTag(ptr, tag); }

// Blood drops a function that only C calls unless something asks for its address.
void glue_keep(uint64_t address) { (void)address; }

void glue_call(void (*f)(void *), void *on) { f(on); }
