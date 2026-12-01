#include "m2c.h"

extern M2C_UNK data_02101ae4;
extern M2C_UNK data_02101ad8;
extern s32 func_020199bc(s32);

extern M2C_UNK **func_0205d6f8(M2C_UNK **arg0, M2C_UNK arg1);
extern void __register_global_object(s32 arg0, s32 arg1, void *arg2);

/* Static initializer referenced from constructor table data_020fcba4.
 * Constructs the global 0x38-byte list/manager object data_02101ae4 (vtable
 * data_020fe5dc, embedded sub-object at +0x14 initialized with parameter 10
 * via func_0205d6f8) and registers its teardown wrapper func_020199bc with
 * __register_global_object using the 3-word destructor-chain node data_02101ad8.
 */
#pragma define_section INIT ".init"    \
                            ".init" RX
__declspec(INIT) void __sinit_020e4d04(void) {
    func_0205d6f8((M2C_UNK **) &data_02101ae4, 10);
    __register_global_object((s32) &data_02101ae4, (s32) func_020199bc, &data_02101ad8);
}
