#include "m2c.h"

/* 12-byte record in data_020ff05c (16 entries for entity byte +0x6bb in 0x54..0x63).
 * +0x0 holds the 20.12 fixed-point value populated here (read in func_02004b88);
 * +0x4..+0xb hold static fields in .data (including the +0x8 flag checked in func_02091b88).
 */
typedef struct {
    s32 value;
    u8 pad[8];
} Entry;

/* Wrapping the 16-entry array in a struct preserves mwcc's exact register choices
 * and store scheduling for entries 11..14.
 */
typedef struct {
    Entry entries[16];
} EntryTable;

extern EntryTable data_020ff05c;
extern void func_02007f24(s32 *out, f64 d); /* *out = (s32)(d * 4096.0): f64 to Q20.12 */

/* Convert an f64 constant to Q20.12 fixed point via a per-call stack temporary. */
static inline s32 fx_from_double(f64 d) {
    s32 tmp;
    func_02007f24(&tmp, d);
    return tmp;
}

/* Static initializer registered in .ctor table data_020fcbfc.
 * Populates the Q20.12 fixed-point value field (+0x0) of each entry in data_020ff05c.
 * Note: requires .init placement (#pragma define_section INIT / __declspec(INIT)) when integrated.
 */
#pragma define_section INIT ".init"    \
                            ".init" RX
__declspec(INIT) void __sinit_020e5168(void) {
    data_020ff05c.entries[0].value  = fx_from_double(0.05);
    data_020ff05c.entries[1].value  = fx_from_double(0.2);
    data_020ff05c.entries[2].value  = fx_from_double(1.0);
    data_020ff05c.entries[3].value  = fx_from_double(2.0);
    data_020ff05c.entries[4].value  = fx_from_double(2.0);
    data_020ff05c.entries[5].value  = fx_from_double(1.1);
    data_020ff05c.entries[6].value  = fx_from_double(2.0);
    data_020ff05c.entries[7].value  = fx_from_double(2.0);
    data_020ff05c.entries[8].value  = fx_from_double(2.0);
    data_020ff05c.entries[9].value  = fx_from_double(2.0);
    data_020ff05c.entries[10].value = fx_from_double(2.5);
    data_020ff05c.entries[11].value = fx_from_double(2.0);
    data_020ff05c.entries[12].value = fx_from_double(3.0);
    data_020ff05c.entries[13].value = fx_from_double(1.5);
    data_020ff05c.entries[14].value = fx_from_double(2.0);
    data_020ff05c.entries[15].value = fx_from_double(2.0);
}
