#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"

u32 fn_80047C18(u32, M2C_UNK);                      /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80227990;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_803851F8;
extern f32 lbl_80385B08;
extern const f32 lbl_803877F8;
extern const u32 lbl_803877FC;
extern const s32 lbl_80387800;
extern u16 lbl_80387804;
extern f32 lbl_80387808;
extern const f32 lbl_8038780C;
extern const f32 lbl_80387810;
extern const f32 lbl_80387814;
extern const f32 lbl_80387828;
extern f32 lbl_80387830;
extern f32 lbl_80387834;
extern f32 lbl_80387854;
extern s32 lbl_8038B690;
extern u16 lbl_8038B694;

u32 fn_8004BA4C(u32 arg0) {
    M2C_UNK spAC;
    f32 spA8;
    f32 spA4;
    f32 spA0;
    f32 sp9C;
    f32 sp98;
    f32 *var_r30;
    f32 sp90;
    s32 sp48;
    f32 sp88;
    f32 sp84;
    f32 sp80;
    f32 sp7C;
    f32 sp78;
    f32 sp74;
    f32 sp70;
    u32 sp6C;
    f32 sp68;
    u16 sp64;
    s32 sp60;
    s32 sp5C;
    s32 sp58;
    u16 sp54;
    s32 sp50;
    s32 sp4C;
    f32 sp8C;
    s16 sp44;
    s16 sp42;
    s16 sp40;
    M2C_UNK sp38;
    s32 sp34;
    s32 sp30;
    M2C_UNK sp28;
    M2C_UNK sp20;
    s32 sp1C;
    s32 sp18;
    M2C_UNK sp10;
    M2C_UNK sp8;
    f32 sp94;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f2;
    f32 temp_f4;
    f32 temp_f5;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f3;
    f32 var_f4;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r29;
    s32 temp_r3;
    s32 var_r28;
    u32 temp_r26;
    u32 var_r3;
    u8 *temp_r27;
    void *__restrict temp_r28;
    u8 *temp_r4;
    void *__restrict temp_r4_2;
    void *__restrict temp_r5;
    u8 *temp_r6;

    *((s32 *) &var_r3) = arg0;
    temp_r26 = var_r3;
    temp_r0 = M2C_FIELD(var_r3, s32 *, 0x2AC);
    temp_r27 = M2C_FIELD(var_r3, void **, 0x2C0);
    switch (temp_r0) {                              /* irregular */
    case 0:
        M2C_FIELD(temp_r26, s8 *, 0x260) = 1;
        M2C_FIELD(temp_r27, f32 *, 0xA8) = (f32) M2C_FIELD(temp_r26, f32 *, 0x80);
        M2C_FIELD(temp_r27, f32 *, 0xAC) = (f32) M2C_FIELD(temp_r26, f32 *, 0x84);
        M2C_FIELD(temp_r27, f32 *, 0xB0) = (f32) M2C_FIELD(temp_r26, f32 *, 0x88);
        M2C_FIELD(temp_r27, s32 *, 0xC0) = (s32) M2C_FIELD(temp_r26, s32 *, 0x90);
        M2C_FIELD(temp_r27, s32 *, 0xC4) = (s32) M2C_FIELD(temp_r26, s32 *, 0x94);
        M2C_FIELD(temp_r27, s32 *, 0xC8) = (s32) M2C_FIELD(temp_r26, s32 *, 0x98);
        M2C_FIELD(temp_r27, f32 *, 0xCC) = (f32) lbl_8038780C;
        M2C_FIELD(temp_r27, s8 *, 0xA5) = 0;
        M2C_FIELD(temp_r27, s8 *, 0xA6) = 0;
        M2C_FIELD(temp_r26, s32 *, 0x2AC) = (s32) (M2C_FIELD(temp_r26, s32 *, 0x2AC) + 1);
        /* fallthrough */
    case 1:
        var_f3 = lbl_80387808;
        M2C_FIELD(temp_r27, f32 *, 0xCC) = (f32) ((lbl_80385B08 * lbl_80387830) + M2C_FIELD(temp_r27, f32 *, 0xCC));
        temp_f0 = M2C_FIELD(temp_r27, f32 *, 0xCC);
        if (var_f3 < temp_f0) {

        } else {
            var_f3 = temp_f0;
        }
        M2C_FIELD(temp_r27, f32 *, 0xCC) = var_f3;
        fn_8003B898(temp_r26 + 0x80, (u32) (temp_r27 + 0xA8), (u32) ((u8 *)&lbl_80227990 + 0x9C + (M2C_FIELD(temp_r27, u8 *, 0xA4) * 0xC)), 0U, M2C_FIELD(temp_r27, f32 *, 0xCC));
        temp_f0_2 = lbl_80387814 * M2C_FIELD(temp_r27, f32 *, 0xCC);
        var_f1 = lbl_80387808;
        if (var_f1 < temp_f0_2) {

        } else {
            var_f1 = temp_f0_2;
        }
        var_r3 = fn_8003B5A8(temp_r26 + 0x90, (u32) (temp_r27 + 0xC0), (u32) ((u8 *)&lbl_80227990 + 0xD0 + (M2C_FIELD(temp_r27, u8 *, 0xA4) * 0xC)), 0U, var_f1);
        var_r28 = 0;
        var_r30 = &sp68;
        do {
            temp_r29 = var_r28 + 0xA5;
            if ((u8) *(temp_r27 + temp_r29) == 0) {
                var_r3 = lbl_803877FC;
                sp68 = lbl_803877F8;
                sp6C = var_r3;
                if ((u8) M2C_FIELD(temp_r27, u8 *, 0xA4) == 0) {
                    if (M2C_FIELD(temp_r26, f32 *, 0x88) < (lbl_80387828 + *var_r30)) {
                        sp60 = lbl_8038B690;
                        sp64 = lbl_8038B694;
                        sp58 = 0;
                        sp5C = -1;
                        fn_800D335C((u32) &sp38, (u32) &sp58, temp_r26, 0x155U, 0U, 0U, 0U, 1U, lbl_80387808);
                        sp30 = sp58;
                        sp34 = sp5C;
                        fn_800D2EF8(&sp30, temp_r26 + 0x40);
                        spA0 = M2C_FIELD(temp_r26, f32 *, 0x80);
                        spA4 = M2C_FIELD(temp_r26, f32 *, 0x84);
                        spA8 = *var_r30;
                        /* add `extern f32 fn_800D335C(s32);` at file scope if retail shows a bare `bl` with no conversion */
                        var_r3 = fn_800D335C((u32) &sp28, 0U, 0U, 0x154U, (u32) &spA0, (u32) &sp60, 4U, 1U, lbl_80387808);
                        *(temp_r27 + temp_r29) = 1;
                    }
                } else if (M2C_FIELD(temp_r26, f32 *, 0x88) > -(lbl_80387828 + *var_r30)) {
                    sp50 = lbl_80387800;
                    sp54 = lbl_80387804;
                    sp48 = 0;
                    sp4C = -1;
                    fn_800D335C((u32) &sp20, (u32) &sp48, temp_r26, 0x155U, 0U, 0U, 0U, 1U, lbl_80387808);
                    sp18 = sp48;
                    sp1C = sp4C;
                    fn_800D2EF8(&sp18, temp_r26 + 0x40);
                    sp94 = M2C_FIELD(temp_r26, f32 *, 0x80);
                    sp98 = M2C_FIELD(temp_r26, f32 *, 0x84);
                    sp9C = -*var_r30;
                    var_r3 = fn_800D335C((u32) &sp10, 0U, 0U, 0x154U, (u32) &sp94, (u32) &sp50, 4U, 1U, lbl_80387808);
                    *(temp_r27 + temp_r29) = 1;
                }
            }
            var_r28 += 1;
            var_r30 += 4;
        } while (var_r28 < 2);
        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
        if (M2C_FIELD(temp_r27, f32 *, 0xCC) == lbl_80387808) {
            M2C_FIELD(temp_r27, f32 *, 0xA8) = (f32) M2C_FIELD(temp_r26, f32 *, 0x80);
            M2C_FIELD(temp_r27, f32 *, 0xAC) = (f32) M2C_FIELD(temp_r26, f32 *, 0x84);
            M2C_FIELD(temp_r27, f32 *, 0xB0) = (f32) M2C_FIELD(temp_r26, f32 *, 0x88);
            M2C_FIELD(temp_r27, s32 *, 0xC0) = (s32) M2C_FIELD(temp_r26, s32 *, 0x90);
            M2C_FIELD(temp_r27, s32 *, 0xC4) = (s32) M2C_FIELD(temp_r26, s32 *, 0x94);
            M2C_FIELD(temp_r27, s32 *, 0xC8) = (s32) M2C_FIELD(temp_r26, s32 *, 0x98);
            sp80 = lbl_80387810;
            temp_f2 = M2C_FIELD(&lbl_80227990, f32 *, 0) + M2C_FIELD(&lbl_80227990, f32 *, 0x18);
            temp_r28 = (u8 *)&lbl_80227990 + 0xB4 + (M2C_FIELD(temp_r27, u8 *, 0xA4) * 0xC);
            sp7C = lbl_8038780C;
            temp_f5 = M2C_FIELD(temp_r28, f32 *, 0);
            temp_f4 = M2C_FIELD(temp_r28, f32 *, 4) + temp_f2;
            sp70 = temp_f5;
            sp74 = temp_f4;
            sp78 = M2C_FIELD(temp_r28, f32 *, 8);
            sp84 = lbl_8038780C;
            var_f4 = M2C_BITWISE(f32, fn_80061F84((u32) &sp70, (u32) &sp7C, (u32) &spAC, temp_r26, 2U, lbl_80387814, temp_f2, lbl_8038780C, temp_f4, temp_f5));
            if (var_f4 < lbl_8038780C) {
                var_f4 = lbl_8038780C;
            }
            M2C_FIELD(temp_r26, f32 *, 0x33C) = (f32) M2C_FIELD(temp_r28, f32 *, 0);
            M2C_FIELD(temp_r26, f32 *, 0x340) = (f32) (var_f4 + (M2C_FIELD(temp_r28, f32 *, 4) + *((u8 *)&lbl_803851F8 + (M2C_FIELD(temp_r26, u8 *, 0x155) * 4))));
            M2C_FIELD(temp_r26, f32 *, 0x344) = (f32) M2C_FIELD(temp_r28, f32 *, 8);
            M2C_FIELD(temp_r27, f32 *, 0xCC) = (f32) lbl_8038780C;
            fn_80042068((u32) M2C_FIELD(temp_r26, u8 *, 0xE6), temp_r26);
            temp_r6 = (u8 *)&lbl_80227990 + 0xB4;
            temp_r4 = (u8 *)&lbl_80227990 + 0xF0;
            temp_r0_2 = M2C_FIELD(temp_r27, u8 *, 0xA4) * 0xC;
            temp_r5 = temp_r6 + temp_r0_2;
            temp_r4_2 = temp_r4 + temp_r0_2;
            sp88 = *(temp_r6 + temp_r0_2);
            sp8C = M2C_FIELD(temp_r5, f32 *, 4);
            sp90 = M2C_FIELD(temp_r5, f32 *, 8);
            sp40 = (s16) *(temp_r4 + temp_r0_2);
            sp42 = (s16) M2C_FIELD(temp_r4_2, s32 *, 4);
            sp44 = (s16) M2C_FIELD(temp_r4_2, s32 *, 8);
            fn_800D335C((u32) &sp8, 0U, 0U, 0x15FU, (u32) &sp88, (u32) &sp40, 0U, 1U, lbl_80387808);
            var_r3 = M2C_FIELD(temp_r26, u32 *, 0x2AC);
            M2C_FIELD(temp_r26, u32 *, 0x2AC) = (u32) (var_r3 + 1);
        }
        break;
    case 2:
        var_f1_2 = lbl_80387808;
        M2C_FIELD(temp_r27, f32 *, 0xCC) = (f32) (M2C_FIELD(temp_r27, f32 *, 0xCC) + (lbl_80385B08 / lbl_80387834));
        temp_f0_3 = M2C_FIELD(temp_r27, f32 *, 0xCC);
        if (var_f1_2 < temp_f0_3) {

        } else {
            var_f1_2 = temp_f0_3;
        }
        M2C_FIELD(temp_r27, f32 *, 0xCC) = var_f1_2;
        fn_8003B898(temp_r26 + 0x80, (u32) (temp_r27 + 0xA8), temp_r26 + 0x33C, 1U, M2C_FIELD(temp_r27, f32 *, 0xCC));
        var_r3 = fn_8003B5A8(temp_r26 + 0x90, (u32) (temp_r27 + 0xC0), (u32) ((u8 *)&lbl_80227990 + 0xF0 + (M2C_FIELD(temp_r27, u8 *, 0xA4) * 0xC)), 0U, M2C_FIELD(temp_r27, f32 *, 0xCC));
        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
        if (M2C_FIELD(temp_r27, f32 *, 0xCC) == lbl_80387808) {
            M2C_FIELD(temp_r26, f32 *, 0x2C4) = (f32) (lbl_80387830 * (f32) M2C_FIELD(temp_r27, u8 *, 0xA4));
            M2C_FIELD(temp_r26, f32 *, 0x2C8) = (f32) lbl_8038780C;
            M2C_FIELD(temp_r26, f32 *, 0x2CC) = (f32) lbl_8038780C;
            var_r3 = M2C_FIELD(temp_r26, u32 *, 0x2AC);
            M2C_FIELD(temp_r26, u32 *, 0x2AC) = (u32) (var_r3 + 1);
        }
        break;
    case 3:
        M2C_FIELD(temp_r26, s8 *, 0x260) = 0;
        M2C_FIELD(&lbl_802A2B60, u8 *, 0x154) = 1U;
        fn_800472AC(var_r3);
        temp_r3 = M2C_FIELD(temp_r26, s32 *, 0x3D4);
        if ((temp_r3 >= 0) && (fn_80090D98((u32) temp_r3) != 0)) {
            M2C_FIELD(temp_r26, s32 *, 0x3D4) = fn_80091020((u32) M2C_FIELD(temp_r26, s32 *, 0x3D4), lbl_8038780C);
        }
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x154) == 0) {
            M2C_FIELD(temp_r26, s16 *, 0xDE) = 0;
        }
        fn_800328A8(temp_r26, 0U, (u32) ((u8 *)&lbl_80227990 + 0x48 + ((M2C_FIELD(temp_r26, u8 *, 0x155) * 0x18) + 0xC)));
        M2C_FIELD(temp_r26, f32 *, 0x110) = (f32) lbl_8038780C;
        var_r3 = fn_80047C18(temp_r26, 2);
        break;
    }
    if (M2C_FIELD(temp_r26, f32 *, 0x110) < (lbl_80387854 * M2C_FIELD(temp_r26, f32 *, 0x118))) {
        M2C_FIELD(temp_r26, f32 *, 0x1A4) = (f32) lbl_8038780C;
    }
    return var_r3;
}
