#include "m2c.h"

enum {
    FX_ONE = 0x1000 /* 1.0 in Q20.12 fixed point */
};

/* Contiguous Q20.12 fixed-point constants at data_020ff9a0..data_020ff9a8:
 * - +0x0 (data_020ff9a0): 1.0 (0x1000), read e.g. in func_0209f30c and func_0206a1f4.
 * - +0x4 (data_020ff9a4): 0.5 (0x800), read e.g. in func_02069db8 and func_0206a1f4.
 * - +0x8 (data_020ff9a8): 0.0 (0), read as zero scalar/component in func_020ac130, func_020932e8, etc.
 */
typedef struct {
    s32 one;
    s32 half;
    s32 zero;
} FxConstants;

extern FxConstants data_020ff9a0;
extern s32 data_020ff9ac;

extern void func_02007f24(s32 *out, f64 val); /* *out = (s32)(val * 4096.0): f64 to Q20.12 */

/*
 * Static initializer registered in .ctor table data_020fcc1c.
 * Populates global Q20.12 fixed-point constants: pi (from f32 literal 3.1415927f)
 * in data_020ff9ac, and (1.0, 0.5, 0.0) across data_020ff9a0..data_020ff9a8.
 * Store/call order preserves the original schedule and literal pool.
 * Note: requires .init placement (#pragma define_section INIT / __declspec(INIT)) when integrated.
 */
#pragma define_section INIT ".init"    \
                            ".init" RX
__declspec(INIT) void __sinit_020e57ac(void) {
    func_02007f24(&data_020ff9ac, 3.1415927f);
    data_020ff9a0.zero = 0;
    func_02007f24(&data_020ff9a0.half, 0.5);
    data_020ff9a0.one = FX_ONE;
}
