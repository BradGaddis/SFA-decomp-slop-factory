#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_17_data_280;
__declspec(section ".data") extern const f32 lbl_17_rodata_C0;
__declspec(section ".data") extern f32 lbl_17_rodata_C8;
__declspec(section ".data") extern f32 lbl_17_rodata_F4;
extern f32 lbl_80385B08;

void fn_17_6448(u8 *arg0) {
    M2C_UNK __attribute__((aligned(16))) sp104;
    M2C_UNK spE0;
    M2C_UNK spBC;
    M2C_UNK sp98;
    f32 __attribute__((aligned(16))) sp8C;
    f32 sp88;
    f32 sp84;
    f32 sp80;
    f32 sp7C;
    f32 sp78;
    f32 sp74;
    f32 sp68;
    f32 sp64;
    f32 sp60;
    f32 sp5C;
    f32 sp58;
    f32 sp54;
    f32 sp50;
    f32 sp44;
    f32 sp40;
    f32 sp3C;
    f32 sp38;
    f32 sp34;
    f32 sp30;
    f32 sp2C;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f0_7;
    f32 temp_f0_8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    s32 temp_r0;
    s32 temp_r0_2;
    u8 temp_r3;
    void *temp_r30;
    void *temp_r30_2;
    void *temp_r4;
    void *temp_r6;
    void *temp_r6_2;
    void *temp_r6_3;
    void *temp_r6_4;

    u8 *sp28;
    u8 *sp24;
    u8 *sp4C;
    u8 *sp48;
    u8 *sp70;
    u8 *sp6C;
    u8 *sp94;
    u8 *sp90;
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x34);
    if (temp_r0 == 1) {
        goto block_18;
    }
    if (temp_r0 >= 1) {
        goto block_22;
    }
    if (temp_r0 >= 0) {
        goto block_4;
    }
    return;
block_4:
    temp_r4 = M2C_FIELD(arg0, u8 **, 0x100) + M2C_FIELD(arg0, s32 *, 0x10C);
    temp_r3 = M2C_FIELD(temp_r4, u8 *, 0x21D);
    if (!(temp_r3 & 8)) {
        goto block_22;
    }
    temp_r0_2 = temp_r3 & 3;
    M2C_FIELD(temp_r4, u8 *, 0x21D) = (u8) (temp_r3 & 0xFFFFFFF7);
    if (temp_r0_2 == 2) {
        goto block_13;
    }
    if (temp_r0_2 >= 2) {
        goto block_9;
    }
    if (temp_r0_2 >= 1) {
        goto block_11;
    }
    return;
block_9:
    if (temp_r0_2 >= 4) {
        goto block_22;
    }
    goto block_15;
block_11:
    temp_r6 = M2C_FIELD(arg0, void **, 0x100);
    if ((u32) *M2C_FIELD(temp_r6, u32 **, 0x12C) != (u32) M2C_FIELD(temp_r6, u32 *, 0x130)) {
        goto block_22;
    }
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x70);
    *((s32 *) &sp74) = temp_f2;
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x74);
    sp78 = temp_f1;
    temp_f4 = M2C_FIELD(arg0, f32 *, 0x78);
    sp7C = temp_f4;
  sp80 = temp_f0;
     temp_f0 = M2C_FIELD(temp_r6, f32 *, 0x140);
    temp_f0_2 = M2C_FIELD(temp_r6, f32 *, 0x144);
    sp84 = temp_f0_2;
    temp_f3 = M2C_FIELD(temp_r6, f32 *, 0x148);
    sp88 = temp_f3;
    sp80 = temp_f0 - temp_f2;
    sp84 = temp_f0_2 - temp_f1;
    sp88 = temp_f3 - temp_f4;
    fn_80011AE8((u32) &sp104, 0U, (u32) (arg0 + 0x40));
    fn_800131C4(&sp8C, &lbl_17_data_280, &sp104);
    sp74 += sp8C;
    sp78 += (float)(u32) sp90;
    sp7C += (float)(u32) sp94;
    fn_800293D0((u32) arg0, (u32) &sp74, (u32) &sp80, (u32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x100), u32 **, 0x12C), 0x72U);
    fn_800CF3D0((u32) arg0, 0x72U, (u32) (arg0 + 0x40), (u32) &lbl_17_data_280, 1U, lbl_17_rodata_C8);
    return;
block_13:
    temp_r6_2 = M2C_FIELD(arg0, void **, 0x100);
    if ((u32) *M2C_FIELD(temp_r6_2, u32 **, 0x12C) != (u32) M2C_FIELD(temp_r6_2, u32 *, 0x130)) {
        goto block_22;
    }
    temp_f2_2 = M2C_FIELD(arg0, f32 *, 0x70);
    sp50 = temp_f2_2;
    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x74);
    sp54 = temp_f1_2;
    temp_f4_2 = M2C_FIELD(arg0, f32 *, 0x78);
    sp58 = temp_f4_2;
    temp_f0_3 = M2C_FIELD(temp_r6_2, f32 *, 0x140);
    sp5C = temp_f0_3;
    temp_f0_4 = M2C_FIELD(temp_r6_2, f32 *, 0x144);
    sp60 = temp_f0_4;
    temp_f3_2 = M2C_FIELD(temp_r6_2, f32 *, 0x148);
    sp64 = temp_f3_2;
    sp5C = temp_f0_3 - temp_f2_2;
    sp60 = temp_f0_4 - temp_f1_2;
    sp64 = temp_f3_2 - temp_f4_2;
    fn_80011AE8((u32) &spE0, 0U, (u32) (arg0 + 0x40));
    temp_r30 = (u8 *)&lbl_17_data_280 + 0xC;
    fn_800131C4(&sp68, temp_r30, &spE0);
    sp50 += sp68;
    sp54 += (float)(u32) sp6C;
    sp58 += (float)(u32) sp70;
    fn_800293D0((u32) arg0, (u32) &sp50, (u32) &sp5C, (u32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x100), u32 **, 0x12C), 0x72U);
    fn_800CF3D0((u32) arg0, 0x72U, (u32) (arg0 + 0x40), (u32) temp_r30, 1U, lbl_17_rodata_C8);
    return;
