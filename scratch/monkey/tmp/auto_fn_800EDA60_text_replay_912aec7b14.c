#include "types.h"

u32 fn_800D38E4(s32);                               /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802D2D40;
extern f32 lbl_803861BC;
extern const f32 lbl_80389864;
extern const f32 lbl_8038986C;
extern const f32 lbl_80389878;
extern f32 lbl_8038987C;
extern f32 lbl_8038988C;
extern const f32 lbl_803898B4;
extern const f32 lbl_803898BC;
extern const f32 lbl_803898CC;
extern const f32 lbl_803898D0;
extern f32 lbl_803898D4;
extern f32 lbl_803898D8;
extern f32 lbl_803898DC;
extern const f32 lbl_803898E0;
extern const f32 lbl_803898E4;
extern const f32 lbl_803898E8;

u32 fn_800EDA60(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    M2C_UNK *var_r4_2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f5;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f4;
    f32 var_f4_2;
    s32 temp_r0;
    s32 var_ctr;
    s32 var_r30;
    s32 var_r5;
    u32 var_r4;
    u64 temp_ret;
    u64 var_r3;
    u8 *temp_r4;

    if (fn_800D38E4(M2C_FIELD(arg0, s32 *, 4)) != 0U) {
        M2C_FIELD(arg0, f32 *, 0x10) = (f32) lbl_8038988C;
    }
    temp_ret = M2C_FIELD(M2C_FIELD(arg0, void **, 0), u64 (**)(u32), 0xC)(arg0);
    var_r3 = temp_ret;
    var_r4 = (u32) temp_ret;
    if (var_r3 != 0) {
        temp_f31 = lbl_803861BC * M2C_FIELD(arg0, f32 *, 0x14);
        M2C_FIELD(arg0, f32 *, 0x18) = (f32) (M2C_FIELD(arg0, f32 *, 0x18) - temp_f31);
        if (M2C_FIELD(arg0, f32 *, 0x18) < lbl_80389864) {
            var_r30 = 0x3C;
            if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) >= 4U) {
                var_r30 = 0x1E;
            }
            M2C_FIELD(arg0, f32 *, 0x18) = (f32) (lbl_803898CC + ((lbl_803898D0 * (f32) fn_801F9500()) / lbl_80389878));
            temp_f30 = (lbl_803898D4 * (f32) fn_801F9500()) / lbl_80389878;
            var_r4 = 0x43300000;
            temp_f4 = ((lbl_803898D4 * (f32) fn_801F9500()) / lbl_80389878) + temp_f30;
            M2C_FIELD(arg0, f32 *, 0x1C) = (f32) ((((f32) var_r30 * (temp_f4 * (temp_f4 * temp_f4))) - M2C_FIELD(arg0, f32 *, 0x28)) / M2C_FIELD(arg0, f32 *, 0x18));
        }
        M2C_FIELD(arg0, f32 *, 0x28) = (f32) ((M2C_FIELD(arg0, f32 *, 0x1C) * temp_f31) + M2C_FIELD(arg0, f32 *, 0x28));
        if (M2C_FIELD(arg0, f32 *, 0x28) < lbl_80389864) {
            M2C_FIELD(arg0, f32 *, 0x28) = (f32) lbl_80389864;
        }
        if (M2C_FIELD(arg0, f32 *, 0x28) > lbl_8038986C) {
            M2C_FIELD(arg0, f32 *, 0x28) = (f32) lbl_8038986C;
        }
        M2C_FIELD(arg0, f32 *, 0x20) = (f32) ((M2C_FIELD(arg0, f32 *, 0x24) * lbl_803861BC) + M2C_FIELD(arg0, f32 *, 0x20));
        var_r4_2 = &lbl_802D2D40;
        var_r5 = 0;
        M2C_FIELD(arg0, f32 *, 0x38) = (f32) (lbl_803898D4 * (lbl_803898D8 * (lbl_803898BC + M2C_BITWISE(f32, fn_8015F068((u32) (s32) (lbl_803898B4 * M2C_FIELD(arg0, f32 *, 0x20)), var_r4, lbl_803898B4)))));
        M2C_FIELD(arg0, f32 *, 0x30) = (f32) lbl_803898DC;
        temp_f5 = M2C_FIELD(arg0, f32 *, 0x30) * lbl_803861BC;
        var_ctr = 0x1E;
        do {
            M2C_FIELD(var_r4_2, f32 *, 4) = (f32) (M2C_FIELD(var_r4_2, f32 *, 4) - temp_f5);
            temp_f4_2 = M2C_FIELD(var_r4_2, f32 *, 4);
            if (temp_f4_2 < lbl_80389864) {
                M2C_FIELD(var_r4_2, f32 *, 4) = (f32) (temp_f4_2 + lbl_8038987C);
            }
            var_f4 = M2C_FIELD(var_r4_2, f32 *, 4);
            if (var_f4 < lbl_803898E0) {

            } else if (var_f4 > lbl_803898E4) {
                var_f4 = lbl_8038987C - var_f4;
            } else {
                var_f4 = lbl_803898E0;
            }
            if (var_f4 > lbl_80389864) {
                var_f0 = var_f4 / lbl_803898E0;
            } else {
                var_f0 = lbl_80389864;
            }
            M2C_FIELD(arg0 + (var_r5 + 0x40), M2C_UNK *, 0) = (s8) (lbl_803898E8 M2C_FIELD(var_f0, M2C_UNK *, 0));
            M2C_FIELD(var_r4_2, f32 *, 0x10) = (f32) (M2C_FIELD(var_r4_2, f32 *, 0x10) - temp_f5);
            temp_f4_3 = M2C_FIELD(var_r4_2, f32 *, 0x10);
            temp_r4 = (unsigned char *) (var_r4_2 + 0xC);
            if (temp_f4_3 < lbl_80389864) {
                M2C_FIELD(temp_r4, f32 *, 4) = (f32) (temp_f4_3 + lbl_8038987C);
            }
            var_f4_2 = M2C_FIELD(temp_r4, f32 *, 4);
            if (var_f4_2 < lbl_803898E0) {

            } else if (var_f4_2 > lbl_803898E4) {
                var_f4_2 = lbl_8038987C - var_f4_2;
            } else {
                var_f4_2 = lbl_803898E0;
            }
            if (var_f4_2 > lbl_80389864) {
                var_f0_2 = var_f4_2 / lbl_803898E0;
            } else {
                var_f0_2 = lbl_80389864;
            }
            temp_r0 = var_r5 + 0x41;
            var_r4_2 = (int *) (temp_r4 + 0xC);
            var_r5 += 2;
            var_r3 = (u64) (s32) (lbl_803898E8 * var_f0_2);
            M2C_FIELD(arg0 + temp_r0, M2C_UNK *, 0) = (s8) var_r3;
            var_ctr -= 1;
        } while (var_ctr != 0);
    }
    return (u32) var_r3;
}
