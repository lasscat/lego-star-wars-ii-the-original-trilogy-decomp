#include "m2c.h"

typedef struct {
    u16 angle_limit; /* 0x0: unsigned angle diff threshold (func_02028be8) */
    s32 f4;          /* 0x4: initialized to 0x40000; reader not yet matched */
    s32 f8;          /* 0x8: read as q.c in func_02028db8 */
} Data020fdbb0;

extern Data020fdbb0 data_020fdbb0;

/*
 * Static initializer referenced from constructor table data_020fcba8.
 * Populates the defaults in data_020fdbb0; the +0x8, +0x0, +0x4 store order
 * preserves the compiler's exact instruction schedule and literal pool.
 */
#pragma define_section INIT ".init"    \
                            ".init" RX
__declspec(INIT) void __sinit_020e4d34(void) {
    data_020fdbb0.f8          = 0x40000;
    data_020fdbb0.angle_limit = 0x1555;
    data_020fdbb0.f4          = 0x40000;
}
