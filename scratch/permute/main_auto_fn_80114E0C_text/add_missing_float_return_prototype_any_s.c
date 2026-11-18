#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern void *lbl_80386424;
extern s32 lbl_80386428;
extern const f32 lbl_8038A570;

u32 fn_80114E0C(u32 arg0) {
    u8 sp_frame[128] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(u8 *)(sp_frame - 0x10))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp84 (*(f32 *)(sp_frame + 0x64))
#define arg_sp8C (*(s32 *)(sp_frame + 0x6C))
#define arg_sp90 (*(f32 *)(sp_frame + 0x70))

    s16 temp_r0_2;
    s16 temp_r0_5;
    s16 temp_r0_6;
    s16 temp_r3_4;
    s32 var_r29;
    s32 var_r30_2;
    s32 var_r31;
    u16 temp_r0_4;
    u16 temp_r4_2;
    u32 *temp_r4;
    u32 temp_r28;
    u32 var_r27_2;
    u32 var_r3;
    u8 temp_r0;
    u8 temp_r0_3;
    u8 temp_r3_5;
    u8 *temp_r3;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    u8 *temp_r4_3;
    u8 *temp_r4_4;
    u8 *temp_r4_5;
    u8 *var_r27;
    u8 *var_r30;

    var_r3 = arg0;
    temp_r28 = var_r3;
    var_r27 = lbl_80386424;
    if (temp_r28 == 0) {
        goto block_67;
    }
    if (var_r27 == NULL) {
        goto block_67;
    }
    if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 0x100)) {
        goto block_4;
    }
    return (u32) &lbl_802A2B60;
block_4:
    fn_80106FBC(&arg_sp20);
    temp_r3 = (unsigned char *) (temp_r28 + 0x2B0);
    M2C_FIELD(temp_r28, f32 *, 0x2B0) = (f32) (arg_sp20 - M2C_FIELD(temp_r28, f32 *, 0x2A0));
    M2C_FIELD(temp_r28, f32 *, 0x2B4) = (f32) (arg_sp24 - M2C_FIELD(temp_r28, f32 *, 0x2A4));
    M2C_FIELD(temp_r28, f32 *, 0x2B8) = (f32) (arg_sp28 - M2C_FIELD(temp_r28, f32 *, 0x2A8));
    fn_8015E904(temp_r3, temp_r3);
    temp_r3_2 = (unsigned char *) (temp_r28 + 0x2B0);
    fn_8015E8DC(temp_r3_2, temp_r3_2);
    M2C_FIELD(temp_r28, f32 *, 0x2A0) = arg_sp20;
    M2C_FIELD(temp_r28, f32 *, 0x2A4) = arg_sp24;
    M2C_FIELD(temp_r28, f32 *, 0x2A8) = arg_sp28;
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E) != 0x15) {
        goto block_14;
    }
    if (!(((f32) arg_sp8C + arg_sp90) >= lbl_8038A570)) {
        goto block_14;
    }
    var_r30 = lbl_80386424;
    var_r31 = 0;
    goto loop_13;
block_7:
    if (!(M2C_FIELD(var_r30, u16 *, 0) & 0x8000)) {
        goto block_12;
    }
    temp_r4 = M2C_FIELD(var_r30, u32 **, 4);
    if (temp_r4 == NULL) {
        goto block_12;
    }
    if ((u32) *temp_r4 != (u32) M2C_FIELD(var_r30, u32 *, 8)) {
        goto block_11;
    }
    fn_8003CE84((u32) &lbl_802B2900);
    fn_8003CFD0((u32) &lbl_802B2900, (u32) M2C_FIELD(var_r30, u32 **, 4));
block_11:
    M2C_FIELD(var_r30, u16 *, 0) = (u16) (M2C_FIELD(var_r30, u16 *, 0) | 0x2000);
block_12:
    var_r31 += 1;
    var_r30 += 0x40;
loop_13:
    if (var_r31 < (s32) lbl_80386428) {
        goto block_7;
    }
block_14:
    var_r3 = 0;
    var_r30_2 = 0;
    M2C_FIELD(temp_r28, s16 *, 0x3A) = 0;
    M2C_FIELD(temp_r28, s16 *, 0x38) = 0;
    arg_sp10 = 0U;
    M2C_FIELD(temp_r28, s16 *, 0x4A) = (s16) (s8) M2C_FIELD(temp_r28, u8 *, 0x4C);
    M2C_FIELD(temp_r28, u8 *, 0x4C) = 0U;
    M2C_FIELD(temp_r28, u8 *, 0x290) = (u8) M2C_FIELD(temp_r28, u8 *, 0x4D);
    M2C_FIELD(temp_r28, u8 *, 0x4D) = 0U;
    goto loop_61;
