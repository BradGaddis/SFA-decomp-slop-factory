#include "types.h"

#pragma use_lmw_stmw off

__declspec(section ".data") extern M2C_UNK lbl_802FA330;
__declspec(section ".data") extern M2C_UNK lbl_802FA358;
extern s32 lbl_8038593C;
extern u32 lbl_80386968;
extern u32 lbl_8038696C;
extern u32 lbl_80386974;
extern const f32 lbl_8038ACC8;
extern const f32 lbl_8038ACCC;
extern const f64 lbl_8038ACD0;
extern f32 lbl_8038AD0C;
extern f32 lbl_8038AD10;

u32 fn_8016E3A4(u32 arg0) {
    u8 sp_pad_16[0x10] = {0};
    volatile f32 sp24;
    volatile f32 sp20;
    volatile f32 sp1C;
    volatile f32 sp18;
    volatile f32 sp14;
    volatile f32 sp10;
    volatile s32 spC;
    volatile s32 sp8;
    f32 temp_f31;
    u32 temp_r0;
    u32 *var_r30;
    u32 *var_r5;
    u32 temp_r0_2;
    u32 temp_r3;
    u32 var_r0;
    u32 var_r4;
    void *temp_r3_2;

    f32 __m2c_bw1;
  sp14 = lbl_8038ACC8;
     sp10 = lbl_8038AD0C;
    sp18 = lbl_8038ACC8;
    sp1C = lbl_8038ACC8;
     sp20 = lbl_8038ACC8;
  sp24 = lbl_8038ACC8;
    fn_801828EC(1U, (u32) &sp10, 1U, ((s32)0));
    lbl_80386968 = M2C_FIELD(arg0, u32 *, 0x70);
    ((volatile s32 *)((u8 *)arg0 + 0xF4))[M2C_FIELD(arg0, u32 *, 0x74)] = (s32) (M2C_FIELD(arg0, u32 *, 0) + 1);
    ((volatile s32 *)((u8 *)arg0 + 0x144))[M2C_FIELD(arg0, u32 *, 0x74)] = (s32) (M2C_FIELD(arg0, s32 *, 4) + 1);
    sp8 = 0;
    spC = 0;
    fn_801827C4(M2C_FIELD(arg0, u32 *, 0x70), M2C_FIELD(arg0, u32 *, 0x74), 0U, 3U, 1U, 0U, 0U, 0U);
    fn_8016C918(arg0, M2C_FIELD(arg0, u32 *, 0x74));
    M2C_FIELD(arg0, u8 **, 0x88) = (u8 *) (M2C_FIELD(arg0, u8 **, 0x88) + 0x20);
    temp_r3_2 = M2C_FIELD(arg0, void **, 0x88);
    var_r5 = M2C_FIELD(temp_r3_2, u32 **, 0x14);
    if (var_r5 != NULL) {
        goto block_2;
    }
    var_r0 = 0U;
    goto block_44;
block_2:
    var_r4 = M2C_FIELD(temp_r3_2, u32 *, 0x10);
    if (var_r4 & 1) {
        goto loop_16;
    }
    var_r5 = NULL;
    goto block_17;
block_5:
    if ((s32) temp_r0 == 2) {
        goto block_14;
    }
    if ((s32) temp_r0 >= 2) {
        goto block_10;
    }
    if ((s32) temp_r0 == 0) {
        goto block_12;
    }
    if ((s32) temp_r0 >= 0) {
        goto block_13;
    }
    goto loop_16;
block_10:
    if ((s32) temp_r0 >= 4) {
        goto loop_16;
    }
    goto block_15;
block_12:
    var_r5 = (u32 *)((u8 *)var_r5 + 0x18);
    goto loop_16;
block_13:
    var_r5 = (u32 *)((u8 *)var_r5 + 0x18);
    goto loop_16;
block_14:
    var_r5 = (u32 *)((u8 *)var_r5 + 8);
    goto loop_16;
block_15:
    var_r5 = (u32 *)((u8 *)var_r5 + 8);
loop_16:
    temp_r0 = *var_r5;
    if (temp_r0 != 0U) {
        goto block_5;
    }
block_17:
    if (var_r5 == NULL) {
        goto block_19;
    }
    M2C_FIELD(var_r5, f32 *, 0xC) = (f32) (M2C_FIELD(var_r5, f32 *, 4) * *(f32 *)((u8 *)&lbl_802FA330 + (M2C_FIELD(var_r5, s32 *, 0x14) * 4)));
    M2C_FIELD(var_r5, f32 *, 0x10) = (f32) (M2C_FIELD(var_r5, f32 *, 8) * *(f32 *)((u8 *)&lbl_802FA358 + (M2C_FIELD(var_r5, s32 *, 0x14) * 4)));
    PSMTXTrans(arg0 + 0x2C, M2C_FIELD(var_r5, f32 *, 0xC), M2C_FIELD(var_r5, f32 *, 0x10), lbl_8038ACC8);
    goto block_43;
block_19:
    if (var_r4 & 2) {
        goto block_21;
    }
    var_r30 = NULL;
    goto block_34;
block_21:
    var_r30 = M2C_FIELD(temp_r3_2, u32 **, 0x14);
    goto loop_33;
block_22:
    if ((s32) temp_r0_2 == 2) {
        goto block_31;
    }
    if ((s32) temp_r0_2 >= 2) {
        goto block_27;
    }
    if ((s32) temp_r0_2 == 0) {
        goto block_29;
    }
    if ((s32) temp_r0_2 >= 0) {
        goto block_30;
    }
    goto loop_33;
block_27:
    if ((s32) temp_r0_2 >= 4) {
        goto loop_33;
    }
    goto block_32;
block_29:
    var_r30 = (u32 *)((u8 *)var_r30 + 0x18);
    goto loop_33;
block_30:
    var_r30 = (u32 *)((u8 *)var_r30 + 0x18);
    goto loop_33;
block_31:
    var_r30 = (u32 *)((u8 *)var_r30 + 8);
    goto loop_33;
block_32:
    var_r30 = (u32 *)((u8 *)var_r30 + 8);
loop_33:
    temp_r0_2 = *var_r30;
    if (temp_r0_2 != 1U) {
        goto block_22;
    }
block_34:
    if (var_r30 == NULL) {
        goto block_42;
    }
    if ((u32) lbl_8038593C == 0U) {
        goto block_41;
    }
    if ((u32) M2C_FIELD(var_r30, u32 *, 0x14) == (u32) lbl_80386974) {
        goto block_41;
    }
    M2C_FIELD(var_r30, u32 *, 0x14) = (u32) lbl_80386974;
    temp_f31 = M2C_FIELD(var_r30, f32 *, 4);
    M2C_FIELD(var_r30, f32 *, 0xC) = (f32) ((f32) (lbl_80386974 % fn_801EFB1C(temp_f31)) / temp_f31);
    if (!(M2C_FIELD(var_r30, f32 *, 4) < lbl_8038ACC8)) {
        goto block_39;
    }
    M2C_FIELD(var_r30, f32 *, 0xC) = (f32) (lbl_8038ACCC + M2C_FIELD(var_r30, f32 *, 0xC));
block_39:
    var_r4 = lbl_80386974;
    M2C_FIELD(var_r30, f32 *, 0x10) = (f32) ((f32) (lbl_80386974 % fn_801EFB1C(__fabsf(M2C_FIELD(var_r30, f32 *, 8)))) / M2C_FIELD(var_r30, f32 *, 8));
    if (!(M2C_FIELD(var_r30, f32 *, 8) < lbl_8038ACC8)) {
        goto block_41;
    }
    M2C_FIELD(var_r30, f32 *, 0x10) = (f32) (lbl_8038ACCC + M2C_FIELD(var_r30, f32 *, 0x10));
block_41:
    PSMTXTrans(arg0 + 0x2C, M2C_FIELD(var_r30, f32 *, 0xC), M2C_FIELD(var_r30, f32 *, 0x10), lbl_8038ACC8);
    goto block_43;
block_42:
    var_r0 = 0U;
    goto block_44;
block_43:
    var_r0 = 1U;
block_44:
    if (var_r0 == 0U) {
        goto block_46;
    }
    fn_80187990(arg0 + 0x2C, M2C_FIELD(arg0, s32 *, 0x24) + 0x40, 0U);
    ((volatile s32 *)((u8 *)arg0 + 0x94))[M2C_FIELD(arg0, u32 *, 0)] = 0x3C;
    fn_80182218(M2C_FIELD(arg0, u32 *, 0), 1U, M2C_FIELD(M2C_FIELD(arg0, void **, 0x88), u8 *, 0x19) + 4, 0U, M2C_FIELD(arg0, s32 *, 0x24) + 0x40);
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 3);
    goto block_47;
block_46:
    PSMTXTrans(arg0 + 0x2C, (f32)(lbl_8038696C - (lbl_8038696C / 300) * 300) / lbl_8038AD10, lbl_8038696C, lbl_8038ACC8);
    fn_80187990(arg0 + 0x2C, M2C_FIELD(arg0, s32 *, 0x24) + 0x40, 0U);
    ((volatile s32 *)((u8 *)arg0 + 0x94))[M2C_FIELD(arg0, u32 *, 0)] = 0x3C;
    fn_80182218(M2C_FIELD(arg0, u32 *, 0), 1U, M2C_FIELD(M2C_FIELD(arg0, void **, 0x88), u8 *, 0x19) + 4, 0U, M2C_FIELD(arg0, s32 *, 0x24) + 0x40);
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 3);
block_47:
    M2C_FIELD(arg0, u32 *, 0) = (u32) (M2C_FIELD(arg0, u32 *, 0) + 1);
    M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) + 1);
    temp_r3 = M2C_FIELD(arg0, u32 *, 0x74);
    M2C_FIELD(arg0, u32 *, 0x74) = (u32) (temp_r3 + 1);
    return temp_r3;
}