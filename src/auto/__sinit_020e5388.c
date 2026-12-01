#include "m2c.h"

typedef struct {
    s16 a;
    s16 b;
} ShortPair;

typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
} ByteQuad;

/* Layout of the 0x58-byte UI table block starting at data_020ff2c0:
 * - +0x00 elem_pos[5]  (data_020ff2c0): cell (a, b) coords for 5 elem_init calls in func_02080274.
 * - +0x14 page_scale[5] (data_020ff2d4): per-category 20.12 fixed-point scales in func_02081eac.
 * - +0x28 slot_pos[6]  (data_020ff2e8): 6 (x, y) pairs passed to func_02054c80 in func_02081de4.
 * - +0x40 slot_rect[6] (data_020ff300): 6 4-byte entries read in func_02081de4 (base a + flag*c, b, c, d).
 */
typedef struct {
    ShortPair elem_pos[5];
    s32 page_scale[5];
    ShortPair slot_pos[6];
    ByteQuad slot_rect[6];
} Data020ff2c0;

extern Data020ff2c0 data_020ff2c0;

/* Static initializer registered in the .ctor table (data_020fcc04).
 * Populates the four lookup tables in data_020ff2c0..data_020ff317.
 * Elements [1..N] of the ShortPair/ByteQuad arrays use local pointers so mwcc
 * loads each element address from the literal pool while sharing data_020ff2c0
 * in r3 for page_scale[0..4] and element [0] of each array.
 */
#pragma define_section INIT ".init"    \
                            ".init" RX
__declspec(INIT) void __sinit_020e5388(void) {
    ShortPair *ep1, *ep2, *ep3, *ep4;
    ShortPair *sp1, *sp2, *sp3, *sp4, *sp5;
    ByteQuad *sr1, *sr2, *sr3, *sr4, *sr5;

    data_020ff2c0.page_scale[0] = 0xb000;
    data_020ff2c0.page_scale[1] = 0x6000;
    data_020ff2c0.page_scale[2] = 0x7000;
    data_020ff2c0.page_scale[3] = 0x8000;
    data_020ff2c0.page_scale[4] = 0x6000;

    data_020ff2c0.elem_pos[0].a = 8;
    data_020ff2c0.elem_pos[0].b = 5;
    ep1                         = &data_020ff2c0.elem_pos[1];
    ep1->a                      = 8;
    ep1->b                      = 0x15;
    ep2                         = &data_020ff2c0.elem_pos[2];
    ep2->a                      = 0x11;
    ep2->b                      = 0x13;
    ep3                         = &data_020ff2c0.elem_pos[3];
    ep3->a                      = 0x16;
    ep3->b                      = 0x13;
    ep4                         = &data_020ff2c0.elem_pos[4];
    ep4->a                      = 0x1b;
    ep4->b                      = 0x13;

    data_020ff2c0.slot_pos[0].a = 1;
    data_020ff2c0.slot_pos[0].b = 5;
    sp1                         = &data_020ff2c0.slot_pos[1];
    sp1->a                      = 1;
    sp1->b                      = 8;
    sp2                         = &data_020ff2c0.slot_pos[2];
    sp2->a                      = 1;
    sp2->b                      = 0xb;
    sp3                         = &data_020ff2c0.slot_pos[3];
    sp3->a                      = 1;
    sp3->b                      = 0xe;
    sp4                         = &data_020ff2c0.slot_pos[4];
    sp4->a                      = 1;
    sp4->b                      = 0x11;
    sp5                         = &data_020ff2c0.slot_pos[5];
    sp5->a                      = 1;
    sp5->b                      = 0x14;

    data_020ff2c0.slot_rect[0].a = 0;
    data_020ff2c0.slot_rect[0].b = 0x18;
    data_020ff2c0.slot_rect[0].c = 3;
    data_020ff2c0.slot_rect[0].d = 3;
    sr1                          = &data_020ff2c0.slot_rect[1];
    sr1->a                       = 6;
    sr1->b                       = 0x18;
    sr1->c                       = 3;
    sr1->d                       = 3;
    sr2                          = &data_020ff2c0.slot_rect[2];
    sr2->a                       = 0xc;
    sr2->b                       = 0x18;
    sr2->c                       = 3;
    sr2->d                       = 3;
    sr3                          = &data_020ff2c0.slot_rect[3];
    sr3->a                       = 0x12;
    sr3->b                       = 0x18;
    sr3->c                       = 3;
    sr3->d                       = 3;
    sr4                          = &data_020ff2c0.slot_rect[4];
    sr4->a                       = 0x18;
    sr4->b                       = 0x18;
    sr4->c                       = 3;
    sr4->d                       = 3;
    sr5                          = &data_020ff2c0.slot_rect[5];
    sr5->a                       = 0;
    sr5->b                       = 0x1b;
    sr5->c                       = 3;
    sr5->d                       = 3;
}