block_15:
    if (!(M2C_FIELD(var_r27, u16 *, 0) & 0x8000)) {
        goto block_60;
    }
    M2C_FIELD(temp_r28, s16 *, 0x38) = (s16) (M2C_FIELD(temp_r28, s16 *, 0x38) + 1);
    var_r3 = (u32) M2C_FIELD(var_r27, s16 *, 0xE);
    if ((s16) var_r3 == 0) {
        goto block_18;
    }
    if ((s32) var_r3 != (s16) M2C_FIELD(temp_r28, s16 *, 0x3C)) {
        goto block_60;
    }
block_18:
    temp_r4_2 = M2C_FIELD(var_r27, u16 *, 0);
    if (temp_r4_2 & 0x2000) {
        goto block_60;
    }
    if (!(temp_r4_2 & 0x4000)) {
        goto block_48;
    }
    if ((u32) M2C_FIELD(M2C_FIELD(var_r27, void **, 4), u32 *, 0) == (u32) M2C_FIELD(var_r27, u32 *, 8)) {
        goto block_22;
    }
    var_r3 = 0;
    M2C_FIELD(var_r27, u16 *, 0) = (u16) (temp_r4_2 | 0x2000);
    M2C_FIELD(var_r27, void **, 4) = NULL;
    M2C_FIELD(var_r27, u32 *, 8) = -1U;
    goto block_60;
block_22:
    M2C_FIELD(temp_r28, s16 *, 0x3A) = (s16) (M2C_FIELD(temp_r28, s16 *, 0x3A) + 1);
    temp_r3_3 = M2C_FIELD(var_r27, void **, 4);
    temp_r0 = M2C_FIELD(temp_r3_3, u8 *, 0xFE);
    if ((s8) temp_r0 == 2) {
        goto block_31;
    }
    if ((s8) temp_r0 >= 2) {
        goto block_41;
    }
    if ((s8) temp_r0 == 0) {
        goto block_27;
    }
    goto block_41;
block_27:
    temp_r0_2 = M2C_FIELD(var_r27, s16 *, 0x38);
    if (arg_sp8C > temp_r0_2) {
        goto block_30;
    }
    if (arg_sp8C != temp_r0_2) {
        goto block_41;
    }
    if (!(arg_sp90 >= M2C_FIELD(var_r27, f32 *, 0x34))) {
        goto block_41;
    }
block_30:
    M2C_FIELD(temp_r3_3, u8 *, 0xFE) = 1U;
    goto block_41;
block_31:
    if (M2C_FIELD(var_r27, u16 *, 0) & 0xF) {
        goto block_33;
    }
    M2C_FIELD(temp_r28, s16 *, 0x4A) = (s16) (M2C_FIELD(temp_r28, s16 *, 0x4A) + 1);
block_33:
    temp_r3_4 = M2C_FIELD(var_r27, s16 *, 0xC);
    if (temp_r3_4 == 0) {
        goto block_40;
    }
    temp_r4_3 = (unsigned char *) (temp_r28 + (temp_r3_4 * 2));
    temp_r3_5 = M2C_FIELD(temp_r4_3, u8 *, 0x60);
    if ((s8) temp_r3_5 < 0) {
        goto block_40;
    }
    M2C_FIELD(temp_r4_3, u8 *, 0x60) = (u8) (temp_r3_5 + 1);
    if ((s8) M2C_FIELD(temp_r4_3, u8 *, 0x60) != (s8) M2C_FIELD(temp_r4_3, u8 *, 0x61)) {
        goto block_40;
    }
    M2C_FIELD(temp_r4_3, u8 *, 0x60) = -2U;
    temp_r0_3 = M2C_FIELD(temp_r28, u8 *, 0x290);
    if ((s8) temp_r0_3 >= 4) {
        goto block_40;
    }
    temp_r4_4 = M2C_FIELD(var_r27, void **, 4);
    if ((u8) M2C_FIELD(temp_r4_4, u8 *, 4) != 4) {
        goto block_39;
    }
    M2C_FIELD(temp_r28 + (((s8) temp_r0_3 * 0xC) + 0x260), M2C_UNK *, 0) = M2C_FIELD(temp_r4_4, f32 *, 0x80);
    M2C_FIELD(temp_r28 + (((s8) M2C_FIELD(temp_r28, u8 ***, 0x290) * 0xC) + 0x264), M2C_UNK *, 0) = (int) (M2C_FIELD(temp_r4_4, u8 ***, 0x84));
    M2C_FIELD(temp_r28 + (((s8) M2C_FIELD(temp_r28, u8 ***, 0x290) * 0xC) + 0x268), M2C_UNK *, 0) = (int) (M2C_FIELD(temp_r4_4, u8 ***, 0x88));
