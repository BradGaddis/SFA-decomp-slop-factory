#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80215158;
__declspec(section ".data") extern M2C_UNK lbl_802151D8;
extern f32 lbl_803855E8;
extern f32 lbl_803861BC;
extern const f32 lbl_80389814;
extern const f32 lbl_8038981C;
extern const f32 lbl_80389840;
extern f32 lbl_80389844;
extern f32 lbl_80389848;
extern const f32 lbl_8038984C;
extern const f32 lbl_80389850;

extern void *memcpy(...);
u32 fn_800EC87C(u32 arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    f32 spD0;
    f32 spCC;
    f32 spC8;
    M2C_UNK sp58;
    M2C_UNK sp54;
    f32 sp8;
    M2C_UNK sp4;
    f32 *temp_r5;
    f32 *var_r7;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f5;
    f32 temp_f6;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f0_4;
    f32 var_f3;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_r3_2;
    s32 var_r4;
    s32 var_r9;
    u32 var_r3;
    void *temp_r4;
    u8 *temp_r6;
    u8 *var_r3_3;
    u8 *var_r4_2;
    u8 *var_r8;

    temp_f31 = lbl_803861BC;
    M2C_FIELD(arg0, f32 *, 0x14) = (f32) (M2C_FIELD(arg0, f32 *, 0x14) + temp_f31);
    fn_800D3CE8(M2C_FIELD(arg0, void **, 4), (s32) arg1);
    if (fn_800D38E4(M2C_FIELD(arg0, void **, 4)) == 0U) {
        goto block_5;
    }
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x20);
    if (temp_r0 >= 2) {
        goto block_5;
    }
    if (temp_r0 >= 0) {
        goto block_4;
    }
    goto block_5;
block_4:
    M2C_FIELD(arg0, s32 *, 0x20) = 2;
block_5:
    M2C_STRUCT_COPY((s32) &sp54 + 4, (s32) (&lbl_80215158 - 4) + 4, 0x80);
    temp_f0 = lbl_80389844 * lbl_803855E8;
    spC8 = lbl_80389840 * lbl_803855E8;
    spCC = temp_f0;
    spD0 = temp_f0;
    var_r3 = M2C_FIELD(arg0, s32 *, 0x10) << 6;
    temp_r6 = (unsigned char *) (&sp58 + var_r3);
    M2C_STRUCT_COPY((s32) &sp4 + 4, (s32) (&lbl_802151D8 - 4) + 4, 0x50);
    temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x20);
    var_r7 = &sp8;
    if (temp_r0_2 == 1) {
        goto block_45;
    }
    if (temp_r0_2 >= 1) {
        goto block_9;
    }
    if (temp_r0_2 >= 0) {
        goto block_11;
    }
    return var_r3;
block_9:
    if (temp_r0_2 >= 3) {
        goto block_45;
    }
    goto block_35;
block_11:
    var_r8 = (unsigned char *) (arg0 + 0x24);
    var_f0 = lbl_8038981C;
    var_r9 = 0;
    var_ctr = 4;
loop_12:
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x14);
    temp_f3 = *var_r7;
    ((s32)0);
    if (temp_f2 == temp_f3) {
        goto block_25;
    }
    ((s32)0);
    if (temp_f2 != lbl_80389848) {
        goto block_15;
    }
    var_f3 = lbl_8038981C;
    goto block_16;
block_15:
    var_f3 = (temp_f2 - temp_f3) / (lbl_80389848 - temp_f3);
block_16:
    var_r3_3 = temp_r6;
    var_r4 = 0;
    goto loop_18;
block_17:
    var_r3_3 += 4;
    var_r4 += 1;
loop_18:
    if (var_f3 > M2C_FIELD(var_r3_3, f32 *, 8)) {
        goto block_17;
    }
    temp_r4 = temp_r6 + (var_r4 * 4);
    temp_f4 = M2C_FIELD(temp_r4, f32 *, 4);
    temp_f6 = M2C_FIELD(temp_r4, f32 *, 0x14) * var_f0;
    temp_f5 = (var_f3 - temp_f4) / (M2C_FIELD(temp_r4, f32 *, 8) - temp_f4);
    M2C_FIELD(var_r8, f32 *, 0) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 4), f32 *, 0xE8) * ((temp_f5 * ((M2C_FIELD(temp_r4, f32 *, 0x18) * var_f0) - temp_f6)) + temp_f6));
    temp_f2_2 = M2C_FIELD(temp_r4, f32 *, 0x24);
    if (temp_f2_2 == lbl_80389814) {
        goto block_21;
    }
    M2C_FIELD(var_r8, f32 *, 4) = (f32) (M2C_FIELD(var_r8, f32 *, 0) * temp_f2_2);
