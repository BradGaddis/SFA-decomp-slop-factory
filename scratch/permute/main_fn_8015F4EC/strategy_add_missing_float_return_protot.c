#include "types.h"

M2C_UNK fn_801818A4();                              /* extern */
M2C_UNK fn_801819CC(M2C_UNK *);                     /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8029526C;
__declspec(section ".data") extern M2C_UNK lbl_802FA170;
__declspec(section ".data") extern M2C_UNK lbl_802FA310;
extern s32 lbl_80386954;
extern void *lbl_80386AF0;
extern const f32 lbl_8038AC10;
extern const f32 lbl_8038AC14;
extern const f32 lbl_8038AC18;

    extern M2C_UNK arg_sp48;
    extern M2C_UNK arg_sp40;
    extern M2C_UNK arg_sp38;
    extern M2C_UNK arg_sp30;
    extern M2C_UNK arg_sp68;
    extern M2C_UNK arg_sp60;
    extern M2C_UNK arg_sp58;
    extern M2C_UNK arg_sp50;
    extern M2C_UNK arg_sp7C;
    extern M2C_UNK arg_sp88;
    extern M2C_UNK arg_sp84;
    extern M2C_UNK arg_sp2C;
    extern M2C_UNK arg_sp28;
    extern M2C_UNK arg_sp24;
    extern M2C_UNK arg_sp20;
    extern M2C_UNK arg_sp1C;
    extern M2C_UNK arg_sp18;
    extern M2C_UNK arg_sp14;
void fn_8015F4EC(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, void *arg_sp0, s32 arg_sp10, s32 arg_sp70, s32 arg_sp74, s32 arg_sp78, s32 arg_sp80, M2C_UNK arg_sp90, M2C_UNK arg_spD0) {
    M2C_UNK *var_r28;
    s32 temp_r31;
    s32 temp_r3_3;
    s8 *temp_r3;
    s8 *temp_r3_2;
    s8 *temp_r6;
    s8 *temp_r6_2;
    u32 var_r29;
    u8 temp_r7;

    u8 *sp;
    u32 saved_reg_r28;
    u32 saved_reg_r29;
    u32 saved_reg_r30;
    u32 saved_reg_r31;
    u32 saved_reg_lr;
    *(sp + (-0x4E0 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, s32 *, -4) = (s32) saved_reg_r31;
    M2C_FIELD(sp, s32 *, -8) = (s32) saved_reg_r30;
    M2C_FIELD(sp, s32 *, -0xC) = (s32) saved_reg_r29;
    M2C_FIELD(sp, s32 *, -0x10) = (s32) saved_reg_r28;
    if (((s32)0)) {
        arg_sp30 = (f64) farg0;
        arg_sp38 = (f64) farg1;
        arg_sp40 = (f64) farg2;
        arg_sp48 = (f64) farg3;
        arg_sp50 = (f64) farg4;
        arg_sp58 = (f64) farg5;
        arg_sp60 = (f64) farg6;
        arg_sp68 = (f64) farg7;
    }
    arg_sp10 = ((s32)0);
    arg_sp14 = ((s32)0);
    arg_sp18 = ((s32)0);
    arg_sp1C = ((s32)0);
    arg_sp20 = ((s32)0);
    arg_sp24 = ((s32)0);
    arg_sp28 = ((s32)0);
    arg_sp2C = ((s32)0);
    arg_sp80 = 0x01000000;
    arg_sp84 = (int) (sp + 8);
    arg_sp88 = (int) (&arg_sp10);
    fn_801F7400(&arg_spD0, ((s32)0), (s32) &arg_sp80);
    arg_sp78 = fn_8017528C();
    fn_801884DC((u32) &lbl_802FA170, 1U);
    fn_8015CD34();
    fn_8015D1C4();
    fn_8015D25C(&arg_sp90);
    fn_8018898C((s32) &arg_sp90, 0);
    fn_8015CD98();
    fn_80181D70(0U);
    fn_801824C4(0, 1, 1);
    fn_801862C0(0, 0xFF, 0xFF, 4, 0xFF, 0xFF, 5);
    fn_801850C4(0U, 4U);
    fn_801849A4(4U, 0U, 0U, 0U, 0U, 0U, 2U, ((s32)0));
    fn_801849A4(5U, 0U, 0U, 0U, 0U, 0U, 2U, ((s32)0));
    fn_80184FD0(0U, 0U, 0U, 0xFU, 1U, 1U, 1U);
    fn_801819CC(&lbl_8029526C);
    arg_sp74 = M2C_FIELD(&lbl_802FA310, s32 *, 0x10);
    fn_80184810(4, &arg_sp74);
    arg_sp70 = lbl_80386954;
    fn_80184CB0(0U, (u32) &arg_sp70, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), lbl_8038AC10, lbl_8038AC14, lbl_8038AC18, lbl_8038AC14, ((s32)0));
    temp_r31 = fn_8017528C();
    temp_r3 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    var_r28 = &arg_spD0;
    var_r29 = 0;
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3 + 1);
    *temp_r3 = 0xA8;
    temp_r3_2 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_2 + 2);
    *temp_r3_2 = 0;
