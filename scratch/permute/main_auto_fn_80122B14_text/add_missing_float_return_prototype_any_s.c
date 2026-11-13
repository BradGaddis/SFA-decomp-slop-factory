#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern f32 lbl_80385AA8;
extern f32 lbl_80385B08;
extern const f32 lbl_8038A80C;
extern const f32 lbl_8038A838;
extern f64 lbl_8038A840;
extern f64 lbl_8038A848;

u32 fn_80122B14(u32 arg0) {
    u8 sp_frame[160] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(s32 *)(sp_frame - 0xC))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp50 (*(f32 *)(sp_frame + 0x30))
#define arg_sp54 (*(f32 *)(sp_frame + 0x34))
#define arg_sp58 (*(f32 *)(sp_frame + 0x38))
#define arg_sp60 (*(M2C_UNK *)(sp_frame + 0x40))
#define arg_sp70 (*(f32 *)(sp_frame + 0x50))
#define arg_sp74 (*(f32 *)(sp_frame + 0x54))
#define arg_sp78 (*(f32 *)(sp_frame + 0x58))

    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 var_f2;
    f64 temp_f1_2;
    f64 temp_f1_3;
    f64 temp_f1_4;
    s32 temp_cr0_eq;
    s32 temp_r3_7;
    s32 var_r0;
    s32 var_r0_2;
    u16 temp_r3;
    u16 temp_r3_2;
    u8 temp_r30;
    u8 temp_r4;
    u8 *temp_r3_3;
    u8 *temp_r3_4;
    u8 *temp_r3_5;
    u8 *temp_r3_6;
    u8 *temp_r3_8;

    temp_f2 = M2C_FIELD(arg0, f32 *, 0xE8);
    if (lbl_8038A80C == temp_f2) {
        goto block_3;
    }
    M2C_FIELD(arg0, f32 *, 0xE8) = (f32) -((lbl_8038A838 * lbl_80385B08) - temp_f2);
    if (!(M2C_FIELD(arg0, f32 *, 0xE8) < lbl_8038A80C)) {
        goto block_3;
    }
    M2C_FIELD(arg0, f32 *, 0xE8) = (f32) lbl_8038A80C;
block_3:
    temp_r3 = M2C_FIELD(arg0, u16 *, 0x100);
    if (!(temp_r3 & 0x4000)) {
        goto block_5;
    }
    M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) & 0xFFFFFFFD);
    goto block_9;
block_5:
    if (!(temp_r3 & 0x100)) {
        goto block_8;
    }
    if (!(temp_r3 & 0x1000)) {
        goto block_8;
    }
    M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) | 2);
    goto block_9;
block_8:
    M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) & 0xFFFFFFFD);
block_9:
    temp_r4 = M2C_FIELD(arg0, u8 *, 0x174);
    if (temp_r4 == 0) {
        goto block_51;
    }
    if (temp_r4 == 3) {
        goto block_51;
    }
    if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 0x10) {
        goto block_51;
    }
    if (temp_r4 != 2) {
        goto block_14;
    }
    fn_80106FBC(&arg_sp70);
block_14:
    if ((s32) M2C_FIELD(arg0, u8 *, 0xFE) != 1) {
        goto block_48;
    }
    temp_r3_2 = M2C_FIELD(arg0, u16 *, 0x100);
    if (!(temp_r3_2 & 0x800)) {
        goto block_19;
    }
    if (!(temp_r3_2 & 0x100)) {
        goto block_18;
    }
    fn_8015E8DC(&arg_sp60, arg0 + 0x110, ((s32)0));
    temp_r3_3 = (unsigned char *) (arg0 + 0x80);
    fn_8015E874(temp_r3_3, temp_r3_3, &arg_sp60);
    goto block_51;
block_18:
    M2C_FIELD(arg0, u16 *, 0x100) = (u16) (temp_r3_2 | 0x4000);
    return 0U;
