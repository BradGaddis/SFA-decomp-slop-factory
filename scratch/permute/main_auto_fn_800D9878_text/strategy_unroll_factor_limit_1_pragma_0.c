#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern u8 *lbl_803861D8;
extern void *lbl_803861DC;
extern void *lbl_803861E0;
extern const f32 lbl_803894F0;

extern void *memcpy(...);
void fn_800D9878(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    f32 sp58;
    f32 sp54;
    f32 sp50;
    f32 sp4C;
    u32 sp48;
    u32 sp44;
    f32 sp40;
    f32 sp3C;
    f32 sp38;
    u32 sp2C;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 *var_r4;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f6;
    f32 var_f1;
    u8 temp_r0;
    u8 temp_r3_2;
    u8 var_r3;
    void *temp_r3;
    void *var_r3_2;

    u8 *sp28;
    u8 *sp24;
    u8 *sp34;
    u8 *sp30;
    var_f1 = farg0;
    if (arg2 != 0) {
        var_r3 = 0;
        if ((u8) M2C_FIELD(lbl_803861E0, u8 *, 0x70) != 0) {
            var_f1 = M2C_FIELD(lbl_803861E0, f32 *, 0x6C);
            if (var_f1 != lbl_803894F0) {
                var_r3 = 1;
            }
        }
        if (var_r3 == 0) {
            goto block_5;
        }
        temp_f1 = M2C_BITS_F32(fn_800D9AA4((u32) &sp2C, arg1, arg2 - 1, ((s32)0), ((s32)0), var_f1, farg1, farg2, farg3));
        sp44 = sp2C;
        sp48 = (unsigned int) (sp30);
        sp4C = (float)(u32) (sp34);
        fn_800D9AA4((u32) &sp20, arg1, arg2, sp30, sp2C, temp_f1, ((s32)0), ((s32)0), ((s32)0));
        sp38 = sp20;
        sp3C = (float)(u32) (sp24);
        sp40 = (float)(u32) (sp28);
        temp_f2 = M2C_BITS_F32(sp44) - sp38;
        temp_f4 = M2C_BITS_F32(sp48) - sp3C;
        temp_f6 = (float)(u32) (*(arg1 + M2C_FIELD(lbl_803861DC, u8 ***, 0x55)));
        temp_f3 = sp4C - sp40;
        sp14 = temp_f2;
        sp18 = temp_f4;
        sp1C = temp_f3;
        sp50 = sp38 + ((f32) temp_f2 * temp_f6);
        sp54 = sp3C + ((f32) temp_f4 * temp_f6);
        sp58 = sp40 + ((f32) temp_f3 * temp_f6);
    } else {
block_5:
        temp_r3 = (void *) (arg1 + 8 + M2C_FIELD(M2C_FIELD(arg1, void **, 8), u8 *, 8));
        sp50 = M2C_FIELD(temp_r3, f32 *, 0);
        sp54 = M2C_FIELD(temp_r3, f32 *, 4);
        sp58 = M2C_FIELD(temp_r3, f32 *, 8);
    }
    temp_r3_2 = M2C_FIELD(lbl_803861D8, u8 *, 0x1A8);
    if (((u32) (-(s32) temp_r3_2 | temp_r3_2) >> 0x1FU) != 0) {
        temp_r0 = M2C_FIELD(M2C_FIELD(lbl_803861D8, void **, 0x6C), u8 *, 7);
        if (temp_r0 != 0) {
            var_r3_2 = lbl_803861D8 + 0x6C + temp_r0;
        } else {
            var_r3_2 = NULL;
        }
        var_r4 = &sp8;
        sp10 = M2C_FIELD(var_r3_2, f32 *, 0x2C) + ((sp58 * M2C_FIELD(var_r3_2, f32 *, 0x20)) + ((sp50 * M2C_FIELD(var_r3_2, f32 *, 8)) + (sp54 * M2C_FIELD(var_r3_2, f32 *, 0x14))));
        sp8 = M2C_FIELD(var_r3_2, f32 *, 0x24) + ((sp58 * M2C_FIELD(var_r3_2, f32 *, 0x18)) + ((sp50 * M2C_FIELD(var_r3_2, f32 *, 0)) + (sp54 * M2C_FIELD(var_r3_2, f32 *, 0xC))));
        spC = M2C_FIELD(var_r3_2, f32 *, 0x28) + ((sp58 * M2C_FIELD(var_r3_2, f32 *, 0x1C)) + ((sp50 * M2C_FIELD(var_r3_2, f32 *, 4)) + (sp54 * M2C_FIELD(var_r3_2, f32 *, 0x10))));
    } else {
        var_r4 = &sp50;
    }
    M2C_STRUCT_COPY(arg0, var_r4, 0xC);
}
