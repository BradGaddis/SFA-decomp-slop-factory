#include "types.h"

extern f32 memset();            /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A65B0;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AE4;
extern f32 lbl_80385B08;
extern s32 lbl_80385CD8;
extern const f32 lbl_803870C8;
extern const f32 lbl_803870CC;
extern const f32 lbl_803870D0;
extern const f32 lbl_803870D4;
extern f32 lbl_803870D8;
extern const f32 lbl_803870DC;
extern const f32 lbl_803870E0;

void fn_800264B8(u32 arg0) {
    s8 sp3A;
    s16 sp38;
    s32 sp34;
    s8 sp30;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    M2C_UNK sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f3;
    f32 temp_f4;
    f32 var_f1;
    u32 b0;

    M2C_FIELD(arg0, f32 *, 0xC4) = (f32) (M2C_FIELD(arg0, f32 *, 0xC4) + lbl_80385B08);
    temp_f1 = M2C_FIELD(arg0, f32 *, 0xC4);
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (temp_f1 != lbl_803870CC) {
        goto block_2;
    }
    fn_8003CFD0((u32) &lbl_802B2900, arg0);
    return;
block_2:
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (temp_f1 != lbl_803870C8) {
        goto block_4;
    }
    M2C_FIELD(arg0, f32 *, 0xCC) = (f32) (M2C_FIELD(arg0, f32 *, 0xD0) * fn_8015F068((s32) (lbl_803870D0 * temp_f1)));
    goto block_5;
block_4:
    temp_f2 = M2C_FIELD(arg0, f32 *, 0xD0);
    M2C_FIELD(arg0, f32 *, 0xCC) = (f32) -(((temp_f1 - lbl_803870C8) * (temp_f2 / lbl_803870D4)) - temp_f2);
block_5:
    temp_f2_2 = M2C_FIELD(arg0, f32 *, 0xC8);
    if (!(M2C_FIELD(arg0, f32 *, 0xC4) > temp_f2_2)) {
        goto block_12;
    }
    M2C_FIELD(arg0, f32 *, 0xC8) = (f32) (temp_f2_2 + lbl_803870D8);
    if (!(M2C_FIELD(arg0, f32 *, 0xC8) > lbl_803870C8)) {
        goto block_8;
    }
    M2C_FIELD(arg0, f32 *, 0xC8) = (f32) lbl_803870DC;
block_8:
    var_f1 = memset(&sp10, 0, 0x2C);
    sp34 = 0xF70;
    sp30 = 1;
    temp_f4 = M2C_FIELD(arg0, f32 *, 0x80);
    sp14 = temp_f4;
    temp_f3 = M2C_FIELD(arg0, f32 *, 0x84);
    sp18 = temp_f3;
    temp_f2_3 = M2C_FIELD(arg0, f32 *, 0x88);
    sp1C = temp_f2_3;
    sp20 = M2C_FIELD(arg0, f32 *, 0xCC);
    sp38 = (s16) M2C_FIELD(arg0, s32 *, 0xC0);
    sp3A = (s8) M2C_FIELD(arg0, u16 *, 0xD4);
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) != 0) {
        goto block_11;
    }
    var_f1 = M2C_FIELD(arg0, f32 *, 0xC8);
    if (!(var_f1 < lbl_803870E0)) {
        goto block_11;
    }
    M2C_FIELD(&lbl_802A65B0, f32 *, 0) = temp_f4;
    M2C_FIELD(&lbl_802A65B0, f32 *, 4) = temp_f3;
    M2C_FIELD(&lbl_802A65B0, f32 *, 8) = temp_f2_3;
    lbl_80385CD8 = lbl_80385AE4;
block_11:
    fn_80025494((u32) &sp10, var_f1);
block_12:
    fn_8015D1C4();
    fn_80020318(arg0 + 0x80);
    fn_8015D8DC(M2C_ERROR(/* Read from unset register $r3 */), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
    fn_8015D25C(arg0 + 0x40);
    sp8 = M2C_FIELD(arg0, s32 *, 0xD8);
    spC = M2C_FIELD(arg0, s32 *, 0xDC);
    fn_800D27A8(&sp8);
    return;
}