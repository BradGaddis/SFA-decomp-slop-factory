#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern const f32 lbl_803882D4;
extern const f32 lbl_80388334;

u32 fn_80081A74(u32 arg0) {
    u32 var_r3;

    var_r3 = arg0;
    if (M2C_FIELD(arg0, f32 *, 0x260) <= lbl_803882D4) {
        fn_80078B64();
        var_r3 = (u32) &lbl_802A2B60;
        if ((u8) M2C_FIELD((u32) &lbl_802A2B60, u8 *, 0x13D) == 1) {
            M2C_FIELD(arg0, s8 *, 0x1FE) = 0x17;
            M2C_FIELD(arg0, s8 *, 0x1FF) = var_r3 = 0;
            M2C_FIELD(arg0, s8 *, 0x367) = 1;
        }
    } else {
        if (M2C_FIELD(arg0, f32 *, 0x140) < (M2C_FIELD(arg0, f32 *, 0x184) - lbl_80388334)) {
            M2C_FIELD(arg0, s8 *, 0x1FE) = 0x14;
        }
    }
    return var_r3;
}
