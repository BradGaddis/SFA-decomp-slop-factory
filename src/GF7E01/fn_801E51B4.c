#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8021BDFC;
void fn_801E0538(M2C_UNK *, ...);
u32 fn_801E51B4(u32 arg0) {
    s32 v;
    s32 t;

    if (arg0 == 0) {
        v = 0;
    } else {
        v = M2C_FIELD(arg0, s32 *, 4);
    }
    if (v == 0) {
        fn_801E3E14(-0xC);
        fn_801E0538(&lbl_8021BDFC);
        return 0U;
    }
    t = M2C_FIELD(arg0, s32 *, 8);
    if (t == 2) {
        t = fn_801D979C(M2C_FIELD(arg0, s32 *, 0x40));
        if ((t == 4) || (t == 6)) {
            return 2U;
        }
        if (t < 0) {
            return 4U;
        }
        return 1U;
    }
    return (u32) t;
}
