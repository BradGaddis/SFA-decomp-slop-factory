#include "types.h"
extern u32 fn_80132214();

extern u8 *lbl_803861D8;
extern void *lbl_803861DC;
extern void *lbl_803861E0;

extern void *memcpy(...);
extern M2C_UNK fn_800D9878(...);
extern M2C_UNK fn_800D9AA4(...);
u32 fn_800DC318(u32 arg0, u32 arg1, u32 arg2) {
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    f32 sp20;
    f32 sp38;
    f32 sp34;
    f32 sp30;
    f32 sp2C;
    f32 sp3C;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 *var_r4;
    f32 *var_r4_2;
    f32 temp_f3;
    f32 temp_f4;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r6;
    u8 temp_r6_2;
    u8 var_r3;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_3;
    void *temp_r5;
    u32 b0;

    u32 sp1C;
    u32 sp18;
    u32 sp28;
    u32 sp24;
    if ((s32) arg2 == 0) {
        temp_r3 = (void *)(arg1 + 8 + M2C_FIELD(M2C_FIELD(arg1, void **, 8), u8 *, 8));
        sp44 = M2C_FIELD(temp_r3, f32 *, 0);
        sp48 = M2C_FIELD(temp_r3, f32 *, 4);
        sp4C = M2C_FIELD(temp_r3, f32 *, 8);
        goto block_15;
    }
    temp_r6 = M2C_FIELD(lbl_803861E0, u8 *, 0x70);
    if (temp_r6 == 0) {
        temp_r5 = (void *)(arg1 + 8 + M2C_FIELD(M2C_FIELD(arg1, void **, 8), u8 *, 8));
        sp44 = M2C_FIELD(temp_r5, f32 *, 0);
        sp48 = M2C_FIELD(temp_r5, f32 *, 4);
        sp4C = M2C_FIELD(temp_r5, f32 *, 8);
        temp_r0 = M2C_FIELD(lbl_803861DC, u8 *, 0x50);
        if (temp_r0 != 0) {
            temp_f3 = M2C_FIELD(arg1, f32 *, 0);
            temp_f4 = M2C_FIELD(lbl_803861E0, f32 *, 0x6C);
            if (temp_f3 < temp_f4) {
                temp_r3_2 = (void *) (arg1 + temp_r0);
                var_r4 = &sp38;
                sp40 = M2C_FIELD(temp_r3_2, f32 *, 8) * temp_f3;
                sp38 = M2C_FIELD(temp_r3_2, f32 *, 0) * temp_f3;
                sp3C = M2C_FIELD(temp_r3_2, f32 *, 4) * temp_f3;
            } else {
                temp_r3_3 = (void *) (arg1 + temp_r0);
                var_r4 = ;
                var_r4 = var_r4 & sp2C;
                sp34 = M2C_FIELD(temp_r3_3, f32 *, 8) * temp_f4;
                sp2C = M2C_FIELD(temp_r3_3, f32 *, 0) * temp_f4;
                sp30 = M2C_FIELD(temp_r3_3, f32 *, 4) * temp_f4;
            }
            sp44 -= M2C_FIELD(var_r4, f32 *, 0);
            sp48 -= M2C_FIELD(var_r4, f32 *, 4);
            sp4C -= M2C_FIELD(var_r4, f32 *, 8);
        }
        goto block_15;
    }
    if (M2C_FIELD(arg1, u8 *, 4) & 4) {
        if ((s32) arg2 != (s32) (temp_r6 + 1)) {
            fn_800D9AA4((u32) &sp20, arg1, arg2 - 1, (u32) temp_r6, (u32) lbl_803861E0, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            sp44 = sp20;
            sp48 = sp24;
            sp4C = sp28;
            goto block_15;
        }
        return fn_800D9878(arg0, arg1, arg2 - 1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    }
    temp_r6_2 = M2C_FIELD(lbl_803861DC, u8 *, 0x55);
    if ((s32) arg2 != (s32) M2C_FIELD(arg1 + (temp_r6_2 + 9), M2C_UNK *, 0)) {
        fn_800D9AA4((u32) &sp14, arg1, arg2, (u32) temp_r6_2, (u32) lbl_803861E0, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        sp44 = sp14;
        sp48 = sp18;
        sp4C = sp1C;
block_15:
        var_r3 = M2C_FIELD(lbl_803861D8, u8 *, 0x1A8);
        if (((u32) (-(s32) var_r3 | var_r3) >> 0x1FU) != 0) {
            temp_r0_2 = M2C_FIELD(M2C_FIELD(lbl_803861D8, void **, 0x6C), u8 *, 7);
            if (temp_r0_2 != 0) {
                var_r3 = (u8) (lbl_803861D8 + 0x6C + temp_r0_2);
            } else {
                var_r3 = 0;
            }
            var_r4_2 = &sp8;
            sp10 = M2C_FIELD(var_r3, f32 *, 0x2C) + ((sp4C * M2C_FIELD(var_r3, f32 *, 0x20)) + ((sp44 * M2C_FIELD(var_r3, f32 *, 8)) + (sp48 * M2C_FIELD(var_r3, f32 *, 0x14))));
            sp8 = M2C_FIELD(var_r3, f32 *, 0x24) + ((sp4C * M2C_FIELD(var_r3, f32 *, 0x18)) + ((sp44 * M2C_FIELD(var_r3, f32 *, 0)) + (sp48 * M2C_FIELD(var_r3, f32 *, 0xC))));
            spC = M2C_FIELD(var_r3, f32 *, 0x28) + ((sp4C * M2C_FIELD(var_r3, f32 *, 0x1C)) + ((sp44 * M2C_FIELD(var_r3, f32 *, 4)) + (sp48 * M2C_FIELD(var_r3, f32 *, 0x10))));
        } else {
            var_r4_2 = &sp44;
        }
        M2C_STRUCT_COPY(arg0, var_r4_2, 0xC);
        return (u32) var_r3;
    }
    return fn_800D9878(arg0, arg1, arg2, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
}