block_15:
    temp_r6_3 = M2C_FIELD(arg0, void **, 0x100);
    if ((u32) *M2C_FIELD(temp_r6_3, u32 **, 0x12C) != (u32) M2C_FIELD(temp_r6_3, u32 *, 0x130)) {
        goto block_17;
    }
    temp_f2_3 = M2C_FIELD(arg0, f32 *, 0x70);
    sp2C = temp_f2_3;
    temp_f1_3 = M2C_FIELD(arg0, f32 *, 0x74);
    sp30 = temp_f1_3;
    temp_f4_3 = M2C_FIELD(arg0, f32 *, 0x78);
    sp34 = temp_f4_3;
    temp_f0_5 = M2C_FIELD(temp_r6_3, f32 *, 0x140);
    sp38 = temp_f0_5;
    temp_f0_6 = M2C_FIELD(temp_r6_3, f32 *, 0x144);
    sp3C = temp_f0_6;
    temp_f3_3 = M2C_FIELD(temp_r6_3, f32 *, 0x148);
    sp40 = temp_f3_3;
    sp38 = temp_f0_5 - temp_f2_3;
    sp3C = temp_f0_6 - temp_f1_3;
    sp40 = temp_f3_3 - temp_f4_3;
    fn_80011AE8((u32) &spBC, 0U, (u32) (arg0 + 0x40));
    fn_800131C4(&sp44, &lbl_17_data_280, &spBC);
    sp2C += sp44;
    sp30 += (float)(u32) sp48;
    sp34 += (float)(u32) sp4C;
    fn_800293D0((u32) arg0, (u32) &sp2C, (u32) &sp38, (u32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x100), u32 **, 0x12C), 0x72U);
    fn_800CF3D0((u32) arg0, 0x72U, (u32) (arg0 + 0x40), (u32) &lbl_17_data_280, 1U, lbl_17_rodata_C8);
block_17:
    M2C_FIELD(arg0, f32 *, 0x110) = (f32) lbl_17_rodata_F4;
    M2C_FIELD(arg0, s32 *, 0x34) = 1;
    return;
block_18:
    M2C_FIELD(arg0, f32 *, 0x110) = (f32) (M2C_FIELD(arg0, f32 *, 0x110) - lbl_80385B08);
    ((s32)0);
    if (M2C_FIELD(arg0, f32 *, 0x110) != lbl_17_rodata_C0) {
        goto block_22;
    }
    temp_r6_4 = M2C_FIELD(arg0, void **, 0x100);
    if ((u32) *M2C_FIELD(temp_r6_4, u32 **, 0x12C) != (u32) M2C_FIELD(temp_r6_4, u32 *, 0x130)) {
        goto block_21;
    }
    temp_f2_4 = M2C_FIELD(arg0, f32 *, 0x70);
    sp8 = temp_f2_4;
    temp_f1_4 = M2C_FIELD(arg0, f32 *, 0x74);
    spC = temp_f1_4;
    temp_f4_4 = M2C_FIELD(arg0, f32 *, 0x78);
    sp10 = temp_f4_4;
    temp_f0_7 = M2C_FIELD(temp_r6_4, f32 *, 0x140);
    *((s32 *) &sp14) = temp_f0_7;
    temp_f0_8 = M2C_FIELD(temp_r6_4, f32 *, 0x144);
    *((s32 *) &sp18) = temp_f0_8;
    temp_f3_4 = M2C_FIELD(temp_r6_4, f32 *, 0x148);
    *((s32 *) &sp1C) = temp_f3_4;
    sp14 = temp_f0_7 - temp_f2_4;
    sp18 = temp_f0_8 - temp_f1_4;
    sp1C = temp_f3_4 - temp_f4_4;
    fn_80011AE8((u32) &sp98, 0U, (u32) (arg0 + 0x40));
    temp_r30_2 = (u8 *)&lbl_17_data_280 + 0xC;
    fn_800131C4(&sp20, temp_r30_2, &sp98);
    sp8 += sp20;
    spC += (float)(u32) sp24;
    sp10 += (float)(u32) sp28;
    fn_800293D0((u32) arg0, (u32) &sp8, (u32) &sp14, (u32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x100), u32 **, 0x12C), 0x72U);
    fn_800CF3D0((u32) arg0, 0x72U, (u32) (arg0 + 0x40), (u32) temp_r30_2, 1U, lbl_17_rodata_C8);
block_21:
    M2C_FIELD(arg0, s32 *, 0x34) = 0;
block_22:
    return;
}
