#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8021B150;

    extern M2C_UNK fn_801E3C5C;
void fn_801E26F4(u32 arg0) {
    s32 temp_r30;
    u32 temp_r28;
    u32 temp_r28_2;
    u32 temp_r29;
    u32 temp_ret;
    void *temp_r4;
    u32 b0;

    temp_r28 = M2C_FIELD(arg0, u32 *, 0x40);
    temp_ret = fn_801D7034(temp_r28);
    if (temp_ret != 0) {
        fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x378), (s32) (u32) (u64) temp_ret);
        return;
    }
    if (fn_801CEA70((void *) temp_r28, (s32) fn_801E3C5C, (s32) arg0) != 0) {
        fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x3AC), (s32) (u32) (u64) fn_801E3E14(-0x12F));
        return;
    }
    temp_r4 = M2C_FIELD(arg0, void **, 0x17C);
    if (temp_r4 == NULL) {
        fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x268), (s32) temp_r4);
    } else {
        temp_r30 = M2C_FIELD(arg0, s32 *, 0x1C);
        temp_r29 = M2C_FIELD(temp_r4, u32 *, 8);
        temp_r28_2 = M2C_FIELD(temp_r4, u32 *, 0);
        if ((s32) M2C_FIELD(temp_r4, s32 *, 4) < (s32) ((temp_r30 + 3) * temp_r29)) {
            fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x2A0), (s32) temp_r4);
        } else if (fn_801E3EE8() == 1) {
            fn_801D5984(M2C_FIELD(arg0, u32 *, 0x40), temp_r28_2, temp_r30 + 3, temp_r29);
        }
    }
}
