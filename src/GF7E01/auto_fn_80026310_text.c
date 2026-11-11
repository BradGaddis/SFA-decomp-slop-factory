#include "types.h"

__declspec(section ".data") extern u8 lbl_802A2B60;
__declspec(section ".data") extern s16 lbl_80223A50[];
__declspec(section ".data") extern u8 lbl_802A3050;
extern const f32 lbl_803870B8;
extern const f32 lbl_803870C8;

void fn_800911D4(s32, s32, s32, s32, f32, f32);
void fn_80091A44(s32, s32, s32, s32, f32, f32);

void fn_80026310(s32 arg0, u8 arg1, s32 arg2, s32 arg3) {
    s16 *p;
    s32 v;

    if (arg1 < 4U) {
        if ((M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) && (arg1 != 0)) {
            p = (s16 *) ((u8 *) &lbl_802A3050 + (arg3 * 0x28));
            v = ((s16 *) &lbl_80223A50)[p[0x1C / 2]];
            if ((v > 0) && (v < 0x115)) {
                fn_800911D4(v, arg2, 0, arg0, lbl_803870C8, lbl_803870B8);
            }
        } else {
            p = (s16 *) ((u8 *) &lbl_802A3050 + (arg3 * 0x28));
            v = ((s16 *) &lbl_80223A50)[p[0x1C / 2]];
            if ((v > 0) && (v < 0x115)) {
                fn_80091A44((u8) arg1, v, 0, 0, lbl_803870C8, lbl_803870B8);
            }
        }
    } else {
        p = (s16 *) ((u8 *) &lbl_802A3050 + (arg3 * 0x28));
        v = ((s16 *) &lbl_80223A50)[p[0x1C / 2]];
        if ((v > 0) && (v < 0x115)) {
            fn_800911D4(v, arg2, 0, arg0, lbl_803870C8, lbl_803870B8);
        }
    }
}
