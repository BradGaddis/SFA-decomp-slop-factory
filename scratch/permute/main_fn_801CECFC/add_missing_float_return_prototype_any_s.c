#include "types.h"

typedef struct S_fn_801CECFC_0 {
    s32 f_000;
    s32 f_004;
    u8 pad_008[0x188];
    s32 f_190;
    s32 f_194;
    s32 f_198;
    s32 f_19C;
    s32 f_1A0;
    s32 f_1A4;
    s32 f_1A8;
    s32 f_1AC;
    u8 pad_1B0[0x4C];
    s32 f_1FC;
    s32 f_200;
    s32 f_204;
    s32 f_208;
    s32 f_20C;
    s32 f_210;
    s32 f_214;
    s32 f_218;
    s32 f_21C;
    s32 f_220;
} S_fn_801CECFC_0;
extern s32 fn_801DB734();
extern void fn_801AA4F8();
extern void fn_801B0C68();
extern void fn_801CDC98();
extern void fn_801CE9D8();
extern void fn_801D87CC();
extern void fn_801DB128();
extern void fn_801DF584();
extern u8 lbl_8021A3C0[];
extern u8 lbl_8021A538[];
extern u8 lbl_8036C3D8[];

s32 fn_801CECFC(S_fn_801CECFC_0 *arg0) {
    s32 temp_r3_3;
    s32 temp_r4;
    s32 temp_r5;
    s32 var_r0;
    u8 *temp_r3;
    u8 *temp_r3_2;

    M2C_FIELD(lbl_8036C3D8, s32 *, 0) = 0x3598;
    M2C_FIELD(lbl_8036C3D8, u8 **, 0xC) = lbl_8021A3C0;
    fn_801AA4F8((s32) arg0, (s32) lbl_8021A3C0, 0x3598);
    fn_801DF584((u32 *) (lbl_8036C3D8 + 0x10), 0U, 0x89U);
    fn_801B0C68((s32) (lbl_8036C3D8 + 0x10), (s32) lbl_8021A538, 0x190);
    temp_r4 = arg0->f_004;
    temp_r3 = lbl_8036C3D8 + 0x10;
    temp_r5 = arg0->f_000;
    M2C_FIELD(temp_r3, s32 *, 0x190) = temp_r5;
    M2C_FIELD(temp_r3, s32 *, 0x194) = temp_r4;
    M2C_FIELD(temp_r3, s32 *, 0x198) = 0;
    M2C_FIELD(temp_r3, s32 *, 0x19C) = 0;
    M2C_FIELD(temp_r3, s32 *, 0x1A0) = 0;
    M2C_FIELD(temp_r3, s32 *, 0x1A4) = 0;
    M2C_FIELD(temp_r3, s32 *, 0x1A8) = 0;
    M2C_FIELD(temp_r3, s32 *, 0x1AC) = 0;
    fn_801DB128((s32) (temp_r3 + 0x1B0), temp_r4, temp_r5);
    fn_801CDC98();
    temp_r3_2 = lbl_8036C3D8 + 0x10;
    M2C_FIELD(temp_r3_2, s32 *, 0x1FC) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x200) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x204) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x208) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x20C) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x210) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x214) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x218) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x21C) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x220) = 0;
    /* add `extern f32 fn_801DB734(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3_3 = fn_801DB734(temp_r3_2 + 0x1C0, (u32 *) arg0->f_000);
    var_r0 = 0;
    if (temp_r3_3 != 0) {
        var_r0 = temp_r3_3;
    }
    if (var_r0 != 0) {
        return var_r0;
    }
    fn_801D87CC();
    fn_801CE9D8();
    return 0;
}
