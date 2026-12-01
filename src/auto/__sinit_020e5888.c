#include "m2c.h"

typedef struct {
    u8 pad[0x10];
    s32 vals[5]; /* 0x10..0x20: data_020ffbd4[0..4], indexed in func_020aa91c */
} Data020ffbc4;

extern Data020ffbc4 data_020ffbc4;
extern M2C_UNK data_02109c88;
extern u8 func_020aaee8[];
extern u32 data_02109c7c[3];

void *func_0209fd70(void *arg0);
void __register_global_object(s32 arg0, s32 arg1, void *arg2);

/*
 * Static initializer referenced from constructor table data_020fcc24
 * (placed in the .init section via #pragma define_section INIT and __declspec(INIT)
 * when integrated).
 * Populates the five s32 entries in data_020ffbd4 (+0x10..+0x20 relative to
 * data_020ffbc4, read by func_020aa91c), constructs global object data_02109c88
 * (vtable data_020ffbcc) via func_0209fd70, and registers teardown helper
 * func_020aaee8 on the global destructor chain using node data_02109c7c.
 */
#pragma define_section INIT ".init"    \
                            ".init" RX
__declspec(INIT) void __sinit_020e5888(void) {
    data_020ffbc4.vals[0] = 0x28000;
    data_020ffbc4.vals[1] = 0x50000;
    data_020ffbc4.vals[2] = 0xA0000;
    data_020ffbc4.vals[3] = 0x14000;
    data_020ffbc4.vals[4] = 0xA000;
    func_0209fd70(&data_02109c88);
    __register_global_object((s32) &data_02109c88, (s32) &func_020aaee8, &data_02109c7c);
}
