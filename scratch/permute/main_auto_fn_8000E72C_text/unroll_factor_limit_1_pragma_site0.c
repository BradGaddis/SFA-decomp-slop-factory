#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern u16 lbl_802A2B60[];
extern f32 lbl_80385B00;
extern s32 lbl_80385B58;
extern s32 lbl_80385B5C;
extern s32 lbl_80385B60;
extern f32 lbl_80385B64;
extern f32 lbl_80385B68;
extern f32 lbl_80385B6C;
extern const f32 lbl_80386C24;
extern const f32 lbl_80386C30;
extern const f64 lbl_80386C40;

extern s8 fn_800A16AC(void);
extern void fn_800A16B4(s32);
extern void fn_800A0EEC(s32, s32, s32, s32, f32, f32, f32, f32);

void fn_8000E72C(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3,
                 f32 farg4)
{
    s32 temp_r31;

    if (lbl_80385B58 != 0 || lbl_80385B5C != 0 || lbl_80385B60 != 0) {
        temp_r31 = fn_800A16AC();
        fn_800A16B4(1);
        if (lbl_80385B58 != 0) {
            if (!(M2C_FIELD(lbl_802A2B60, u16 *, 0x148) & 1)) {
                lbl_80385B64 -= lbl_80385B00;
            }
            if (lbl_80385B64 <= lbl_80386C24) {
                lbl_80385B6C = lbl_80386C30;
                fn_800A0EEC(0, 0, 0x280, 0x1C0, lbl_80386C24, lbl_80386C24,
                            lbl_80386C24, lbl_80386C30);
                lbl_80385B58 = 0;
                if (lbl_80385B5C != 0) {
                    lbl_80385B64 = (f32) lbl_80385B5C;
                } else if (lbl_80385B60 != 0) {
                    lbl_80385B64 = (f32) lbl_80385B60;
                } else {
                    lbl_80385B6C = lbl_80386C24;
                }
            } else {
                lbl_80385B6C = lbl_80386C30 -
                    (lbl_80385B68 + ((lbl_80386C30 - lbl_80385B68) *
                                     lbl_80385B64 / (f32) lbl_80385B58));
                fn_800A0EEC(0, 0, 0x280, 0x1C0, lbl_80386C24, lbl_80386C24,
                            lbl_80386C24, lbl_80385B6C);
            }
        } else if (lbl_80385B5C != 0) {
            if (!(M2C_FIELD(lbl_802A2B60, u16 *, 0x148) & 1)) {
                lbl_80385B64 -= lbl_80385B00;
            }
            if (lbl_80385B64 <= lbl_80386C24) {
                lbl_80385B5C = 0;
                if (lbl_80385B60 != 0) {
                    lbl_80385B68 = lbl_80386C30;
                    lbl_80385B64 = (f32) lbl_80385B60;
                    fn_800A0EEC(0, 0, 0x280, 0x1C0, lbl_80386C24,
                                lbl_80386C24, lbl_80386C24, lbl_80386C30);
                } else {
                    lbl_80385B6C = lbl_80386C24;
                }
            } else {
                fn_800A0EEC(0, 0, 0x280, 0x1C0, lbl_80386C24, lbl_80386C24,
                            lbl_80386C24, lbl_80386C30);
            }
        } else if (lbl_80385B60 != 0) {
            if (!(M2C_FIELD(lbl_802A2B60, u16 *, 0x148) & 1)) {
                lbl_80385B64 -= lbl_80385B00;
            }
            if (lbl_80385B64 <= lbl_80386C24) {
                lbl_80385B6C = lbl_80386C24;
                lbl_80385B60 = 0;
            } else {
                lbl_80385B6C =
                    (lbl_80385B68 * lbl_80385B64) / (f32) lbl_80385B60;
                fn_800A0EEC(0, 0, 0x280, 0x1C0, lbl_80386C24, lbl_80386C24,
                            lbl_80386C24, lbl_80385B6C);
            }
        }
        fn_800A16B4(temp_r31);
    }
}
