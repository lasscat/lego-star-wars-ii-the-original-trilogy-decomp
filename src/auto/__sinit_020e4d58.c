#include "m2c.h"

void *func_0205e1a0(void *arg0, s8 arg1);
void __register_global_object(s32 arg0, s32 arg1, void *arg2);

extern M2C_UNK data_02101b38;
extern u8 func_0205e1dc[];
extern u32 data_02101b2c[3];

/*
 * Static initializer referenced from constructor table data_020fcbac
 * (placed in the .init section in the integrated source).
 * Constructs global object data_02101b38 (56 bytes in BSS; installs vtable
 * data_020fe6c0, sets byte +0x20 to 2 and byte +0x21 to 0xA, and zeroes
 * header fields +0x04..+0x22 via func_0205e1a0), then registers destructor
 * func_0205e1dc on __global_destructor_chain using node data_02101b2c.
 */
#pragma define_section INIT ".init"    \
                            ".init" RX
__declspec(INIT) void __sinit_020e4d58(void) {
    func_0205e1a0(&data_02101b38, 0xA);
    __register_global_object((s32) &data_02101b38, (s32) &func_0205e1dc, &data_02101b2c);
}
