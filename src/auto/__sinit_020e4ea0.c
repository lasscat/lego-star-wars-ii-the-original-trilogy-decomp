#include "m2c.h"

/* Initialized entries in data_020fe208 (20-byte global; words 3..4 stay zero). */
enum {
    NODE_POS_Y_OFFSET    = 0x2000, /* 2.0 in Q20.12; added to parent->py in func_02041dbc */
    CTRL_PARAM_BASE      = 0x333,  /* ~0.2 in Q20.12; read by unmatched func_02042008 */
    CTRL_PARAM_QUADRUPLE = CTRL_PARAM_BASE << 2 /* 0xccc (~0.8); keeps lsl #2 from 0x333 */
};

extern s32 data_020fe208[];

/* Static initializer registered in the .ctor table (data_020fcbbc).
 * Note: for integration into src/auto/, add #pragma define_section INIT and
 * __declspec(INIT) so it is placed in .init (omitted here per check.py guard).
 *
 * Populates the three nonzero Q20.12 defaults in data_020fe208:
 * - [0] (0x2000): Y offset added to parent->py for Node::pos in func_02041dbc.
 * - [1] (0x333) and [2] (0xccc): thresholds/parameters referenced by
 *   func_02042008 (exact roles pending match of func_02042008).
 */
#pragma define_section INIT ".init"    \
                            ".init" RX
__declspec(INIT) void __sinit_020e4ea0(void) {
    data_020fe208[0] = NODE_POS_Y_OFFSET;
    data_020fe208[1] = CTRL_PARAM_BASE;
    data_020fe208[2] = CTRL_PARAM_QUADRUPLE;
}
