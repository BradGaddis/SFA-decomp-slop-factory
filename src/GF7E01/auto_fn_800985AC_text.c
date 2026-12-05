#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8029B2F0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern f32 lbl_803887B0;
extern f32 lbl_803887B4;
extern f32 lbl_803887B8;
extern f32 lbl_803887BC;
extern f32 lbl_803887C0;
extern f32 lbl_803887C4;
extern f32 lbl_803887C8;
extern f32 lbl_803887CC;
extern f32 lbl_803887D0;
extern volatile f32 lbl_803887D4;
extern f32 lbl_803887D8;

void fn_80106DBC(s32 *a, f32 *b);
s32 fn_80015AFC(s32 a);
u32 fn_80099F6C(u32 arg0, f32 *a, s16 *b, f32 *c, s32 d);

u32 fn_800985AC(u32 arg0) {
    f32 vecA[3];
    f32 vecC[3];
    s16 vecB[3];
    f32 spC;
    s32 sp8;
    f32 temp_f31;
    f32 temp_f3;
    u32 phi_r3;

    phi_r3 = (u32) &lbl_802A2B60;
    if ((u16) M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) == 0) {
        fn_80106DBC(&sp8, &spC);
        temp_f3 = M2C_FIELD(arg0, f32 *, 0x40);
        temp_f31 = (f32) sp8 + spC;
        phi_r3 = (u32) sp8;
        if ((temp_f31 > temp_f3) && (temp_f31 > M2C_FIELD(arg0, f32 *, 0x44)) && (temp_f31 < lbl_803887B0)) {
            M2C_FIELD(arg0, f32 *, 0x44) = (f32) ((lbl_803887B4 * (lbl_803887B8 - temp_f31)) + temp_f31);
            vecA[0] = lbl_803887BC;
            vecA[1] = lbl_803887C0;
            vecA[2] = lbl_803887C4 + M2C_FIELD(&lbl_8029B2F0, f32 *, 8);
            vecC[0] = lbl_803887C8 * (f32) (fn_80015AFC(4) - 0x80) * lbl_803887CC;
            vecC[1] = lbl_803887C8 * (f32) (fn_80015AFC(4) - 0x80) * lbl_803887CC;
            {
                s32 v = fn_80015AFC(4);
                f32 d0 = lbl_803887D0;
                vecC[2] = (d0 * (f32) v * lbl_803887D4) + d0;
            }
            vecB[0] = (s16) ((fn_80015AFC(4) - 0x80) * 0x10);
            vecB[1] = (s16) (fn_80015AFC(4) << 8);
            vecB[2] = (s16) ((fn_80015AFC(4) - 0x80) * 0x10);
            phi_r3 = fn_80099F6C(arg0, vecA, vecB, vecC, (fn_80015AFC(4) & 1) + 1);
        } else if (temp_f31 < temp_f3) {
            M2C_FIELD(arg0, f32 *, 0x44) = (f32) lbl_803887D8;
        }
        M2C_FIELD(arg0, f32 *, 0x40) = temp_f31;
    }
    return phi_r3;
}
