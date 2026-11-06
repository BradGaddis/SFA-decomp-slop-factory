#include "types.h"

s32 fn_801D86C0();                                  /* extern */
s32 fn_801E05F4(void *);                            /* extern */
void *fn_801E420C();                                /* extern */
__declspec(section ".data") extern s32 lbl_8037F0B4;

u32 fn_801E557C(u32 arg0, u32 arg1) {
    u8 *var_r31;
    M2C_UNK (*temp_r12)(s32);
    M2C_UNK (*temp_r12_2)();
    M2C_UNK (*temp_r12_3)(s32);
    s32 var_r30;
    s32 temp_r3_3;
    s32 temp_r4;
    u32 temp_r30;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_4;

    if ((s32) lbl_8037F0B4 != 1) {
        return 0U;
    }
    var_r31 = fn_801E420C();
    if (fn_801E05F4(var_r31 + 0x58) == 0) {
        return 0U;
    }
    temp_r3 = fn_801E420C();
    temp_r12 = M2C_FIELD(temp_r3, M2C_UNK (**)(s32), 0x40);
    temp_r4 = M2C_FIELD(temp_r3, s32 *, 0x44);
    if (temp_r12 != NULL) {
        temp_r12(temp_r4);
    }
    var_r30 = 0;
    do {
        temp_r3_2 = var_r31 + 0x6C;
        if (temp_r3_2 != NULL) {
            fn_801E54D4((u32) temp_r3_2);
        }
        var_r30 += 1;
        var_r31 += 0x2B8;
    } while (var_r30 < 8);
    temp_r3_4 = fn_801E420C();
    temp_r4 = 0;
    M2C_FIELD(temp_r3_4, s32 *, 0x58) = temp_r4;
    temp_r3_3 = fn_801D86C0();
    temp_r4 = 1 - temp_r3_3;
    temp_r30 = (u32) (temp_r4 | (temp_r3_3 - 1)) >> 0x1FU;
    temp_r3_4 = fn_801E420C();
    temp_r12_2 = M2C_FIELD(temp_r3_4, M2C_UNK (**)(s32), 0x48);
    temp_r4 = M2C_FIELD(temp_r3_4, s32 *, 0x4C);
    if (temp_r12_2 != NULL) {
        temp_r12_2(temp_r4);
    }
    if (((s32) temp_r30 == 0) && ((s32) M2C_FIELD(fn_801E420C(), s32 *, 0x24) != 1)) {
        temp_r3_4 = fn_801E420C();
        temp_r12_3 = M2C_FIELD(temp_r3_4, M2C_UNK (**)(s32), 0x50);
        temp_r4 = M2C_FIELD(temp_r3_4, s32 *, 0x54);
        if (temp_r12_3 != NULL) {
            temp_r12_3(temp_r4);
        }
    }
    return temp_r30;
}
