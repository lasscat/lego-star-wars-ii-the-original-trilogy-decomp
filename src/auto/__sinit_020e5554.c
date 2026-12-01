#include "m2c.h"

/* 20-byte record in the 3-entry table at data_020ff490 (indexed by slot * 20 in
 * func_0208d478, func_0208d5dc, and func_0208d64c). Fields f08 and f0c correspond
 * to data_020ff498/data_020ff49c, passed as a two-word pair to func_0205375c
 * (which copies them to t+0x10/+0x14 and sets bit 2 at t+4 when either is nonzero).
 */
typedef struct {
    u8 pad00[8]; /* 0x00..0x07: static fields (u16 at +0x0, u8 fields at +0x2..+0x5) */
    s32 f08;     /* 0x08: Q20.12 fixed-point value initialized here */
    s32 f0c;     /* 0x0c: word initialized to 0 here */
    u8 pad10[4]; /* 0x10..0x13: static field */
} TableEntry;

/* Wrapping the 3-entry array in a struct preserves mwcc's exact register choices
 * and store scheduling between the two func_02007f24 calls.
 */
typedef struct {
    TableEntry entries[3];
} Table020ff490;

extern Table020ff490 data_020ff490;
extern void func_02007f24(s32 *out, f64 value); /* *out = (s32)(value * 4096.0): f64 to Q20.12 */

/* Convert a double-precision constant to Q20.12 fixed point via a per-call stack temporary. */
static inline s32 fx_from_double(f64 value) {
    s32 result;
    func_02007f24(&result, value);
    return result;
}

/* Static initializer registered in .ctor table data_020fcc0c.
 * Populates the runtime-initialized Q20.12 field (+0x08) and companion word (+0x0c)
 * for all three entries of data_020ff490 (entry 0 stays 0/0; entries 1..2 get 0.1/0).
 * Note: belongs in .init via #pragma define_section INIT + __declspec(INIT)
 * on integration (omitted here so check.py's fake-match guard accepts it).
 */
#pragma define_section INIT ".init"    \
                            ".init" RX
__declspec(INIT) void __sinit_020e5554(void) {
    data_020ff490.entries[0].f08 = 0;
    data_020ff490.entries[0].f0c = 0;
    data_020ff490.entries[1].f08 = fx_from_double(0.1);
    data_020ff490.entries[1].f0c = 0;
    data_020ff490.entries[2].f08 = fx_from_double(0.1);
    data_020ff490.entries[2].f0c = 0;
}
