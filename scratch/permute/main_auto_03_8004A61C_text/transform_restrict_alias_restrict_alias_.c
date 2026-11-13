#include "types.h"
extern s32 lbl_80385AFC;
extern const f32 lbl_80385B00;
extern f32 lbl_80385B08;
extern f32 lbl_8038775C;
extern f32 lbl_80387770;
extern f32 lbl_8038777C;
extern f32 lbl_80387790;
extern f32 lbl_80387798;

void fn_8004A61C(u8 * __restrict arg0) {
    u8 *self = arg0;
    u16 s0;
    f32 temp_f0;
    f32 var_f2;
    u32 b0;

    if ((u8) (*(u8 *)((u8 *)(self) + 0x12E)) != 0) {
        var_f2 = lbl_8038775C;
        if ((*(f32 *)((u8 *)(self) + 0x200)) > var_f2) {
            (*(s16 *)((u8 *)(self) + 0x1E4)) = (s16) ((*(s16 *)((u8 *)(self) + 0x1E4)) + ((s32) (lbl_80385AFC * 0x600) >> 8));
            (*(s16 *)((u8 *)(self) + 0x1E6)) = (s16) ((*(s16 *)((u8 *)(self) + 0x1E6)) + ((s32) (lbl_80385AFC << 0xA) >> 8));
            (*(s16 *)((u8 *)(self) + 0x1E8)) = (s16) ((*(s16 *)((u8 *)(self) + 0x1E8)) + ((s32) (lbl_80385AFC << 0xB) >> 8));
            (*(f32 *)((u8 *)(self) + 0x200)) = (f32) ((*(f32 *)((u8 *)(self) + 0x200)) - lbl_80385B08);
            temp_f0 = (*(f32 *)((u8 *)(self) + 0x200));
            if ((var_f2 > temp_f0) != 0) {

            } else {
                var_f2 = temp_f0;
            }
            (*(f32 *)((u8 *)(self) + 0x200)) = var_f2;
        }
    }
}

void fn_8004A6AC(u8 *self) {
    if ((u8) (*(u8 *)((u8 *)(self) + 0x158)) != 0) {
        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
        if ((*(f32 *)((u8 *)(self) + 0x200)) == lbl_8038775C) {
            (*(s16 *)((u8 *)(self) + 0x1E8)) = 0;
            (*(s16 *)((u8 *)(self) + 0x1E6)) = 0;
            (*(s16 *)((u8 *)(self) + 0x1E4)) = 0;
        }
        (*(f32 *)((u8 *)(self) + 0x200)) = (f32) lbl_80387798;
    }
}

void fn_8004A6E8(u8 *self, s32 arg1) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f2;
    f32 var_f0;
    f32 var_f1;
    f32 var_f1_2;

    temp_f2 = lbl_80387790 * lbl_80385B00;
    if (arg1 == 0) {
        temp_f1 = (*(f32 *)((u8 *)(self) + 0x15C));
        var_f0 = lbl_8038775C;
        if ((temp_f1 > var_f0) != 0) {
            temp_f1_2 = temp_f1 - temp_f2;
            if (var_f0 > temp_f1_2) {

            } else {
                var_f0 = temp_f1_2;
            }
            (*(f32 *)((u8 *)(self) + 0x15C)) = var_f0;
            return;
        }
        temp_f1_3 = temp_f1 + temp_f2;
        if (temp_f1_3 > var_f0) {

        } else {
            var_f0 = temp_f1_3;
        }
        (*(f32 *)((u8 *)(self) + 0x15C)) = var_f0;
        return;
    }
    if (arg1 > 0) {
        var_f1 = lbl_80387770;
        temp_f0 = (*(f32 *)((u8 *)(self) + 0x15C)) + temp_f2;
        if (temp_f0 > var_f1) {

        } else {
            var_f1 = temp_f0;
        }
        (*(f32 *)((u8 *)(self) + 0x15C)) = var_f1;
        return;
    }
    var_f1_2 = lbl_8038777C;
    temp_f0_2 = (*(f32 *)((u8 *)(self) + 0x15C)) - temp_f2;
    if (var_f1_2 > temp_f0_2) {

    } else {
        var_f1_2 = temp_f0_2;
    }
    (*(f32 *)((u8 *)(self) + 0x15C)) = var_f1_2;
}
