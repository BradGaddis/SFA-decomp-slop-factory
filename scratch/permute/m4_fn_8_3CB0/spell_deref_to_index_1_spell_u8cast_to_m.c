#include "types.h"

M2C_UNK fn_8_26A4(M2C_UNK);                         /* extern */
extern M2C_UNK fn_8_2B18();
__declspec(section ".data") extern M2C_UNK lbl_8_data_A30;

void fn_8_3CB0(void *arg0, void const *arg1) {
    s32 *var_r29;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r30;
    s32 temp_r30_2;
    u8 var_r30;
    void **temp_r3;
    void **temp_r3_5;
    void **temp_r3_8;
    void **temp_r3_9;
    void *temp_r3_2;
    void *temp_r3_3;
    void *temp_r3_4;
    void *temp_r3_7;
    void *temp_r3_6;

    if ((s32) M2C_FIELD(arg0, s32 *, 0x20) == -1) {
        M2C_FIELD(arg0, s32 *, 0x20) = (s32) M2C_FIELD(arg0, s32 *, 0x1C);
    }
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x20);
    var_r30 = 0;
    if (temp_r0 == -1) {
        var_r30 = 1;
    } else {
        temp_r3 = M2C_FIELD(M2C_FIELD(arg0, void **, 0), void ***, 0xD0);
        temp_r3_2 = M2C_FIELD(M2C_FIELD(temp_r3, M2C_UNK *, 0), void *(**)(void **, s32), 0x20)(temp_r3, M2C_FIELD(M2C_FIELD(arg0, s32 *, 0xC) + (temp_r0 * 0x24), M2C_UNK *, 0));
        if ((temp_r3_2 == NULL) || (M2C_FIELD(temp_r3_2, s32 *, 0x1C) & 0xC)) {
            var_r30 = 1;
        }
    }
    if (var_r30 != 0) {
        M2C_FIELD(arg0, s32 *, 0x20) = -1;
        return;
    }
    temp_r0_2 = M2C_FIELD(arg1, s32 *, 4);
    if (temp_r0_2 != 0) {
        temp_r30 = M2C_FIELD(((u8 *)&lbl_8_data_A30 + (temp_r0_2 * 4)), s32 *, -4) * 8;
        var_r29 = (int *) (M2C_FIELD(arg0, s32 *, 0xC) + ((M2C_FIELD(arg0, s32 *, 0x20) * 0x24) + temp_r30 + 4));
        if ((s32) M2C_FIELD(var_r29, s32 *, 4) != -1) {
            temp_r3_3 = M2C_FIELD(arg0, void **, 0);
            fn_8_2B18(temp_r3_3, M2C_FIELD(temp_r3_3, s32 *, 0xE4), 0);
        }
loop_12:
        temp_r0_3 = *var_r29;
        if (temp_r0_3 == -1) {
            temp_r3_4 = M2C_FIELD(arg0, void **, 0);
            fn_8_2B18(temp_r3_4, M2C_FIELD(arg0, s32 *, 0x34), M2C_FIELD(temp_r3_4, s32 *, 0xE4), 0);
            return;
        }
        temp_r3_5 = M2C_FIELD(M2C_FIELD(arg0, void **, 0), void ***, 0xD0);
        temp_r3_6 = M2C_FIELD(M2C_FIELD(temp_r3_5, M2C_UNK *, 0), void *(**)(void **, s32), 0x20)(temp_r3_5, M2C_FIELD(M2C_FIELD(arg0, s32 *, 0xC) + (temp_r0_3 * 0x24), M2C_UNK *, 0));
        if ((temp_r3_6 != NULL) && (temp_r0_4 = M2C_FIELD(temp_r3_6, s32 *, 0x1C), ((temp_r0_4 == 8) == 0))) {
            if (temp_r0_4 == 4) {
                temp_r3_7 = M2C_FIELD(arg0, void **, 0);
                fn_8_2B18(temp_r3_7, M2C_FIELD(arg0, s32 *, 0x30), M2C_FIELD(temp_r3_7, s32 *, 0xE4), 0);
                return;
            }
            temp_r3_8 = M2C_FIELD(M2C_FIELD(arg0, void **, 0), void ***, 0xD0);
            temp_r30_2 = *var_r29;
            if (M2C_FIELD(M2C_FIELD(temp_r3_8, M2C_UNK *, 0), u32 (**)(void **, s32), 0x20)(temp_r3_8, M2C_FIELD(M2C_FIELD(arg0, s32 *, 0xC) + (M2C_FIELD(arg0, s32 *, 0x20) * 0x24), M2C_UNK *, 0)) != 0U) {
                fn_8_26A4(0x800);
            }
            temp_r3_9 = M2C_FIELD(M2C_FIELD(arg0, void **, 0), void ***, 0xD0);
            if (M2C_FIELD(M2C_FIELD(temp_r3_9, M2C_UNK *, 0), u32 (**)(void **, s32), 0x20)(temp_r3_9, M2C_FIELD(M2C_FIELD(arg0, s32 *, 0xC) + (temp_r30_2 * 0x24), M2C_UNK *, 0)) != 0U) {
                fn_8_26A4(0x400);
            }
            M2C_FIELD(arg0, s32 *, 0x20) = temp_r30_2;
            if ((M2C_FIELD & 0xFF)(M2C_FIELD(arg0, void **, 0), u8 *, 0xFC) != 0) {
                M2C_FIELD(arg0, s32 *, 0x1C) = (s32) M2C_FIELD(arg0, s32 *, 0x20);
            }
        } else {
            var_r29 = (int *) (M2C_FIELD(arg0, s32 *, 0xC) + ((var_r29[0] * 0x24) + temp_r30 + 4));
            goto loop_12;
        }
    }
}
