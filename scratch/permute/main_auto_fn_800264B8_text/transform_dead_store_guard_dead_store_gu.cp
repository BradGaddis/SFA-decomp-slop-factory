#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80020318(M2C_UNK);
extern "C" M2C_UNK fn_80025494(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8003CFD0(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800D27A8(void *);
extern "C" M2C_UNK fn_8015D1C4();
extern "C" M2C_UNK fn_8015D25C(M2C_UNK);
extern "C" M2C_UNK fn_8015D8DC(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015F068(M2C_UNK);

f32 memset(M2C_UNK *, M2C_UNK, M2C_UNK);            /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A65B0;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern "C" s32 lbl_80385AE4;
extern "C" f32 lbl_80385B08;
extern "C" s32 lbl_80385CD8;
extern "C" const f32 lbl_803870C8;
extern "C" const f32 lbl_803870CC;
extern "C" const f32 lbl_803870D0;
extern "C" const f32 lbl_803870D4;
extern "C" f32 lbl_803870D8;
extern "C" const f32 lbl_803870DC;
extern "C" const f32 lbl_803870E0;

extern "C" void fn_800264B8(u32 arg0) {
    s8 sp3A;
    s16 sp38;
    s32 sp34;
    s8 sp30;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 temp_f2_3;
    M2C_UNK sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f1;
    f32 temp_f2;
    f32 var_f1;
    f32 sp14;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f2_2;
    u32 b0;

    M2C_FIELD(arg0, f32 *, 0xC4) = (f32) (M2C_FIELD(arg0, f32 *, 0xC4) + lbl_80385B08);
    temp_f1 = M2C_FIELD(arg0, f32 *, 0xC4);
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (temp_f1 == lbl_803870CC) {
        fn_8003CFD0((u32) &lbl_802B2900, arg0);
        return;
    }
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (temp_f1 == lbl_803870C8) {
        M2C_FIELD(arg0, f32 *, 0xCC) = (f32) (M2C_FIELD(arg0, f32 *, 0xD0) * fn_8015F068((s32) (lbl_803870D0 * temp_f1)));
    } else {
        temp_f2 = M2C_FIELD(arg0, f32 *, 0xD0);
        M2C_FIELD(arg0, f32 *, 0xCC) = (f32) -(((temp_f1 - lbl_803870C8) * (temp_f2 / lbl_803870D4)) - temp_f2);
    }
    temp_f2_2 = M2C_FIELD(arg0, f32 *, 0xC8);
    if (M2C_FIELD(arg0, f32 *, 0xC4) > temp_f2_2) {
        M2C_FIELD(arg0, f32 *, 0xC8) = (f32) (temp_f2_2 + lbl_803870D8);
        if (M2C_FIELD(arg0, f32 *, 0xC8) > lbl_803870C8) {
            M2C_FIELD(arg0, f32 *, 0xC8) = (f32) lbl_803870DC;
        }
        var_f1 = memset(&sp10, 0, 0x2C);
        sp34 = 0xF70;
        sp30 = 1;
        temp_f4 = M2C_FIELD(arg0, f32 *, 0x80);
        *((s32 *) &sp14) = temp_f4;
        temp_f3 = M2C_FIELD(arg0, f32 *, 0x84);
        *((s32 *) &sp18) = temp_f3;
        temp_f2_3 = M2C_FIELD(arg0, f32 *, 0x88);
        sp1C = temp_f2_3;
        sp20 = M2C_FIELD(arg0, f32 *, 0xCC);
        sp38 = (s16) M2C_FIELD(arg0, s32 *, 0xC0);
        sp3A = (s8) M2C_FIELD(arg0, u16 *, 0xD4);
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) {
            var_f1 = M2C_FIELD(arg0, f32 *, 0xC8);
            if (var_f1 < lbl_803870E0) {
                M2C_FIELD(&lbl_802A65B0, f32 *, 0) = temp_f4;
                M2C_FIELD(&lbl_802A65B0, f32 *, 4) = temp_f3;
                if (M2C_FIELD(&lbl_802A65B0, f32 *, 4)) M2C_FIELD(&lbl_802A65B0, f32 *, 8) = temp_f2_3;
                lbl_80385CD8 = lbl_80385AE4;
            }
        }
        fn_80025494((u32) &sp10, var_f1);
    }
    fn_8015D1C4();
    fn_80020318(arg0 + 0x80);
    fn_8015D8DC(M2C_ERROR(/* Read from unset register $r3 */), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
    fn_8015D25C(arg0 + 0x40);
    sp8 = M2C_FIELD(arg0, s32 *, 0xD8);
    spC = M2C_FIELD(arg0, s32 *, 0xDC);
    fn_800D27A8(&sp8);
}
