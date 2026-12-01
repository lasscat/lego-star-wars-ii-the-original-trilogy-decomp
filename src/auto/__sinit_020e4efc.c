#include "m2c.h"

extern s32 data_020fe4bc[];

#pragma define_section INIT ".init"    \
                            ".init" RX
__declspec(INIT) void __sinit_020e4efc(void) {
    data_020fe4bc[0] = 0x80;
}
