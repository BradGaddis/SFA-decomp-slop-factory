#include "types.h"

extern "C" s32 fn_8018A940(void *);
extern "C" u8 lbl_8022CD48[];
extern "C" u8 lbl_802A2B60[];
extern "C" u8 lbl_802C07B0[];
extern "C" s32 lbl_80385F20;
extern "C" u8 *lbl_80385F2C;
extern "C" s32 lbl_80385F34;
extern "C" s16 lbl_80385F3C;
extern "C" const f32 lbl_803885E8;
extern "C" const f32 lbl_80388618;

extern "C" s32 fn_800911D4(u32 arg0, u8 *arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1) {
    f32 var_f30 = farg0;
    s32 var_r3 = -1;
    s32 var_r6;
    u8 *src;
    u8 *slot;
    s16 *pl;
    s32 idx0;
    s16 temp_r6;
    s16 temp_r0_2;
    s32 temp_r0;
    f32 temp_f1;
    f32 temp_f2;
    s32 var_r10;

    if ((lbl_80385F2C != NULL) && ((s32) arg0 >= 0) && ((s32) arg0 < 0x115)
        && (((src = lbl_8022CD48 + arg0 * 0x18, (*(s16 *) (src + 4) & 8) == 0))
            || (*(u8 *) (lbl_802A2B60 + 0x13D) == 0))) {
        var_r6 = 0;
        idx0 = lbl_80385F20;
        var_r3 = idx0;
        for (; var_r6 < 0x80 && *(s16 *) (lbl_802C07B0 + var_r3 * 0x74 + 0x24) != 0;
             var_r6++, var_r3++) {
            if (var_r3 >= 0x80) {
                var_r3 = 0;
            }
        }
        if (var_r6 < 0x80) {
            lbl_80385F20 = var_r3;
        } else {
            lbl_80385F3C = 1;
            pl = (s16 *) (lbl_802C07B0 + 0x24);
            if ((*(s16 *) (lbl_802C07B0 + 0x24) == 2) || (*(s16 *) (lbl_802C07B0 + 0x24) == 3)) {
                fn_8018A940(lbl_802C07B0 + idx0 * 0x74);
            }
            var_r3 = lbl_80385F20;
            *(s16 *) ((u8 *) pl + var_r3 * 0x74) = 0;
        }
        temp_r0 = lbl_80385F20 + 1;
        lbl_80385F20 = temp_r0;
        if (temp_r0 >= 0x80) {
            lbl_80385F20 = 0;
        }
        var_r10 = 0;
        temp_r6 = *(s16 *) (src + 4);
        slot = lbl_802C07B0 + var_r3 * 0x74;
        *(s16 *) (slot + 0x30) = (s16) arg0;
        *(s16 *) (slot + 0x24) = 1;
        *(s8 *) (slot + 0x26) = 1;
        *(s16 *) (slot + 0x2C) = *(s16 *) src + arg2;
        *(s16 *) (slot + 0x2E) = *(s16 *) (src + 2);
        *(s16 *) (slot + 0x32) = 0;
        *(s8 *) (slot + 0x27) = temp_r6 & 1;
        if (temp_r6 & 2) {
            var_r10 = ((u32) temp_r6 >> 6 & 1) + 1;
        }
        temp_r0_2 = *(s16 *) (src + 4);
        *(s8 *) (slot + 0x28) = var_r10;
        *(s8 *) (slot + 0x29) = (u32) temp_r0_2 >> 4 & 1;
        *(u8 *) (slot + 0x2A) = (u32) temp_r0_2 >> 5 & 1;
        if (*(s8 *) (slot + 0x2A) != 0) {
            temp_f1 = *(f32 *) (lbl_80385F2C + 0x3C);
            var_f30 *= temp_f1;
            *(f32 *) (lbl_80385F2C + 0x3C) = temp_f1 * lbl_80388618;
        }
        temp_f2 = var_f30 * *(f32 *) (src + 8);
        *(f32 *) (slot + 0x48) = farg1;
        *(f32 *) (slot + 0x4C) = temp_f2;
        *(f32 *) (slot + 0x50) = temp_f2;
        *(f32 *) (slot + 0x54) = *(f32 *) (src + 0xC);
        *(f32 *) (slot + 0x38) = *(f32 *) (arg1 + 0);
        *(f32 *) (slot + 0x3C) = *(f32 *) (arg1 + 4);
        *(f32 *) (slot + 0x40) = *(f32 *) (arg1 + 8);
        *(u32 *) (slot + 0x44) = (u32) arg1;
        *(f32 *) (slot + 0x58) = lbl_803885E8;
        *(f32 *) (slot + 0x5C) = lbl_803885E8;
        *(f32 *) (slot + 0x60) = lbl_803885E8;
        *(f32 *) (slot + 0x64) = lbl_803885E8;
        *(s32 *) (slot + 0x68) = lbl_80385F34;
        lbl_80385F34 = (lbl_80385F34 + 1) & 0x7FFF;
        *(u32 *) (slot + 0x6C) = arg3;
        if (arg3 != 0) {
            *(u32 *) (slot + 0x70) = *(u32 *) arg3;
        }
        *(s32 *) (slot + 8) = -1;
    }
    if (var_r3 >= 0) {
        var_r3 = *(s32 *) (slot + 0x68);
    }
    return var_r3;
}
