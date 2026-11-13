#include "types.h"

extern void fn_18_5B48();
extern void fn_18_5B88();
extern void fn_18_5C08();
__declspec(section ".data") extern M2C_UNK lbl_18_data_0;
__declspec(section ".data") extern f32 lbl_18_rodata_160;
__declspec(section ".data") extern f32 lbl_18_rodata_164;
__declspec(section ".data") extern const f32 lbl_18_rodata_74;
__declspec(section ".data") extern const f32 lbl_18_rodata_7C;
__declspec(section ".data") extern f32 lbl_18_rodata_90;
__declspec(section ".data") extern f32 lbl_18_rodata_E0;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

void fn_18_55C4(u8 * __restrict arg0) {
    u8 *self = arg0;
    f32 sp50;
    M2C_UNK sp4C;
    f32 sp48;
    s32 sp44;
    s32 sp40;
    f32 sp38;
    M2C_UNK sp34;
    f32 sp30;
    s32 sp2C;
    s32 sp28;
    M2C_UNK sp20;
    s16 sp1C;
    s16 sp1A;
    s16 sp18;
    M2C_UNK sp10;
    s16 spC;
    s16 spA;
    s16 sp8;
    f32 var_f1;
    s16 temp_r3_2;
    s32 temp_r0_2;
    s32 temp_r28;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 var_r26;
    s32 var_r27;
    u32 temp_r3;
    u32 temp_ret;
    u8 temp_r0;
    void *temp_r4;
    void *temp_r6;
    void *temp_r6_2;
    void *temp_r6_3;

    if ((u8) M2C_FIELD(self, u8 *, 0x118) == 0) {
        goto block_3;
    }
    if (M2C_FIELD(self, s16 *, 0xDE) <= 0) {
        goto block_3;
    }
    M2C_FIELD(self, s8 *, 0xCC) = 0x1E;
    goto block_4;
block_3:
    M2C_FIELD(self, s8 *, 0xCC) = 0x11;
block_4:
    temp_r0 = M2C_FIELD(self, u8 *, 0x108);
    if (temp_r0 == 3) {
        goto block_9;
    }
    if (temp_r0 == 5) {
        goto block_9;
    }
    var_f1 = M2C_FIELD(M2C_FIELD(self, void **, 0x104), f32 *, 0x16C);
    if (!(var_f1 < lbl_18_rodata_74)) {
        goto block_8;
    }
    var_f1 = -var_f1;
block_8:
    M2C_FIELD(self, s32 *, 0x90) = (s32) -var_f1;
    M2C_FIELD(self, s32 *, 0x94) = (s32) -((lbl_18_rodata_164 * M2C_FIELD(M2C_FIELD(self, void **, 0x104), f32 *, 0x16C)) - (f32) M2C_FIELD(self, s16 *, 0x10A));
    goto block_10;
block_9:
    M2C_FIELD(self, s32 *, 0x94) = (s32) M2C_FIELD(self, s16 *, 0x10A);
block_10:
    temp_r0_2 = M2C_FIELD(self, s32 *, 0x34);
    if (temp_r0_2 == 2) {
        goto block_23;
    }
    if (temp_r0_2 >= 2) {
        goto block_15;
    }
    if (temp_r0_2 == 0) {
        goto block_18;
    }
    if (temp_r0_2 >= 0) {
        goto block_21;
    }
    return;
block_15:
    if (temp_r0_2 == 4) {
        goto block_37;
    }
    if (temp_r0_2 >= 4) {
        goto block_39;
    }
    goto block_25;
block_18:
    if ((u8) M2C_FIELD(self, u8 *, 0x118) == 0) {
        goto block_20;
    }
    M2C_FIELD(self, f32 *, 0x110) = (f32) lbl_18_rodata_7C;
    M2C_FIELD(self, s32 *, 0x34) = 3;
    goto block_25;
block_20:
    M2C_FIELD(self, f32 *, 0x110) = (f32) lbl_18_rodata_74;
    M2C_FIELD(self, f32 *, 0x114) = (f32) lbl_18_rodata_7C;
    sp44 = 0;
    *((s32 *) &sp48) = lbl_18_rodata_160;
    sp40 = (s32) (lbl_18_rodata_90 * (M2C_FIELD(M2C_FIELD(self, void **, 0x104), f32 *, 0x100) + M2C_FIELD(self, f32 *, 0x10C)));
    fn_8003C754(&sp4C, &sp40);
  sp18 = 0;
     temp_r5 = M2C_FIELD(self, u8 *, 0x109) * 4;
    sp50 = *((u8 *)&lbl_18_data_0 + 0x4A8 + temp_r5);
    sp1A = (s16) sp40;
    sp1C = 0;
    fn_800D335C((u32) &sp20, 0U, 0U, 0x26CU, (u32) &sp4C, (u32) &sp18, 0U, 1U, *((u8 *)&lbl_18_data_0 + 0x4B4 + temp_r5));
    M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
block_21:
    M2C_FIELD(self, f32 *, 0x110) = (f32) (M2C_FIELD(self, f32 *, 0x110) + lbl_80385B08);
    ((s32)0);
    if (M2C_FIELD(self, f32 *, 0x110) != lbl_18_rodata_7C) {
        goto block_39;
    }
    M2C_FIELD(self, f32 *, 0x110) = (f32) lbl_18_rodata_7C;
    M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
    return;
block_23:
    M2C_FIELD(self, f32 *, 0x114) = (f32) (M2C_FIELD(self, f32 *, 0x114) - lbl_80385B08);
    ((s32)0);
    if (M2C_FIELD(self, f32 *, 0x114) != lbl_18_rodata_74) {
        goto block_39;
    }
    M2C_FIELD(self, f32 *, 0x114) = (f32) lbl_18_rodata_74;
    M2C_FIELD(self, u8 *, 0x118) = 1U;
    M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
    return;
block_25:
    fn_8001FDE0(self);
    if (M2C_FIELD(self, s16 *, 0xDE) <= 0) {
        goto block_27;
    }
    if ((u8) M2C_FIELD(M2C_FIELD(self, void **, 0x100), u8 *, 0x108) == 0) {
        goto block_39;
    }
block_27:
    temp_r6 = M2C_FIELD(self, void **, 0x100);
    M2C_FIELD(temp_r6, s32 *, 0x110) = (s32) (M2C_FIELD(temp_r6, s32 *, 0x110) | (1 << M2C_FIELD(self, u8 *, 0x108)));
    temp_r4 = M2C_FIELD(self, void **, 0x100);
    M2C_FIELD(temp_r4, s32 *, 0x10C) = (s32) (M2C_FIELD(temp_r4, s32 *, 0x10C) | (1 << M2C_FIELD(self, u8 *, 0x108)));
    M2C_FIELD(self, f32 *, 0x110) = (f32) lbl_18_rodata_74;
    if ((u8) M2C_FIELD(M2C_FIELD(self, void **, 0x100), u8 *, 0x108) != 0) {
        goto block_29;
    }
    sp30 = lbl_18_rodata_E0;
    sp2C = 0;
    sp28 = (s32) (lbl_18_rodata_90 * (M2C_FIELD(M2C_FIELD(self, void **, 0x104), f32 *, 0x100) + M2C_FIELD(self, f32 *, 0x10C)));
    fn_8003C754(&sp34, &sp28);
  sp8 = 0;
     temp_r5_2 = M2C_FIELD(self, u8 *, 0x109) * 4;
    sp38 = *((u8 *)&lbl_18_data_0 + 0x490 + temp_r5_2);
    spA = (s16) sp28;
    spC = 0;
    fn_800D335C((u32) &sp10, 0U, 0U, 0x26BU, (u32) &sp34, (u32) &sp8, 0U, 1U, *((u8 *)&lbl_18_data_0 + 0x49C + temp_r5_2));
block_29:
    var_r27 = 0;
    var_r26 = 0;
    temp_r28 = *((u8 *)&lbl_18_data_0 + 0x478 + (M2C_FIELD(self, u8 *, 0x109) * 4));
    goto loop_33;
block_30:
    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) self, -1, 0x180);
    temp_r3 = temp_ret;
    if (temp_r3 == 0) {
        goto block_32;
    }
    M2C_FIELD(temp_r3, void **, 0xC0) = self;
    M2C_FIELD(temp_r3, void **, 0xC4) = (void *) (*((u8 *)&lbl_18_data_0 + 0x484 + (M2C_FIELD(self, u8 *, 0x109) * 4)) + var_r26);
    fn_8002010C(temp_r3, 1U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
    M2C_FIELD(temp_r3, s8 *, 0xAC) = 2;
    M2C_FIELD(temp_r3, s32 *, 0xA8) = (s32) M2C_FIELD(M2C_FIELD(temp_r3, void **, 0xC4), s32 *, 0);
    M2C_FIELD(temp_r3, s32 *, 0x90) = fn_8003C9A4(0, 0xFFFF);
    M2C_FIELD(temp_r3, s32 *, 0x94) = fn_8003C9A4(0, 0xFFFF);
    M2C_FIELD(temp_r3, s32 *, 0x98) = fn_8003C9A4(0, 0xFFFF);
    M2C_FIELD(temp_r3, f32 *, 0x150) = (f32) M2C_FIELD(M2C_FIELD(temp_r3, void **, 0xC4), f32 *, 4);
    M2C_FIELD(temp_r3, f32 *, 0x154) = (f32) M2C_FIELD(M2C_FIELD(temp_r3, void **, 0xC4), f32 *, 8);
    M2C_FIELD(temp_r3, f32 *, 0x158) = (f32) M2C_FIELD(M2C_FIELD(temp_r3, void **, 0xC4), f32 *, 0xC);
    M2C_FIELD(temp_r3, f32 *, 0x170) = (f32) lbl_18_rodata_74;
    M2C_FIELD(temp_r3, f32 *, 0x16C) = (f32) lbl_18_rodata_74;
    M2C_FIELD(temp_r3, f32 *, 0x168) = (f32) lbl_18_rodata_74;
    M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_18_5C08);
    M2C_FIELD(temp_r3, M2C_UNK **, 0x24) = (int *) (&fn_18_5B88);
    M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *) (&fn_18_5B48);
