#include "m2c.h"

extern void *func_0205ebe8(void *obj);
extern void *func_0206b74c(void *obj);
extern void __register_global_object(s32 obj, s32 dtor, void *node);

extern M2C_UNK data_02102900;
extern M2C_UNK data_021029e0;
extern u8 func_0205ec48[];
extern u8 func_0206b810[];
extern u32 data_021028e8[3];
extern u32 data_021028f4[3];

/*
 * Static initializer referenced from constructor table data_020fcbdc
 * (belongs in .init via #pragma define_section INIT / __declspec(INIT) when
 * integrated).
 * Constructs global object data_02102900 via func_0205ebe8 and registers
 * teardown callback func_0205ec48 with node data_021028e8, then constructs
 * global object data_021029e0 via func_0206b74c (used by func_020601ac,
 * func_020601d8, and func_0205d1a0) and registers teardown callback
 * func_0206b810 with node data_021028f4.
 */
#pragma define_section INIT ".init"    \
                            ".init" RX
__declspec(INIT) void __sinit_020e4fc4(void) {
    func_0205ebe8(&data_02102900);
    __register_global_object((s32) &data_02102900, (s32) &func_0205ec48, &data_021028e8);
    func_0206b74c(&data_021029e0);
    __register_global_object((s32) &data_021029e0, (s32) &func_0206b810, &data_021028f4);
}