block_21:
    temp_r5 = &var_r7[var_r4];
    var_r3 = (u32) M2C_FIELD(arg0, void **, 4);
    temp_f4_2 = M2C_FIELD(temp_r4, f32 *, 0x30) * M2C_FIELD(temp_r5, f32 *, 4);
    M2C_FIELD(var_r8, f32 *, 8) = (f32) (M2C_FIELD(var_r3, f32 *, 0xE8) * ((temp_f5 * ((M2C_FIELD(temp_r4, f32 *, 0x34) * M2C_FIELD(temp_r5, f32 *, 8)) - temp_f4_2)) + temp_f4_2));
    if (var_r9 != 0) {
        goto block_23;
    }
    if ((u32) M2C_FIELD(arg0, u32 *, 0x1C) == 0U) {
        goto block_25;
    }
block_23:
    if (lbl_8038981C != M2C_FIELD(temp_r4, f32 *, 8)) {
        goto block_25;
    }
    M2C_FIELD(var_r8, f32 *, 0xC) = (f32) (lbl_8038981C - temp_f5);
block_25:
    var_r9 += 1;
    var_r8 += 0x10;
    var_r7 += 0x14;
    var_f0 += M2C_FIELD(temp_r6, f32 *, 0);
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_12;
    }
    temp_f2_3 = M2C_FIELD(arg0, f32 *, 0x14);
    if (!(temp_f2_3 < lbl_8038984C)) {
        goto block_28;
    }
    var_f0_2 = lbl_80389814;
    goto block_31;
block_28:
    ((s32)0);
    if (temp_f2_3 != lbl_80389848) {
        goto block_30;
    }
    var_f0_2 = lbl_8038981C;
    goto block_31;
block_30:
    var_f0_2 = (temp_f2_3 - lbl_8038984C) / lbl_8038984C;
block_31:
    M2C_FIELD(arg0, f32 *, 0x18) = var_f0_2;
    ((s32)0);
    if (M2C_FIELD(arg0, f32 *, 0x14) != lbl_80389848) {
        goto block_45;
    }
    var_r3_2 = 1;
    if ((u32) M2C_FIELD(arg0, u32 *, 0x1C) == 0U) {
        goto block_34;
    }
    var_r3_2 = 2;
block_34:
    M2C_FIELD(arg0, s32 *, 0x20) = var_r3_2;
    return (u32) var_r3_2;
block_35:
    var_r4_2 = (unsigned char *) (arg0 + 0x24);
    temp_f3_2 = lbl_80389850 * temp_f31;
    var_ctr_2 = 2;
loop_36:
    M2C_FIELD(var_r4_2, f32 *, 0) = (f32) (M2C_FIELD(var_r4_2, f32 *, 0) + temp_f3_2);
    M2C_FIELD(var_r4_2, f32 *, 8) = (f32) -((temp_f31 * (M2C_FIELD(temp_r6, f32 *, 0x3C) * M2C_FIELD(M2C_FIELD(arg0, void **, 4), f32 *, 0xE8))) - M2C_FIELD(var_r4_2, f32 *, 8));
    temp_f0_2 = M2C_FIELD(var_r4_2, f32 *, 0xC);
    if (!(temp_f0_2 > temp_f3_2)) {
        goto block_38;
    }
    var_f0_3 = temp_f0_2 - temp_f3_2;
    goto block_39;
block_38:
    var_f0_3 = lbl_80389814;
block_39:
    M2C_FIELD(var_r4_2, f32 *, 0xC) = var_f0_3;
    M2C_FIELD(var_r4_2, f32 *, 0x10) = (f32) (M2C_FIELD(var_r4_2, f32 *, 0x10) + temp_f3_2);
    var_r3 = (u32) M2C_FIELD(arg0, void **, 4);
    M2C_FIELD(var_r4_2, f32 *, 0x18) = (f32) -((temp_f31 * (M2C_FIELD(temp_r6, f32 *, 0x3C) * M2C_FIELD(var_r3, f32 *, 0xE8))) - M2C_FIELD(var_r4_2, f32 *, 0x18));
    temp_f0_3 = M2C_FIELD(var_r4_2, f32 *, 0x1C);
    if (!(temp_f0_3 > temp_f3_2)) {
        goto block_41;
    }
    var_f0_4 = temp_f0_3 - temp_f3_2;
    goto block_42;
block_41:
    var_f0_4 = lbl_80389814;
block_42:
    M2C_FIELD(var_r4_2, f32 *, 0x1C) = var_f0_4;
    var_r4_2 += 0x20;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_36;
    }
    if (lbl_80389814 != M2C_FIELD(arg0, f32 *, 0x30)) {
        goto block_45;
    }
    M2C_FIELD(arg0, s32 *, 0x20) = 3;
block_45:
    return var_r3;
}
