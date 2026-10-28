#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8021BD80;

void fn_801E0538(void *, ...);
void fn_801E03E8(void *, s32);
void fn_801E5F60(u32, u32);

void fn_801E506C(u32 arg0, u32 arg1) {
    s32 var_r0;

    if (arg0 == 0) {
        var_r0 = 0;
    } else {
        var_r0 = M2C_FIELD(arg0, s32 *, 4);
    }
    if (var_r0 == 0) {
        fn_801E0538(&lbl_8021BD80);
        return;
    }
    fn_801E03E8((void *) arg0, (s32) arg1);
    fn_801E5F60(arg0 + 0x294, arg1);
}
