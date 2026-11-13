#include "types.h"

M2C_UNK fn_11_30664(u32);                           /* extern */
M2C_UNK fn_11_34918(M2C_UNK *, s32 *, M2C_UNK *);   /* extern */
M2C_UNK fn_80019C7C();                              /* extern */
M2C_UNK fn_800C29C4();                              /* extern */
extern void fn_11_27C();
extern void fn_11_334();
extern void fn_11_348();
extern void fn_11_35C();
extern M2C_UNK lbl_80223560;
extern M2C_UNK lbl_802A2B60;
extern u8 lbl_802A2D20;
extern M2C_UNK lbl_802B2900;

void fn_11_D50(void *arg0) {
    s32 sp1C;
    M2C_UNK sp10;
    s16 spC;
    s16 spA;
    s16 sp8;
    s32 var_r26;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_5;
    u32 temp_r3_6;
    u32 var_r29;
    u8 temp_r3_4;

    u32 sp20;
    u32 sp24;
    fn_80019C7C();
    fn_80162610(0);
    temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, 0U, -1U, 0x38U);
    if (temp_r3) {
        M2C_FIELD(arg0, u32 *, 0x40) = temp_r3;
        fn_8003E968((u32) arg0, temp_r3);
        fn_801075BC((s32) arg0);
        fn_800A9984((u32) arg0, temp_r3);
        fn_8008D8A8(temp_r3, (u32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E), M2C_BITWISE(f32, fn_80032DF8((s32) temp_r3)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
        fn_80092358(temp_r3);
        fn_80073084(temp_r3, (u32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E));
        fn_8001F840((s32) temp_r3);
        fn_80057378(M2C_FIELD(&lbl_802A2B60, u32 *, 0x180));
        fn_801272AC(M2C_FIELD(&lbl_802A2B60, u32 *, 0x180));
        fn_11_30664(M2C_FIELD(&lbl_802A2B60, u32 *, 0x180));
        fn_801101BC((s32) temp_r3);
        temp_r3_2 = (unsigned int) ((int *) (fn_8003D1D4((u32) &lbl_802B2900, temp_r3, -1U, 0x38U)));
        if (temp_r3_2 != 0) {
            M2C_FIELD(temp_r3_2, M2C_UNK **, 0x28) = (int *) (&fn_11_35C);
        }
        M2C_FIELD(&lbl_802A2B60, u32 *, 0x188) = temp_r3_2;
        temp_r3_3 = (unsigned int) ((int *) (fn_8003D1D4((u32) &lbl_802B2900, temp_r3, -1U, 0x38U)));
        if (temp_r3_3 != 0) {
            M2C_FIELD(temp_r3_3, M2C_UNK **, 0x28) = (int *) (&fn_11_348);
        }
        M2C_FIELD(&lbl_802A2B60, u32 *, 0x17C) = temp_r3_3;
        var_r29 = 0;
        if ((s8) lbl_802A2D20 >= 0) {
            fn_8001D458(0, (s32) &lbl_802A2D20, (s32) &lbl_802A2B60);
            M2C_FIELD(&lbl_802A2B60, u8 *, 0x15) = (u8) lbl_802A2D20;
            fn_11_34918(&sp10, &sp1C, &lbl_802A2B60);
            temp_r3_4 = M2C_FIELD((&lbl_80223560 + (M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) * 0x14)), u8 *, 6);
            if (temp_r3_4 & 4) {
                var_r26 = 1;
            } else if (temp_r3_4 & 2) {
                var_r26 = 3;
            } else {
                var_r26 = 0;
            }
            if (var_r26 != 0) {
                /* add `extern f32 fn_8003AB80(s32);` at file scope if retail shows a bare `bl` with no conversion */
                var_r29 = fn_8003AB80((s32) &sp10, (s32) &sp1C, var_r26);
                if (!var_r29) {
                    var_r26 = 0;
                }
            }
            sp8 = (s16) sp1C;
            spA = (s16) sp20;
            spC = (s16) sp24;
            temp_r3_5 = fn_800796A4(M2C_FIELD(&lbl_802A2B60, u32 *, 0x17C));
            switch (var_r26) {                      /* irregular */
            case 1:
                fn_80042068(0U, var_r29);
                break;
            case 3:
                fn_80042DE4(0, (void *) var_r29);
                break;
            default:
            case 2:
            case 0:
                fn_80040EFC(0, (s32) temp_r3_5);
                break;
            }
        }
        fn_80029108((s32) temp_r3);
        fn_80028FCC((s32) temp_r3);
        temp_r3_6 = (unsigned int) ((int *) (fn_8003D1D4((u32) &lbl_802B2900, temp_r3, -1U, 0x400U)));
        if (temp_r3_6 != 0) {
            M2C_FIELD(temp_r3_6, M2C_UNK **, 0x20) = (int *) (&fn_11_27C);
            M2C_FIELD(temp_r3_6, M2C_UNK **, 0x28) = (int *) (&fn_11_334);
        }
        M2C_FIELD(&lbl_802A2B60, u32 *, 0x184) = temp_r3_6;
        fn_80096CD4(temp_r3);
        fn_800A2164(0xA0, 0xA0);
        fn_800A1878((s32) arg0);
        fn_800A9904((s32) temp_r3, 0);
        fn_80072F98(temp_r3, (u32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E));
        fn_800F4F34(M2C_BITWISE(f32, fn_800A16BC(temp_r3)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
        fn_800D35D0(temp_r3, 0x2EEU, 1U);
        fn_800D134C(fn_800D35B8(), (s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E));
        fn_800EB2E4(temp_r3);
        fn_800A9904((s32) temp_r3, 1);
        fn_80101D0C((s32) temp_r3);
        fn_800369CC(temp_r3);
        fn_800B16D4(temp_r3, M2C_BITWISE(f32, fn_80115BB8((s32) temp_r3)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
        fn_800C29C4();
        fn_8008FEF8(temp_r3, (u32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E));
    }
}