loop_14:
    temp_r7 = M2C_FIELD(var_r28, u8 *, 0);
    if (temp_r7 != 0) {
        if (temp_r7 == 0xA) {
            M2C_FIELD(&lbl_802FA310, u16 *, 0) = (u16) M2C_FIELD(&lbl_802FA310, s32 *, 4);
            M2C_FIELD(&lbl_802FA310, u16 *, 2) = (u16) (M2C_FIELD(&lbl_802FA310, u16 *, 2) + 1);
        } else if (temp_r7 != 0xD) {
            if (temp_r7 == 0x20) {
                M2C_FIELD(&lbl_802FA310, u16 *, 0) = (u16) (M2C_FIELD(&lbl_802FA310, u16 *, 0) + 1);
            } else if (temp_r7 < 0x20U) {
                var_r29 = fn_8015F888(var_r29, 0x2EU, (u32) M2C_FIELD(&lbl_802FA310, u16 *, 0), (u32) M2C_FIELD(&lbl_802FA310, u16 *, 2), (u32) M2C_FIELD(&lbl_802FA310, u16 *, 0xC), (u32) M2C_FIELD(&lbl_802FA310, u16 *, 0xE), ((s32)0), M2C_FIELD(&lbl_802FA310, f32 *, 8));
                M2C_FIELD(&lbl_802FA310, u16 *, 0) = (u16) (M2C_FIELD(&lbl_802FA310, u16 *, 0) + 1);
            } else if (temp_r7 & 0x80) {
                var_r29 = fn_8015FADC(var_r29, (M2C_FIELD(var_r28, u8 *, 1) & ~0xFFFFFF00) | (temp_r7 << 8), (u32) M2C_FIELD(&lbl_802FA310, u16 *, 0), (u32) M2C_FIELD(&lbl_802FA310, u16 *, 2), (u32) M2C_FIELD(&lbl_802FA310, u16 *, 0xC), (u32) M2C_FIELD(&lbl_802FA310, u16 *, 0xE), M2C_FIELD(&lbl_802FA310, f32 *, 8));
                var_r28 += 1;
                M2C_FIELD(&lbl_802FA310, u16 *, 0) = (u16) (M2C_FIELD(&lbl_802FA310, u16 *, 0) + 2);
            } else {
                var_r29 = fn_8015F888(var_r29, (u32) temp_r7, (u32) M2C_FIELD(&lbl_802FA310, u16 *, 0), (u32) M2C_FIELD(&lbl_802FA310, u16 *, 2), (u32) M2C_FIELD(&lbl_802FA310, u16 *, 0xC), (u32) M2C_FIELD(&lbl_802FA310, u16 *, 0xE), ((s32)0), M2C_FIELD(&lbl_802FA310, f32 *, 8));
                M2C_FIELD(&lbl_802FA310, u16 *, 0) = (u16) (M2C_FIELD(&lbl_802FA310, u16 *, 0) + 1);
            }
        }
        var_r28 += 1;
        goto loop_14;
    }
    fn_801818A4();
    /* add `extern f32 fn_8017528C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3_3 = fn_8017528C();
    arg_sp7C = temp_r3_3 - arg_sp78;
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) temp_r31;
    temp_r6 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r6 + 1);
    *temp_r6 = 0xA8;
    temp_r6_2 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r6_2 + 2);
    *temp_r6_2 = (s16) ((var_r29 * 2) & 0xFFFE);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) temp_r3_3;
    fn_801767B4(&arg_sp78, 1, 1);
}
