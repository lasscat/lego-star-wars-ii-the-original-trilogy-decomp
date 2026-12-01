#include "m2c.h"

enum {
    INIT_PARAM_A = 0xA, /* stored at +0x21 of the +0x14 subobject (role unknown) */
    ARRAY_COUNT  = 2,   /* two-slot global arrays (data_021019f4, data_02101a64) */
    OBJECT_SIZE  = 0x38 /* byte size of each Entity5D72c instance */
};

extern M2C_UNK **func_0205d6f8(M2C_UNK **obj, M2C_UNK init_param);
extern M2C_UNK func_020e46bc(void *array, M2C_UNK count, M2C_UNK elem_size, M2C_UNK *ctor, M2C_UNK *dtor);
extern void __register_global_object(s32 obj, s32 dtor, void *node);

extern M2C_UNK func_0200fe3c; /* element ctor wrapper: func_0205d6f8(elem, 0xA) */
extern M2C_UNK func_0200fe4c; /* array dtor for data_021019f4 */
extern M2C_UNK func_0200fe70; /* array dtor for data_02101a64 */
extern M2C_UNK func_0205d72c; /* object dtor (vtable data_020fe5dc slot 0x00) */

extern M2C_UNK data_021019dc; /* destructor-chain node for data_02101a64 */
extern M2C_UNK data_021019e8; /* destructor-chain node for data_021019f4 */
extern M2C_UNK data_021019f4; /* 2 x 0x38-byte object array */
extern M2C_UNK data_02101a64; /* 2 x 0x38-byte object array */
extern M2C_UNK data_027e02fc; /* destructor-chain node for data_027e0308 */
extern M2C_UNK *data_027e0308; /* single 0x38-byte object in DTCM */

/*
 * Static initializer referenced from ARM9_CTOR_START (src/data/main_ctor_020fcba0.c).
 * Constructs one standalone 0x38-byte object (data_027e0308) and two 2-element
 * arrays of the same type (data_021019f4 and data_02101a64), registering each
 * with __register_global_object for teardown via func_0205d72c / array dtor wrappers.
 *
 * Integration note: place in the .init section via #pragma define_section INIT
 * and __declspec(INIT) when integrating into lsw2-cpp.
 */
#pragma define_section INIT ".init"    \
                            ".init" RX
__declspec(INIT) void __sinit_020e4c60(void) {
    func_0205d6f8(&data_027e0308, INIT_PARAM_A);
    __register_global_object((s32) &data_027e0308, (s32) &func_0205d72c, &data_027e02fc);

    func_020e46bc(&data_021019f4, ARRAY_COUNT, OBJECT_SIZE, &func_0200fe3c, &func_0205d72c);
    __register_global_object(0, (s32) &func_0200fe4c, &data_021019e8);

    func_020e46bc(&data_02101a64, ARRAY_COUNT, OBJECT_SIZE, &func_0200fe3c, &func_0205d72c);
    __register_global_object(0, (s32) &func_0200fe70, &data_021019dc);
}
