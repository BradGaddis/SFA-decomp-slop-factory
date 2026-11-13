#include "types.h"

void GetR2__Fv_801F02AC[0]();                         /* extern */
extern M2C_UNK _eti_init_info;
extern s32 fragmentID_80385A80;

void __fini_cpp_exceptions(void) {
    if ((s32) fragmentID_80385A80 == -2) {
        goto block_2;
    }
    __unregister_fragment(fragmentID_80385A80);
    fragmentID_80385A80 = -2;
block_2:
    return;
}

u32 __init_cpp_exceptions(u32 arg0) {
    u32 var_r3;

    var_r3 = arg0;
    if ((s32) fragmentID_80385A80 != -2) {
        goto block_2;
    }
    var_r3 = __register_fragment(&_eti_init_info, GetR2__Fv_801F02AC());
    fragmentID_80385A80 = (s32) var_r3;
block_2:
    return var_r3;
}
