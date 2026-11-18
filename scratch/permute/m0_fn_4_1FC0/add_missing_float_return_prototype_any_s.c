#include "types.h"

extern s32 fn_4_30D4();                                    /* extern */
extern M2C_UNK fn_4_30F8();                      /* extern */
extern M2C_UNK fn_4_34C8();           /* extern */
extern M2C_UNK fn_4_35D8();           /* extern */
extern M2C_UNK fn_4_36E8();           /* extern */
__declspec(section ".data") extern const f32 lbl_4_rodata_118;
__declspec(section ".data") extern f32 lbl_4_rodata_11C;
extern M2C_UNK lbl_802A2B50;
extern M2C_UNK lbl_802A6500;
extern M2C_UNK lbl_802A6580;
extern f32 lbl_80385B08;

void fn_4_1FC0(void *arg0) {
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s32 *)(sp_frame - 0x10))
#define arg_sp14 (*(s32 *)(sp_frame - 0xC))
#define arg_sp18 (*(s32 *)(sp_frame - 0x8))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x10))
#define arg_sp40 (*(M2C_UNK *)(sp_frame + 0x20))
#define arg_sp50 (*(M2C_UNK *)(sp_frame + 0x30))

    M2C_UNK *var_r4;
    s16 temp_r30;
    s32 temp_cr0_gt;
    s32 temp_r28;
    s32 temp_r29;
    s32 temp_r29_2;
    s32 temp_r3;
    s32 temp_r3_11;
    s32 temp_r3_12;
    s32 temp_r3_13;
    s32 temp_r3_14;
    s32 var_ctr;
    s32 var_r4_2;
    s32 var_r4_3;
    s32 var_r4_4;
    u16 temp_r0;
    u16 var_r29;
    u8 temp_r3_2;
    u8 temp_r3_3;
    u8 temp_r3_4;
    u8 temp_r3_5;
    u8 temp_r3_6;
    u8 temp_r3_7;
    u8 temp_r3_8;
    u8 temp_r3_9;
    u8 *temp_r3_10;
    u8 *temp_r4;
    u8 *temp_r4_2;
    u8 *temp_r4_3;
    u8 *temp_r4_4;
    u8 *temp_r4_5;
    u8 *temp_r4_6;
    u8 *var_r28;

    temp_r3 = M2C_FIELD(arg0, s32 *, 0x34);
    if (temp_r3 >= 5) {
        goto block_2;
    }
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (temp_r3 + 1);
    return;
block_2:
    M2C_FIELD(arg0, f32 *, 0x4C) = (f32) (M2C_FIELD(arg0, f32 *, 0x4C) - lbl_80385B08);
    if (!(M2C_FIELD(arg0, f32 *, 0x4C) < lbl_4_rodata_118)) {
        goto block_22;
    }
    var_r4 = &lbl_802A6500;
    var_ctr = 0x10;
loop_4:
    temp_r3_2 = M2C_FIELD(var_r4, u8 *, 0);
    if ((s8) temp_r3_2 <= 0) {
        goto block_6;
    }
    M2C_FIELD(var_r4, u8 *, 0) = (u8) (temp_r3_2 - 1);
block_6:
    temp_r3_3 = M2C_FIELD(var_r4, u8 *, 1);
    temp_r4 = (unsigned char *) (var_r4 + 1);
    if ((s8) temp_r3_3 <= 0) {
        goto block_8;
    }
    M2C_FIELD(var_r4, u8 *, 1) = (u8) (temp_r3_3 - 1);
block_8:
    temp_r3_4 = M2C_FIELD(temp_r4, u8 *, 1);
    temp_r4_2 = temp_r4 + 1;
    if ((s8) temp_r3_4 <= 0) {
        goto block_10;
    }
    M2C_FIELD(temp_r4, u8 *, 1) = (u8) (temp_r3_4 - 1);
block_10:
    temp_r3_5 = M2C_FIELD(temp_r4_2, u8 *, 1);
    temp_r4_3 = temp_r4_2 + 1;
    if ((s8) temp_r3_5 <= 0) {
        goto block_12;
    }
    M2C_FIELD(temp_r4_2, u8 *, 1) = (u8) (temp_r3_5 - 1);
block_12:
    temp_r3_6 = M2C_FIELD(temp_r4_3, u8 *, 1);
    temp_r4_4 = temp_r4_3 + 1;
    if ((s8) temp_r3_6 <= 0) {
        goto block_14;
    }
    M2C_FIELD(temp_r4_3, u8 *, 1) = (u8) (temp_r3_6 - 1);
block_14:
    temp_r3_7 = M2C_FIELD(temp_r4_4, u8 *, 1);
    temp_r4_5 = temp_r4_4 + 1;
    if ((s8) temp_r3_7 <= 0) {
        goto block_16;
    }
    M2C_FIELD(temp_r4_4, u8 *, 1) = (u8) (temp_r3_7 - 1);
