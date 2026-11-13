#include "types.h"

M2C_UNK fn_801818A4();                              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802FA0B0;
__declspec(section ".data") extern M2C_UNK lbl_802FA1F0;
__declspec(section ".data") extern M2C_UNK lbl_802FC900;
extern u32 lbl_80386A6C;
extern s32 lbl_80386AD0;
extern void __restrict[0] lbl_80386AF0;
extern const f32 lbl_8038AE70;
extern const f32 lbl_8038AE74;
extern const f32 lbl_8038AE7C;

u32 fn_8017FE7C(u32 arg0, u32 arg1) {
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    M2C_UNK *sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f5;
    s32 temp_r5_2;
    s8 *temp_r3;
    s8 *temp_r3_2;
    s8 *temp_r3_3;
    s8 *temp_r3_4;
    s8 *temp_r3_5;
    s8 *temp_r3_6;
    s8 *temp_r3_7;
    s8 *temp_r3_8;
    s8 *temp_r3_9;
    s8 temp_r5;
    s8 temp_r6;
    s8 temp_r7;
    s8 var_r8;
    u32 var_ctr;
    u32 var_r31;

    var_r31 = arg0;
    sp1C = fn_8017528C();
    if (M2C_FIELD(&lbl_802FA1F0, f32 *, 0x3C) != lbl_8038AE70) {
        fn_801884DC((u32) &lbl_802FA1F0, 1U);
    } else {
        fn_801884DC((u32) &lbl_802FA1F0, 0U);
    }
    fn_8018898C((u32) &lbl_802FA0B0, 0U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
    if ((u32) lbl_80386A6C != 0U) {
        fn_8018507C(0U, 0U, 0U);
    } else {
        fn_8018507C(1U, 3U, 1U);
    }
    temp_r3 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3 + 1);
    *temp_r3 = 0xB0;
    temp_r3_2 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_2 + 2);
    *temp_r3_2 = (s16) arg1;
    var_ctr = arg1;
    if (arg1 > 0U) {
        do {
            temp_r3_3 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
            sp10 = M2C_FIELD(var_r31, f32 *, 0);
            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_3 + 4);
            *temp_r3_3 = sp10;
            spC = M2C_FIELD(var_r31, f32 *, 4);
            temp_r3_4 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
            sp8 = M2C_FIELD(var_r31, f32 *, 8);
            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_4 + 4);
            *temp_r3_4 = spC;
            temp_r3_5 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_5 + 4);
            *temp_r3_5 = sp8;
            temp_f5 = M2C_FIELD(var_r31, f32 *, 0x1C);
            temp_r5 = (s8) (lbl_8038AE7C * M2C_FIELD(var_r31, f32 *, 0x10));
            temp_r6 = (s8) (lbl_8038AE7C * M2C_FIELD(var_r31, f32 *, 0x14));
            temp_r7 = (s8) (lbl_8038AE7C * M2C_FIELD(var_r31, f32 *, 0x18));
            if (lbl_8038AE74 < temp_f5) {
                var_r8 = -1;
            } else {
                var_r8 = (s8) (lbl_8038AE7C * temp_f5);
            }
            var_r31 += 0x20;
            temp_r3_6 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_6 + 1);
            *temp_r3_6 = temp_r5;
            temp_r3_7 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_7 + 1);
            *temp_r3_7 = temp_r6;
            temp_r3_8 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_8 + 1);
            *temp_r3_8 = temp_r7;
            temp_r3_9 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_9 + 1);
            *temp_r3_9 = var_r8;
            var_ctr -= 1;
        } while (var_ctr != 0);
    }
    fn_801818A4();
    temp_r5_2 = fn_8017528C() - sp1C;
    sp14 = &lbl_802FC900;
    sp20 = temp_r5_2;
    sp18 = lbl_80386AD0;
    fn_80176834((u32) &sp14, 2U, 2U, lbl_8038AE70);
    return 0U;
}
