#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8021BD54;

u32 fn_801E0538(u32 arg0, ...);

u32 fn_801E4FE0(u32 arg0) {
    s32 temp_r0;
    u32 var_r3;

    if (arg0 == 0) {
        temp_r0 = 0;
    } else {
        temp_r0 = M2C_FIELD(arg0, s32 *, 4);
    }
    if (temp_r0 == 0) {
        fn_801E0538((u32) &lbl_8021BD54);
        return 0U;
    }
    temp_r0 = (s32) fn_801E03C4((void *) arg0);
    var_r3 = (u32) fn_801E5EC0(arg0 + 0x294);
    if (temp_r0 == (s32) var_r3) {
        return (u32) temp_r0;
    }
    if (temp_r0 != 0) {
        return (u32) temp_r0;
    }
    return var_r3;
}