block_39:
    M2C_FIELD(temp_r28, u8 *, 0x290) = (u8) (M2C_FIELD(temp_r28, u8 *, 0x290) + 1);
block_40:
    M2C_FIELD(var_r27, s32 *, 0x3C) = 1;
    M2C_FIELD(M2C_FIELD(var_r27, void **, 4), u8 *, 0xFE) = 1U;
block_41:
    var_r3 = (u32) M2C_FIELD(var_r27, u16 *, 0);
    if (!(var_r3 & 0x1000)) {
        goto block_60;
    }
    if ((s32) (arg_sp8C - M2C_FIELD(var_r27, s16 *, 0x2C)) <= 4) {
        goto block_60;
    }
    if (!(var_r3 & 0x8000)) {
        goto block_60;
    }
    temp_r4_5 = M2C_FIELD(var_r27, void **, 4);
    if (temp_r4_5 == NULL) {
        goto block_60;
    }
    var_r3 = M2C_FIELD(temp_r4_5, u32 *, 0);
    if (var_r3 != (u32) M2C_FIELD(var_r27, u32 *, 8)) {
        goto block_47;
    }
    fn_8003CE84((u32) &lbl_802B2900);
    var_r3 = fn_8003CFD0((u32) &lbl_802B2900, (u32) M2C_FIELD(var_r27, void **, 4));
block_47:
    M2C_FIELD(var_r27, u16 *, 0) = (u16) (M2C_FIELD(var_r27, u16 *, 0) | 0x2000);
    goto block_60;
block_48:
    if ((s8) M2C_FIELD(temp_r28, u8 *, 0x2C8) == 0) {
        goto block_50;
    }
    if (temp_r4_2 & 0xC) {
        goto block_60;
    }
block_50:
    if ((s8) arg_sp10 > 4) {
        goto block_60;
    }
    temp_r0_4 = M2C_FIELD(var_r27, u16 *, 2);
    if (temp_r0_4 == 0x1C) {
        goto block_55;
    }
    if (temp_r0_4 == 0x20) {
        goto block_55;
    }
    var_r3 = (u32) M2C_FIELD(var_r27, s16 *, 0x2C);
    if ((s32) var_r3 > (s32) (arg_sp8C + 4)) {
        goto block_60;
    }
    if ((s32) (arg_sp8C - var_r3) > 4) {
        goto block_60;
    }
block_55:
    if (!(temp_r4_2 & 0x800)) {
        goto block_59;
    }
    temp_r0_5 = M2C_FIELD(var_r27, s16 *, 0x38);
    if (temp_r0_5 > arg_sp8C) {
        goto block_60;
    }
    if (temp_r0_5 != arg_sp8C) {
        goto block_59;
    }
    if (M2C_FIELD(var_r27, f32 *, 0x34) > arg_sp90) {
        goto block_60;
    }
block_59:
    fn_80115634((s32) temp_r28, (s32) var_r27);
    var_r3 = (u32) arg_sp10;
    arg_sp10 = var_r3 + 1;
block_60:
    var_r30_2 += 1;
    var_r27 += 0x40;
loop_61:
    if (var_r30_2 < (s32) lbl_80386428) {
        goto block_15;
    }
    temp_r0_6 = M2C_FIELD(temp_r28, s16 *, 0x4A);
    if (temp_r0_6 < 5) {
        goto block_64;
    }
    fn_8010E1E4(temp_r28 + 0x50, temp_r0_6 * 2, 0U);
    /* add `extern f32 fn_8001DC88(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r3 = fn_8001DC88(M2C_FIELD(temp_r28, s16 *, 0x4A) * 2);
block_64:
    var_r29 = 0;
    var_r27_2 = temp_r28;
    M2C_FIELD(temp_r28, s32 *, 0x5C) = 0;
    goto loop_66;
block_65:
    fn_8010E1E4(var_r27_2 + 0x260, 0xAU, 1U);
    var_r3 = fn_8001DC88(0xA);
    var_r27_2 += 0xC;
    var_r29 += 1;
loop_66:
    if (var_r29 < (s8) M2C_FIELD(temp_r28, u8 *, 0x290)) {
        goto block_65;
    }
block_67:
    return var_r3;
}