block_16:
    temp_r3_8 = M2C_FIELD(temp_r4_5, u8 *, 1);
    temp_r4_6 = temp_r4_5 + 1;
    if ((s8) temp_r3_8 <= 0) {
        goto block_18;
    }
    M2C_FIELD(temp_r4_5, u8 *, 1) = (u8) (temp_r3_8 - 1);
block_18:
    temp_r3_9 = M2C_FIELD(temp_r4_6, u8 *, 1);
    if ((s8) temp_r3_9 <= 0) {
        goto block_20;
    }
    M2C_FIELD(temp_r4_6, u8 *, 1) = (u8) (temp_r3_9 - 1);
block_20:
    var_r4 = (int *) (temp_r4_6 + 1 + 1);
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_4;
    }
    M2C_FIELD(arg0, f32 *, 0x4C) = (f32) lbl_4_rodata_11C;
block_22:
    var_r29 = M2C_FIELD(arg0, u16 *, 8);
    var_r28 = arg0;
    M2C_FIELD(arg0, s16 *, 0x48) = 0;
    M2C_FIELD(arg0, s16 *, 0x42) = 0;
    M2C_FIELD(arg0, s16 *, 0x3C) = 0;
    goto loop_31;
block_23:
    var_r28 = M2C_FIELD(var_r28, void **, 0x18);
    if (var_r28 == NULL) {
        goto block_32;
    }
    temp_r3_10 = (unsigned char *) (fn_80022BD4(var_r28));
    if (temp_r3_10 == NULL) {
        goto loop_31;
    }
    temp_r0 = M2C_FIELD(temp_r3_10, u16 *, 0x168);
    if ((temp_r0 >= 0xBU) != 0) {
        goto block_27;
    }
    M2C_FIELD(arg0, s16 *, 0x3C) = (s16) (M2C_FIELD(arg0, s16 *, 0x3C) + 1);
    goto loop_31;
block_27:
    if (temp_r0 >= 0x11U) {
        goto block_29;
    }
    M2C_FIELD(arg0, s16 *, 0x42) = (s16) (M2C_FIELD(arg0, s16 *, 0x42) + 1);
    goto loop_31;
block_29:
    if (temp_r0 >= 0x17U) {
        goto loop_31;
    }
    M2C_FIELD(arg0, s16 *, 0x48) = (s16) (M2C_FIELD(arg0, s16 *, 0x48) + 1);
loop_31:
    temp_cr0_gt = (s32) var_r29 > 0;
    var_r29 -= 1;
    if (temp_cr0_gt != 0) {
        goto block_23;
    }
block_32:
    if ((s16) M2C_FIELD(arg0, s16 *, 0x3C) >= (s16) M2C_FIELD(arg0, s16 *, 0x3A)) {
        goto block_52;
    }
    temp_r3_11 = fn_800203E4(M2C_FIELD(arg0, s16 *, 0x38) - 1);
    if ((s8) *(&lbl_802A6500 + temp_r3_11) != 0) {
        goto block_52;
    }
    fn_4_36E8(&arg_sp50, &arg_sp18, temp_r3_11);
    var_r4_2 = arg_sp18;
    if (var_r4_2 < 0) {
        goto block_36;
    }
    if (var_r4_2 <= 0x20) {
        goto block_37;
    }
block_36:
    var_r4_2 = 0;
    goto block_49;
block_37:
    if (var_r4_2 >= 0x1D) {
        goto block_39;
    }
    goto block_49;
block_39:
    if (var_r4_2 == 0x1F) {
        goto block_47;
    }
    if (var_r4_2 >= 0x1F) {
        goto block_48;
    }
    if (var_r4_2 == 0x1D) {
        goto block_45;
    }
    if (var_r4_2 >= 0x1D) {
        goto block_46;
    }
    goto block_48;
