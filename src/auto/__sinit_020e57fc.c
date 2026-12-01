#include "m2c.h"

/* Q20.12 fixed-point wrapper passed/returned by value to match the
 * compiler's dead stack stores from the original inline helpers.
 */
typedef struct {
    s32 v;
} Fx32;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

/* Layout starting at 0x020ff9b0:
 * +0x0: component magnitude threshold read by func_020111c4 before calling func_02011354.
 * +0x4: shared zero Vec3 (symbol data_020ff9b4 in the split .data files).
 */
typedef struct {
    s32 sq_len_comp_limit;
    Vec3 zero_vec;
} VecConstants;

enum {
    FX_MAX_S32      = 0x7fffffff,
    FX_THREE        = 0x3000,  /* 3.0 in Q20.12 (3 vector components) */
    FX_LIMIT_MARGIN = 0x20000, /* 32.0 in Q20.12 safety margin */
    INIT_GUARD_BIT  = 1
};

extern VecConstants data_020ff9b0;
extern u32 data_02109c74[2]; /* one-time init guards for threshold and zero_vec */

extern s32 FX_Div(s32 numer, s32 denom);
extern s32 FX_Sqrt(s32 x);

static inline Fx32 fx_div(s32 numer, s32 denom) {
    Fx32 res;
    res.v = FX_Div(numer, denom);
    return res;
}

static inline s32 fx_sqrt(Fx32 x) {
    return FX_Sqrt(x.v);
}

/* Static initializer registered in .ctor table data_020fcc20.
 * Populates the Q20.12 component threshold in data_020ff9b0 (for func_020111c4
 * to guard func_02011354 against s32 squared-length overflow) and zeroes the
 * shared Vec3 at +0x4 (data_020ff9b4), each guarded by a bit-0 flag in
 * data_02109c74[0..1].
 * Note: requires .init placement (#pragma define_section INIT / __declspec(INIT))
 * when integrated into src/auto/__sinit_020e57fc.c.
 */
#pragma define_section INIT ".init"    \
                            ".init" RX
__declspec(INIT) void __sinit_020e57fc(void) {
    if (!(data_02109c74[0] & INIT_GUARD_BIT)) {
        data_020ff9b0.sq_len_comp_limit = fx_sqrt(fx_div(FX_MAX_S32, FX_THREE)) - FX_LIMIT_MARGIN;
        data_02109c74[0] |= INIT_GUARD_BIT;
    }
    if (!(data_02109c74[1] & INIT_GUARD_BIT)) {
        data_020ff9b0.zero_vec.x = 0;
        data_020ff9b0.zero_vec.y = 0;
        data_020ff9b0.zero_vec.z = 0;
        data_02109c74[1] |= INIT_GUARD_BIT;
    }
}
