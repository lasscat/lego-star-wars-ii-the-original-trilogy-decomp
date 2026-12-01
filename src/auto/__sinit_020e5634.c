#include "m2c.h"

/* Three 16-byte parameter rows (four 20.12 fixed-point values each) starting at
 * data_020ff820. func_0204fa60 indexes this table by self->f2 and passes the row's
 * four columns (data_020ff820..020ff82c) to func_0204ff60, func_0204ec14,
 * func_0204f014, and func_0204e66c; exact per-column semantics remain unproved
 * until func_0204ec14 and func_0204e66c are reconstructed.
 */
typedef struct {
    s32 f0; /* 0x0: column 0 (data_020ff820[i]) */
    s32 f4; /* 0x4: column 1 (data_020ff824[i]) */
    s32 f8; /* 0x8: column 2 (data_020ff828[i]) */
    s32 fc; /* 0xC: column 3 (data_020ff82c[i]) */
} Row;

extern Row data_020ff820[];

extern void func_02007f24(s32 *out, f64 value);

/* Convert a double-precision constant to 20.12 fixed point (4096.0 * value).
 * Each call allocates its own stack output slot so stores interleave as in the binary.
 */
static inline s32 fx32_from_double(f64 value) {
    s32 result;
    func_02007f24(&result, value);
    return result;
}

/* Static initializer registered in .ctor table data_020fcc18.
 * Populates the 3-row Q12 parameter table at data_020ff820..020ff84f.
 */
#pragma define_section INIT ".init"    \
                            ".init" RX
__declspec(INIT) void __sinit_020e5634(void) {
    data_020ff820[0].f0 = fx32_from_double(0.3);
    data_020ff820[0].f4 = fx32_from_double(0.6);
    data_020ff820[0].f8 = fx32_from_double(0.75);
    data_020ff820[0].fc = fx32_from_double(2.0);

    data_020ff820[1].f0 = fx32_from_double(0.3);
    data_020ff820[1].f4 = fx32_from_double(0.6);
    data_020ff820[1].f8 = fx32_from_double(0.2);
    data_020ff820[1].fc = fx32_from_double(2.0);

    data_020ff820[2].f0 = fx32_from_double(0.3);
    data_020ff820[2].f4 = fx32_from_double(1.0);
    data_020ff820[2].f8 = fx32_from_double(0.0);
    data_020ff820[2].fc = fx32_from_double(2.0);
}
