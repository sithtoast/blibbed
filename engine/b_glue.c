// doom-blood: what the Blood code needs from C, for as long as other C files share it.
#include <stdint.h>
#include <stdio.h>
#include "doomtype.h"
#include "i_system.h"
#include "m_argv.h"
#include "m_misc.h"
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
void glue_warn(const uint8_t *text, size_t len) { fprintf(stderr, "%.*s", (int)len, text); }
void glue_change_tag(void *ptr, int32_t tag) { Z_ChangeTag(ptr, tag); }

// Blood drops a function that only C calls unless something asks for its address.
void glue_keep(uint64_t address) { (void)address; }

void glue_call(void (*f)(void *), void *on) { f(on); }

// What the original found in memory when it read or wrote past the end of something, or what
// -donut and -spechit say it did.
static int donut[2] = { 0, 0x16 };

static void read_donut(void)
{
    static boolean done;
    if (done) return;
    done = true;
    int p = M_CheckParmWithArgs("-donut", 2);
    if (p <= 0) return;
    M_StrToInt(myargv[p + 1], &donut[0]);
    M_StrToInt(myargv[p + 2], &donut[1]);
    extern int numflats;
    if (donut[1] >= numflats) {
        fprintf(stderr, "DonutOverrun: The second parameter for \"-donut\" switch should be greater than 0 and less than "
                "number of flats (%d). Using default value (%d) instead. \n", numflats, 0x16);
        donut[1] = 0x16;
    }
}

int32_t glue_donut_height(void) { read_donut(); return donut[0]; }
int32_t glue_donut_pic(void) { read_donut(); return (short)donut[1]; }

int32_t glue_spechit_base(void)
{
    static int base;
    if (!base) {
        int p = M_CheckParmWithArgs("-spechit", 1);
        if (p > 0) M_StrToInt(myargv[p + 1], &base);
        else base = 0x01C09C98;
    }
    return base;
}
