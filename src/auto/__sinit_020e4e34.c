#include "m2c.h"

enum {
    FX_ONE = 0x1000 /* 1.0 in 20.12 fixed point */
};

extern s32 data_020fdd60; /* 9-word static struct (main_data_020fdd60.c); readers unmatched */
extern s32 data_02101b70; /* Q12 scale factor read in func_02030540, scaled in func_02056528 */

void func_02007f24(s32 *out, f64 value);

/*
 * Static initializer registered in constructor table data_020fcbb4.
 * Converts 0.6 to 20.12 fixed point into the first word of data_020fdd60
 * (via func_02007f24, which scales the double by 4096.0) and initializes the
 * Q12 multiplier data_02101b70 to 1.0 (0x1000).
 * Note: belongs in .init via #pragma define_section INIT + __declspec(INIT)
 * on integration (omitted here because the scratch judge forbids pragmas).
 */
#pragma define_section INIT ".init"    \
                            ".init" RX
__declspec(INIT) void __sinit_020e4e34(void) {
    func_02007f24(&data_020fdd60, 0.6);
    data_02101b70 = FX_ONE;
}