block_19:
    temp_r30 = M2C_FIELD(arg0, u8 *, 0x175);
    arg_sp14 = (s32) M2C_FIELD(arg0, u8 *, 0x177);
    /* add `extern f32 fn_800F9FC0(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_cr0_eq = fn_800F9FC0((u32) temp_r30, (u32) &arg_sp14, arg0 + 0x178, 2U, 1U, M2C_FIELD(arg0, f32 *, 0x180), ((s32)0), ((s32)0), ((s32)0), ((s32)0)) == 1;
    M2C_FIELD(arg0, u8 *, 0x177) = (u8) arg_sp14;
    if (temp_cr0_eq == 0) {
        goto block_21;
    }
    var_r0 = -1;
    goto block_22;
block_21:
    temp_r3_4 = (unsigned char *) (fn_80108CD8((s32) temp_r30, (s32) M2C_FIELD(arg0, u8 *, 0x177)));
    fn_800FA944(&arg_sp50, temp_r3_4, temp_r3_4 + 0xC, temp_r3_4 + 0x18, temp_r3_4 + 0x24, ((s32)0));
    var_r0 = 0;
block_22:
    if (var_r0 >= 0) {
        goto block_24;
    }
    temp_r3_5 = (unsigned char *) (arg0 + 0x80);
    M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) | 0x800);
    fn_8015E874(temp_r3_5, temp_r3_5, arg0 + 0x110);
    goto block_51;
block_24:
    arg_sp40 = arg_sp50;
    arg_sp44 = arg_sp54;
    arg_sp48 = arg_sp58;
    fn_800131C4(&arg_sp40, &arg_sp40, arg0 + 0x120);
    arg_sp50 = arg_sp40;
    arg_sp54 = arg_sp44;
    arg_sp58 = arg_sp48;
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x150) + arg_sp40);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x154) + arg_sp54);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x158) + arg_sp58);
    if (lbl_8038A80C == M2C_FIELD(arg0, f32 *, 0x180)) {
        goto block_46;
    }
    if (M2C_FIELD(arg0, f32 *, 0x1D4) == lbl_8038A80C) {
        goto block_27;
    }
    arg_sp30 = arg_sp50 - M2C_FIELD(arg0, f32 *, 0x15C);
    arg_sp34 = arg_sp54 - M2C_FIELD(arg0, f32 *, 0x160);
    arg_sp38 = arg_sp58 - M2C_FIELD(arg0, f32 *, 0x164);
    fn_8015E904(&arg_sp30, &arg_sp30);
    temp_f3 = M2C_FIELD(arg0, f32 *, 0x110);
    M2C_FIELD(arg0, f32 *, 0x110) = (f32) (((arg_sp30 - temp_f3) * (M2C_FIELD(arg0, f32 *, 0x1D4) * lbl_80385B08)) + temp_f3);
    temp_f3_2 = M2C_FIELD(arg0, f32 *, 0x114);
    M2C_FIELD(arg0, f32 *, 0x114) = (f32) (((arg_sp34 - temp_f3_2) * (M2C_FIELD(arg0, f32 *, 0x1D4) * lbl_80385B08)) + temp_f3_2);
    temp_f3_3 = M2C_FIELD(arg0, f32 *, 0x118);
    M2C_FIELD(arg0, f32 *, 0x118) = (f32) (((arg_sp38 - temp_f3_3) * (M2C_FIELD(arg0, f32 *, 0x1D4) * lbl_80385B08)) + temp_f3_3);
    goto block_28;
block_27:
    M2C_FIELD(arg0, f32 *, 0x110) = (f32) (arg_sp50 - M2C_FIELD(arg0, f32 *, 0x15C));
    M2C_FIELD(arg0, f32 *, 0x114) = (f32) (arg_sp54 - M2C_FIELD(arg0, f32 *, 0x160));
    M2C_FIELD(arg0, f32 *, 0x118) = (f32) (arg_sp58 - M2C_FIELD(arg0, f32 *, 0x164));
block_28:
    temp_r3_6 = (unsigned char *) (arg0 + 0x110);
    M2C_FIELD(arg0, f32 *, 0x15C) = arg_sp50;
    M2C_FIELD(arg0, f32 *, 0x160) = arg_sp54;
    M2C_FIELD(arg0, f32 *, 0x164) = arg_sp58;
    fn_8015E904(temp_r3_6, temp_r3_6);
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x110);
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x118);
    var_f2 = (temp_f0 * temp_f0) + (temp_f1 * temp_f1);
    if (!(var_f2 > lbl_8038A80C)) {
        goto block_30;
    }
    temp_f1_2 = __frsqrte(var_f2);
    temp_f1_3 = lbl_8038A840 * temp_f1_2 * -(((f64) var_f2 * (temp_f1_2 * temp_f1_2)) - lbl_8038A848);
    temp_f1_4 = lbl_8038A840 * temp_f1_3 * -(((f64) var_f2 * (temp_f1_3 * temp_f1_3)) - lbl_8038A848);
    var_f2 = (f32) ((f64) var_f2 * (lbl_8038A840 * temp_f1_4 * -(((f64) var_f2 * (temp_f1_4 * temp_f1_4)) - lbl_8038A848)));
    goto block_45;
block_30:
    if (!(var_f2 < lbl_8038A80C)) {
        goto block_32;
    }
    var_f2 = lbl_80385AA8;
    goto block_45;
block_32:
    arg_sp10 = var_f2;
    temp_r3_7 = (*( s32 *)(void *)&(arg_sp10)) & 0x7F800000;
    if (temp_r3_7 == 0x7F800000) {
        goto block_36;
    }
    if (temp_r3_7 >= 0x7F800000) {
        goto block_42;
    }
    if (temp_r3_7 == 0) {
        goto block_39;
    }
    goto block_42;
block_36:
    if (!((*( s32 *)(void *)&(arg_sp10)) & 0x7FFFFF)) {
        goto block_38;
    }
    var_r0_2 = 1;
    goto block_43;
block_38:
    var_r0_2 = 2;
    goto block_43;
block_39:
    if (!((*( s32 *)(void *)&(arg_sp10)) & 0x7FFFFF)) {
        goto block_41;
    }
    var_r0_2 = 5;
    goto block_43;
block_41:
    var_r0_2 = 3;
    goto block_43;
block_42:
    var_r0_2 = 4;
block_43:
    if (var_r0_2 != 1) {
        goto block_45;
    }
    var_f2 = lbl_80385AA8;
block_45:
    M2C_FIELD(arg0, u32 *, 0x90) = fn_8015F1BC(-M2C_FIELD(arg0, f32 *, 0x114), var_f2, ((s32)0));
    M2C_FIELD(arg0, u32 *, 0x94) = fn_8015F1BC(M2C_FIELD(arg0, f32 *, 0x110), M2C_FIELD(arg0, f32 *, 0x118), ((s32)0));
    M2C_FIELD(arg0, s32 *, 0x98) = 0;
block_46:
    if ((u8) M2C_FIELD(arg0, u8 *, 0x174) != 2) {
        goto block_51;
    }
    temp_r3_8 = (unsigned char *) (arg0 + 0x80);
    arg_sp20 = arg_sp70 - M2C_FIELD(arg0, f32 *, 0x168);
    arg_sp24 = arg_sp74 - M2C_FIELD(arg0, f32 *, 0x16C);
    arg_sp28 = arg_sp78 - M2C_FIELD(arg0, f32 *, 0x170);
    fn_8015E874(temp_r3_8, temp_r3_8, &arg_sp20);
    goto block_51;
block_48:
    if ((u8) M2C_FIELD(arg0, u8 *, 0x174) != 2) {
        goto block_50;
    }
    M2C_FIELD(arg0, f32 *, 0x168) = arg_sp70;
    M2C_FIELD(arg0, f32 *, 0x16C) = arg_sp74;
    M2C_FIELD(arg0, f32 *, 0x170) = arg_sp78;
block_50:
    M2C_FIELD(arg0, f32 *, 0x150) = (f32) M2C_FIELD(arg0, f32 *, 0x80);
    M2C_FIELD(arg0, f32 *, 0x154) = (f32) M2C_FIELD(arg0, f32 *, 0x84);
    M2C_FIELD(arg0, f32 *, 0x158) = (f32) M2C_FIELD(arg0, f32 *, 0x88);
block_51:
    fn_8008C92C(arg0 + 0x80, arg0 + 0x1A0, arg0 + 0x1B8, arg0 + 0x190, arg0, 6U, 0U, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    return 1U;
}
