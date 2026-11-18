#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern const f32 lbl_803881EC;
extern const f32 lbl_80388200;
extern const f32 lbl_80388204;
extern f32 lbl_80388208;

u32 fn_8007A608(u32 arg0, u32 arg1, u32 arg2) {
    M2C_UNK __attribute__((aligned(16))) sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    s16 spC;
    s16 spA;
    s16 sp8;
    M2C_UNK *temp_r3;
    M2C_UNK *var_r3;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f31;
    f32 var_f1;
    f32 var_f31;
    f32 var_f31_2;
    u32 b0;
    s32 var_r29;

    var_r3 = &lbl_802A2B60;
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) {
        temp_r3 = M2C_FIELD(arg0, M2C_UNK **, 0x104);
        if (temp_r3 == NULL) {
            return (u32) temp_r3;
        }
        *((s32 *) &temp_f30) = lbl_803881EC;
        M2C_FIELD(temp_r3, f32 *, 0x1AC) = temp_f30;
        var_r3 = M2C_FIELD(arg0, M2C_UNK **, 0x32C);
        if ((u32) var_r3 != (u32) M2C_FIELD(arg0, u32 *, 0x354)) {
            fn_80014340(M2C_BITWISE(f32, fn_800134B4(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0))), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            sp8 = M2C_FIELD(arg0, s16 *, 0x154);
            spA = M2C_FIELD(arg0, s16 *, 0x156);
            spC = M2C_FIELD(arg0, s16 *, 0x158);
            fn_800135E8((s32) &sp1C, (s32) &sp8, 0, (s32) &sp10);
            sp8 = (s16) (sp8 >> 1);
            spA = (s16) (spA >> 1);
            spC = (s16) (spC >> 1);
            sp10 *= lbl_80388200;
            sp14 *= lbl_80388200;
            sp18 *= lbl_80388200;
            fn_800139B8((s32) &sp1C, (s32) &sp8, 0, (s32) &sp10);
            fn_800134B4(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            temp_f1 = sp10 * sp10;
            temp_f2 = sp18 * sp18;
            var_f31 = temp_f30 + (temp_f2 + (temp_f1 + (sp14 * sp14)));
            var_f1 = M2C_BITWISE(f32, fn_800134B4(temp_f1, temp_f2, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
            temp_f30_2 = lbl_80388200;
            var_r29 = 0;
            do {
                fn_80014340(var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                sp8 = 0;
                spA = 0;
                spC = 0;
                fn_800135E8((s32) &sp1C, (s32) &sp8, 0, (s32) &sp10);
                sp8 = (s16) (sp8 >> 1);
                spA = (s16) (spA >> 1);
                spC = (s16) (spC >> 1);
                sp10 *= temp_f30_2;
                sp14 *= temp_f30_2;
                sp18 *= temp_f30_2;
                fn_800139B8((s32) &sp1C, (s32) &sp8, 0, (s32) &sp10);
                var_r3 = (int *) (fn_800134B4(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                var_r29 += 1;
                var_f1 = sp10 * sp10;
                var_f31 += (sp18 * sp18) + (var_f1 + (sp14 * sp14));
            } while (var_r29 < 0x24);
            temp_f31 = var_f31 - lbl_80388204;
            if (temp_f31 > lbl_803881EC) {
                var_f31_2 = temp_f31 * lbl_80388208;
                if (var_f31_2 > lbl_80388200) {
                    var_f31_2 = lbl_80388200;
                }
                var_r3 = M2C_FIELD(arg0, M2C_UNK **, 0x104);
                M2C_FIELD(var_r3, f32 *, 0x1AC) = var_f31_2;
            }
        }
        /* Duplicate return node #10. Try simplifying control flow for better match */
        return (u32) var_r3;
    }
    return (u32) var_r3;
}
