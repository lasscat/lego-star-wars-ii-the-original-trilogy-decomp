#include "m2c.h"

extern u32 data_027e022c[];

#pragma define_section INIT ".init"    \
                            ".init" RX
__declspec(INIT) void __sinit_020e4ec8(void) {
    data_027e022c[0] = 0x8;
}
