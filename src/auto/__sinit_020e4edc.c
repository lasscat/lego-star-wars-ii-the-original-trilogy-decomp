#include "m2c.h"

/* Initialized values in data_020fe498 (16-byte global; words 2..3 stay zero). */
enum {
    PLANE_DIST_OFFSET = 0x333, /* ~0.2 in 20.12 fixed point */
    PROJ_DOT_TARGET   = 0x10
};

extern s32 data_020fe498[];

/* Static initializer registered in the .ctor table (data_020fcbc4).
 * Populates the two nonzero thresholds in data_020fe498 used by the
 * plane/contact projection helpers:
 * - [0] (0x333): plane distance offset subtracted from plane->d in func_0204e5a0.
 * - [1] (0x10): target dot product subtracted from in func_0204da60 and func_0204dbd8.
 */
#pragma define_section INIT ".init"    \
                            ".init" RX
__declspec(INIT) void __sinit_020e4edc(void) {
    data_020fe498[0] = PLANE_DIST_OFFSET;
    data_020fe498[1] = PROJ_DOT_TARGET;
}
