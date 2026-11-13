#include "types.h"

extern M2C_UNK fn_801AB594();                       /* extern */
extern M2C_UNK fn_801AB624();                              /* extern */
__declspec(section ".data") extern s32 lbl_8034FC10;
__declspec(section ".data") extern s32 lbl_8034FC14;

void fn_801A1274(u32 arg0) {
    M2C_UNK sp18;
    M2C_UNK sp10;
    s32 sp8;
    u8 *spC;
    M2C_UNK (*temp_r12)(s32);
    s32 temp_r29_2;
    s32 temp_r29_3;
    s32 temp_r4_2;
    s32 temp_r5;
    s32 var_r0;
    s32 var_r29;
    s32 var_r3;
    u32 temp_r29;
    u32 temp_r4;
    u8 temp_r3;
    u8 temp_r3_3;
    void **temp_r31;
    void *temp_r3_2;
    void *temp_r6;
    void *temp_r6_2;
    void *temp_r6_3;
    void *temp_r6_4;

    temp_r31 = M2C_FIELD(arg0, void ***, 4);
    temp_r29 = fn_801A7298(M2C_FIELD(arg0, s32 *, 8));
    fn_801AB624();
    if ((s32) M2C_FIELD(arg0, u8 *, 2) == 1) {
        if ((s32) temp_r29 == 1) {
            M2C_FIELD(arg0, u8 *, 2) = 0U;
            fn_801AB594();
            temp_r29_2 = M2C_FIELD(arg0, u32 *, 0x20) << 0xB;
            fn_801AA83C(arg0 + 0x24, temp_r29_2, &sp18, &sp10);
            temp_r6 = *temp_r31;
            M2C_FIELD(temp_r6, M2C_UNK (**)(void **, M2C_UNK, M2C_UNK *, void *), 0x20)(temp_r31, 1, &sp18, temp_r6);
            temp_r6_2 = *temp_r31;
            M2C_FIELD(temp_r6_2, M2C_UNK (**)(void **, M2C_UNK, M2C_UNK *, void *), 0x1C)(temp_r31, 0, &sp10, temp_r6_2);
            M2C_FIELD(arg0, s32 *, 0x58) = (s32) (M2C_FIELD(arg0, s32 *, 0x58) + M2C_FIELD(arg0, u32 *, 0x20));
            M2C_FIELD(arg0, u32 *, 0x34) = (u32) (M2C_FIELD(arg0, u32 *, 0x34) + temp_r29_2);
            M2C_FIELD(arg0, s32 *, 0x24) = 0;
            M2C_FIELD(arg0, s32 *, 0x28) = 0;
            temp_r29_3 = M2C_FIELD(arg0, s32 *, 0x14);
            if ((s32) M2C_FIELD(arg0, s32 *, 0x58) == (s32) M2C_FIELD(arg0, s32 *, 0x30)) {
                temp_r12 = M2C_FIELD(arg0, M2C_UNK (**)(s32), 0x38);
                if (temp_r12 != NULL) {
                    temp_r12(M2C_FIELD(arg0, s32 *, 0x3C));
                }
            }
            if ((s32) M2C_FIELD(arg0, s32 *, 0x58) >= temp_r29_3) {
                M2C_FIELD(arg0, s8 *, 1) = 3;
            } else {
                temp_r4 = M2C_FIELD(arg0, u32 *, 0x5C);
                if (((u32) ((u32) M2C_FIELD(arg0, u32 *, 0x34) >> 0xBU) >= temp_r4) && (temp_r4 < 0xFFFFFU)) {
                    M2C_FIELD(arg0, s8 *, 1) = 3;
                }
            }
            M2C_FIELD(arg0, u8 *, 3) = 0U;
            return;
        }
        if ((s32) temp_r29 == 3) {
            M2C_FIELD(arg0, u8 *, 2) = 0U;
            fn_801AB594();
            temp_r6_3 = *temp_r31;
            M2C_FIELD(temp_r6_3, M2C_UNK (**)(void **, M2C_UNK, M2C_UNK *, void *), 0x1C)(temp_r31, 0, (int *) arg0 + 0x24, temp_r6_3);
            M2C_FIELD(arg0, s32 *, 0x24) = 0;
            M2C_FIELD(arg0, s32 *, 0x28) = 0;
            if ((s32) lbl_8034FC10 >= 0) {
                temp_r3 = M2C_FIELD(arg0, u8 *, 3);
                if ((s8) temp_r3 >= (s32) lbl_8034FC10) {
                    M2C_FIELD(arg0, s8 *, 1) = 4;
                    return;
                }
                M2C_FIELD(arg0, u8 *, 3) = (u8) (temp_r3 + 1);
            }
        } else {
            fn_801AB594();
        }
    } else {
        M2C_FIELD(arg0, u8 *, 2) = 1U;
        M2C_FIELD(arg0, s32 *, 0x24) = 0;
        M2C_FIELD(arg0, s32 *, 0x28) = 0;
        fn_801AB594(1);
        if (((s32) M2C_FIELD(arg0, u8 *, 0x44) == 1) || ((s32) M2C_FIELD(arg0, u8 *, 0x48) == 1)) {
            M2C_FIELD(arg0, u8 *, 2) = 0U;
            return;
        }
        if ((s32) M2C_FIELD(arg0, s32 *, 0x14) == 0) {
            M2C_FIELD(arg0, u8 *, 2) = 0U;
            M2C_FIELD(arg0, u32 *, 0x20) = 0U;
            M2C_FIELD(arg0, s8 *, 1) = 3;
            return;
        }
        if ((temp_r31 == NULL) || (temp_r3_2 = *temp_r31, ((temp_r3_2 == NULL) != 0))) {
            M2C_FIELD(arg0, u8 *, 2) = 0U;
            lbl_8034FC14 += 1;
            return;
        }
        if ((s32) (M2C_FIELD(arg0, s32 *, 0x40) - M2C_FIELD(temp_r3_2, s32 (**)(void **, M2C_UNK), 0x24)(temp_r31, 0)) >= (s32) M2C_FIELD(arg0, s32 *, 0x1C)) {
            M2C_FIELD(arg0, u8 *, 2) = 0U;
            return;
        }
        M2C_FIELD(temp_r31[0], M2C_UNK (**)(void **, M2C_UNK, s32, s32 *), 0x18)(temp_r31, 0, M2C_FIELD(arg0, s32 *, 0x18), &sp8);
        temp_r4_2 = M2C_FIELD(arg0, s32 *, 0x58);
        temp_r5 = (u32) spC / 2048;
        var_r3 = M2C_FIELD(arg0, s32 *, 0x30) - temp_r4_2;
        if (var_r3 > temp_r5) {
            var_r3 = temp_r5;
        }
        var_r0 = M2C_FIELD(arg0, s32 *, 0x14) - temp_r4_2;
        if (var_r3 < var_r0) {
            *((s32 *) &var_r0) = var_r3;
        }
        var_r29 = M2C_FIELD(arg0, s32 *, 0x2C);
        if (var_r0 < var_r29) {
            var_r29 = var_r0;
        }
        fn_801A7528(M2C_FIELD(arg0, s32 *, 8));
        if (var_r29 < (s32) (M2C_FIELD(arg0, u32 *, 0x5C) - ((s32) M2C_FIELD(arg0, u32 *, 0x34) / 2048))) {

        }
        M2C_FIELD(arg0, u32 *, 0x20) = fn_801A7468((void *) M2C_FIELD(arg0, s32 *, 8));
        M2C_FIELD(arg0, s32 *, 0x24) = sp8;
        M2C_FIELD(arg0, s32 *, 0x28) = (int) (spC);
        if (((s32) M2C_FIELD(arg0, u32 *, 0x20) <= 0) && (temp_r6_4 = (int *) temp_r31[0], M2C_FIELD(temp_r6_4, M2C_UNK (**)(void **, M2C_UNK, M2C_UNK *, void *), 0x1C)(temp_r31, 0, (int *) arg0 + 0x24, temp_r6_4), M2C_FIELD(arg0, s32 *, 0x24) = 0, M2C_FIELD(arg0, s32 *, 0x28) = 0, M2C_FIELD(arg0, u8 *, 2) = 0U, ((fn_801A7298(M2C_FIELD(arg0, s32 *, 8)) == 3) != 0)) && ((s32) lbl_8034FC10 >= 0)) {
            temp_r3_3 = M2C_FIELD(arg0, u8 *, 3);
            if ((s8) temp_r3_3 >= (s32) lbl_8034FC10) {
                M2C_FIELD(arg0, s8 *, 1) = 4;
                return;
            }
            M2C_FIELD(arg0, u8 *, 3) = (u8) (temp_r3_3 + 1);
        }
    }
}