block_32:
    var_r26 += 0x10;
    var_r27 += 1;
loop_33:
    if (var_r27 < temp_r28) {
        goto block_30;
    }
    fn_8009145C(0x39U, (u32) (self + 0x70), 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_18_rodata_7C, lbl_18_rodata_74);
    temp_r3_2 = M2C_FIELD(self, s16 *, 0xDC);
    if (temp_r3_2 < 0) {
        goto block_36;
    }
    fn_80067B58((u32) temp_r3_2);
    M2C_FIELD(self, s16 *, 0xDC) = -1;
block_36:
    M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
    return;
block_37:
    if ((u16) M2C_FIELD(self, u16 *, 8) != 0) {
        goto block_39;
    }
    temp_r6_2 = M2C_FIELD(self, void **, 0x100);
    M2C_FIELD(temp_r6_2, s32 *, 0x110) = (s32) (M2C_FIELD(temp_r6_2, s32 *, 0x110) & ~(1 << M2C_FIELD(self, u8 *, 0x108)));
    temp_r6_3 = M2C_FIELD(self, void **, 0x100);
    M2C_FIELD(temp_r6_3, s32 *, 0x114) = (s32) (M2C_FIELD(temp_r6_3, s32 *, 0x114) | (1 << M2C_FIELD(self, u8 *, 0x108)));
    fn_8003CFD0((u32) &lbl_802B2900, (u32) self);
block_39:
    return;
}