block_45:
    /* add `extern f32 fn_80020344(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r4_2 = fn_80020344(0, 5);
    goto block_49;
block_46:
    var_r4_2 = fn_80020344(6, 0xA);
    goto block_49;
block_47:
    var_r4_2 = fn_80020344(0xB, 0x10);
    goto block_49;
block_48:
    var_r4_2 = fn_80020344(0x11, 0x16);
block_49:
    arg_sp18 = var_r4_2;
    if ((s8) *(&lbl_802A6580 + var_r4_2) == 0) {
        goto block_52;
    }
    fn_80022E3C((s32) &arg_sp50, (s32) (var_r4_2 & 0xFF), temp_r3_11);
    if ((u32) ((s32)0) != 0U) {
        goto block_52;
    }
    *(&lbl_802A6500 + temp_r3_11) = -1;
block_52:
    temp_r30 = M2C_FIELD(arg0, s16 *, 0x38);
    if ((s16) M2C_FIELD(arg0, s16 *, 0x42) >= (s16) M2C_FIELD(arg0, s16 *, 0x40)) {
        goto block_72;
    }
    temp_r3_12 = fn_800203E4(M2C_FIELD(arg0, s16 *, 0x3E) - 1);
    temp_r29 = temp_r3_12 + temp_r30;
    if ((s8) *(&lbl_802A6500 + temp_r29) != 0) {
        goto block_72;
    }
    fn_4_35D8(&arg_sp40, &arg_sp14, temp_r3_12);
    var_r4_3 = arg_sp14;
    if (var_r4_3 < 0) {
        goto block_56;
    }
    if (var_r4_3 <= 0x20) {
        goto block_57;
    }
block_56:
    var_r4_3 = 0;
    goto block_69;
block_57:
    if (var_r4_3 >= 0x1D) {
        goto block_59;
    }
    goto block_69;
block_59:
    if (var_r4_3 == 0x1F) {
        goto block_67;
    }
    if (var_r4_3 >= 0x1F) {
        goto block_68;
    }
    if (var_r4_3 == 0x1D) {
        goto block_65;
    }
    if (var_r4_3 >= 0x1D) {
        goto block_66;
    }
    goto block_68;
block_65:
    var_r4_3 = fn_80020344(0, 5);
    goto block_69;
block_66:
    var_r4_3 = fn_80020344(6, 0xA);
    goto block_69;
block_67:
    var_r4_3 = fn_80020344(0xB, 0x10);
    goto block_69;
block_68:
    var_r4_3 = fn_80020344(0x11, 0x16);
block_69:
    arg_sp14 = var_r4_3;
    if ((s8) *(&lbl_802A6580 + var_r4_3) == 0) {
        goto block_72;
    }
    fn_80022E3C((s32) &arg_sp40, (s32) (var_r4_3 & 0xFF), temp_r29);
    if ((u32) ((s32)0) == 0U) {
        goto block_72;
    }
    *(&lbl_802A6500 + temp_r29) = -1;
block_72:
    temp_r28 = temp_r30 + M2C_FIELD(arg0, s16 *, 0x3E);
    if ((s16) M2C_FIELD(arg0, s16 *, 0x48) >= (s16) M2C_FIELD(arg0, s16 *, 0x46)) {
        goto block_92;
    }
    temp_r3_13 = fn_800203E4(M2C_FIELD(arg0, s16 *, 0x44) - 1);
    temp_r29_2 = temp_r3_13 + temp_r28;
    if ((s8) *(&lbl_802A6500 + temp_r29_2) != 0) {
        goto block_92;
    }
    fn_4_34C8(&arg_sp30, &arg_sp10, temp_r3_13);
    var_r4_4 = arg_sp10;
    if (var_r4_4 < 0) {
        goto block_76;
    }
    if (var_r4_4 <= 0x20) {
        goto block_77;
    }
block_76:
    var_r4_4 = 0;
    goto block_89;
block_77:
    if ((var_r4_4 >= 0x1D) != 0) {
        goto block_79;
    }
    goto block_89;
block_79:
    if (var_r4_4 == 0x1F) {
        goto block_87;
    }
    if (var_r4_4 >= 0x1F) {
        goto block_88;
    }
    if (var_r4_4 == 0x1D) {
        goto block_85;
    }
    if (var_r4_4 >= 0x1D) {
        goto block_86;
    }
    goto block_88;
block_85:
    var_r4_4 = fn_80020344(0, 5);
    goto block_89;
block_86:
    var_r4_4 = fn_80020344(6, 0xA);
    goto block_89;
block_87:
    var_r4_4 = fn_80020344(0xB, 0x10);
    goto block_89;
block_88:
    var_r4_4 = fn_80020344(0x11, 0x16);
block_89:
    arg_sp10 = var_r4_4;
    if ((s8) *(&lbl_802A6580 + var_r4_4) == 0) {
        goto block_92;
    }
    fn_80022E3C((s32) &arg_sp30, (s32) (u8) var_r4_4, temp_r29_2);
    if ((u32) ((s32)0) == 0U) {
        goto block_92;
    }
    *(&lbl_802A6500 + temp_r29_2) = -1;
block_92:
    if ((s8) M2C_FIELD(arg0, u8 *, 0x4A) == 0) {
        goto block_97;
    }
    temp_r3_14 = fn_4_30D4();
    if (temp_r3_14 < 1) {
        goto block_95;
    }
    fn_4_30F8(&arg_sp20, fn_800203E4(temp_r3_14 - 1));
    goto block_96;
block_95:
    arg_sp20 = M2C_FIELD(&lbl_802A2B50, f32 *, 0);
    arg_sp24 = M2C_FIELD(&lbl_802A2B50, f32 *, 4);
    arg_sp28 = M2C_FIELD(&lbl_802A2B50, f32 *, 8);
block_96:
    fn_80022E3C((s32) &arg_sp20, 0x1D, -1);
    M2C_FIELD(arg0, u8 *, 0x4A) = 0U;
block_97:
    return;
}
