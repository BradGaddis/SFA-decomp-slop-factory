#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802DCC50;
extern const f32 lbl_8038A290;
extern const f32 lbl_8038A294;
extern const f32 lbl_8038A298;
extern f32 lbl_8038A29C;
extern f32 lbl_8038A2A0;
extern const f32 lbl_8038A2A4;
extern const f32 lbl_8038A2A8;
extern const f32 lbl_8038A2AC;
extern const f32 lbl_8038A2B0;
extern f32 lbl_8038A2B4;
extern f32 lbl_8038A2B8;
extern f32 lbl_8038A2BC;
extern const f32 lbl_8038A2C0;
extern const f32 lbl_8038A2C4;

void fn_8010D9D4(u32 arg0) {
    u8 sp_frame[64] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))

    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f0_4;
    f32 var_f31;
    f32 var_f31_2;
    f32 var_f31_3;
    f32 var_f31_4;
    s32 var_r28;
    s32 var_r28_2;
    s32 var_r28_3;
    s32 var_r28_4;
    u8 *var_r29;
    u8 *var_r29_2;
    u8 *var_r29_3;
    u8 *var_r29_4;

    var_r28 = 0;
    var_r29 = (u8 *)&lbl_802DCC50 + 0x560;
    do {
        if ((s32) M2C_FIELD(var_r29, s32 *, 0) != 0) {
            fn_8015D1C4();
            fn_8015EB54((u32) &arg_sp40, (u32) (var_r29 + 0x10), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
            if ((arg_sp40 > lbl_8038A290) && (arg_sp40 < lbl_8038A2A8) && (arg_sp44 > lbl_8038A290) && (arg_sp44 < lbl_8038A2AC) && (M2C_ERROR(/* unknown instruction: cror eq, gt, eq */), ((arg_sp48 == lbl_8038A290) != 0)) && (var_f31 = M2C_FIELD(var_r29, f32 *, 0x1C), ((var_f31 > lbl_8038A290) != 0))) {
                M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                if (var_f31 == lbl_8038A2B0) {

                } else {
                    var_f31 = lbl_8038A2B0;
                }
                fn_800FADE0(arg_sp40, arg_sp44, lbl_8038A2B4, lbl_8038A2A0, lbl_8038A298);
                M2C_FIELD(arg0, f32 *, 0x11C) = var_f31;
                fn_8016F89C(arg0 + 0xE0);
                if ((s32) M2C_FIELD(var_r29, s32 *, 0) > 9) {
                    var_f0 = lbl_8038A2A4;
                } else {
                    var_f0 = lbl_8038A290;
                }
                fn_800FADE0(arg_sp40 + var_f0, arg_sp44, lbl_8038A2B4, lbl_8038A2A4, lbl_8038A298);
                M2C_FIELD(arg0, f32 *, 0x16C) = var_f31;
                fn_800FB3A0(arg0 + 0x130, (u32) M2C_FIELD(var_r29, s32 *, 0), 2U, lbl_8038A2A4, lbl_8038A2A0, lbl_8038A290);
            } else {
                M2C_FIELD(var_r29, f32 *, 0x10) = (f32) lbl_8038A290;
                M2C_FIELD(var_r29, f32 *, 0x14) = (f32) lbl_8038A290;
                M2C_FIELD(var_r29, f32 *, 0x18) = (f32) lbl_8038A290;
                M2C_FIELD(var_r29, s32 *, 0) = 0;
                M2C_FIELD(var_r29, f32 *, 0x1C) = (f32) lbl_8038A290;
            }
        }
        var_r28 += 1;
        var_r29 += 0x30;
    } while (var_r28 < 8);
    if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) && ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) != 1)) {
        var_r28_2 = 0;
        var_r29_2 = (u8 *)&lbl_802DCC50 + 0x260;
        do {
            if ((s32) M2C_FIELD(var_r29_2, s32 *, 0) != 0) {
                fn_8015D1C4();
                fn_8015EB54((u32) &arg_sp30, (u32) (var_r29_2 + 0x10), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
                if ((arg_sp30 > lbl_8038A290) && (arg_sp30 < lbl_8038A2A8) && (arg_sp34 > lbl_8038A290) && (arg_sp34 < lbl_8038A2AC) && (M2C_ERROR(/* unknown instruction: cror eq, gt, eq */), ((arg_sp38 == lbl_8038A290) != 0)) && (var_f31_2 = M2C_FIELD(var_r29_2, f32 *, 0x1C), ((var_f31_2 > lbl_8038A290) != 0))) {
                    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                    if (var_f31_2 == lbl_8038A2B0) {

                    } else {
                        var_f31_2 = lbl_8038A2B0;
                    }
                    fn_800FADE0(arg_sp30, arg_sp34, lbl_8038A2B4, lbl_8038A29C, lbl_8038A29C);
                    M2C_FIELD(arg0, f32 *, 0x7C) = var_f31_2;
                    fn_8016F89C(arg0 + 0x40);
                    if ((s32) M2C_FIELD(var_r29_2, s32 *, 0) > 9) {
                        var_f0_2 = lbl_8038A2A4;
                    } else {
                        var_f0_2 = lbl_8038A290;
                    }
                    fn_800FADE0((lbl_8038A2B8 + arg_sp30) - var_f0_2, arg_sp34, lbl_8038A2B4, lbl_8038A2A0, lbl_8038A298);
                    M2C_FIELD(arg0, f32 *, 0x11C) = var_f31_2;
                    fn_8016F89C(arg0 + 0xE0);
                    fn_800FADE0(arg_sp30 - lbl_8038A2A0, arg_sp34 - lbl_8038A2BC, lbl_8038A2B4, lbl_8038A2A4, lbl_8038A298);
                    M2C_FIELD(arg0, f32 *, 0x16C) = var_f31_2;
                    fn_800FB3A0(arg0 + 0x130, (u32) M2C_FIELD(var_r29_2, s32 *, 0), 3U, lbl_8038A2A4, lbl_8038A2A0, lbl_8038A290);
                    fn_800FADE0(lbl_8038A2B8 + arg_sp30, arg_sp34, lbl_8038A2B4, lbl_8038A2A4, lbl_8038A298);
                    M2C_FIELD(arg0, f32 *, 0x16C) = var_f31_2;
                    fn_800FB3A0(arg0 + 0x130, M2C_FIELD(var_r29_2, u32 *, 0x20), 2U, lbl_8038A2A4, lbl_8038A2A0, lbl_8038A290);
                } else {
                    M2C_FIELD(var_r29_2, f32 *, 0x10) = (f32) lbl_8038A290;
                    M2C_FIELD(var_r29_2, f32 *, 0x14) = (f32) lbl_8038A290;
                    M2C_FIELD(var_r29_2, f32 *, 0x18) = (f32) lbl_8038A290;
                    M2C_FIELD(var_r29_2, s32 *, 0) = 0;
                    M2C_FIELD(var_r29_2, f32 *, 0x1C) = (f32) lbl_8038A290;
                    M2C_FIELD(var_r29_2, u32 *, 0x20) = 0U;
                }
            }
            var_r28_2 += 1;
            var_r29_2 += 0x30;
        } while (var_r28_2 < 8);
        return;
    }
    var_r28_3 = 0;
    var_r29_3 = (u8 *)&lbl_802DCC50 + 0x260;
    do {
        if ((s32) M2C_FIELD(var_r29_3, s32 *, 0) != 0) {
            fn_8002045C((s32) &arg_sp20, (s32) (var_r29_3 + 0x10));
            if ((arg_sp20 > lbl_8038A290) && (arg_sp20 < lbl_8038A2A8) && (arg_sp24 > lbl_8038A290) && (arg_sp24 < lbl_8038A2AC) && (M2C_ERROR(/* unknown instruction: cror eq, gt, eq */), ((arg_sp28 == lbl_8038A290) != 0))) {
                var_f31_3 = M2C_FIELD(var_r29_3, f32 *, 0x1C);
                M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                if (var_f31_3 == lbl_8038A2B0) {

                } else {
                    var_f31_3 = lbl_8038A2B0;
                }
                fn_800FADE0(arg_sp20, arg_sp24 - lbl_8038A2C0, lbl_8038A2B4, lbl_8038A294, lbl_8038A298);
                M2C_FIELD(arg0, f32 *, 0x7C) = var_f31_3;
                fn_8016F89C(arg0 + 0x40);
                fn_800FADE0(lbl_8038A2C4 + arg_sp20, arg_sp24 - lbl_8038A2C0, lbl_8038A2B4, lbl_8038A2A0, lbl_8038A298);
                M2C_FIELD(arg0, f32 *, 0x11C) = var_f31_3;
                fn_8016F89C(arg0 + 0xE0);
                if ((s32) M2C_FIELD(var_r29_3, s32 *, 0) > 9) {
                    var_f0_3 = lbl_8038A2A4;
                } else {
                    var_f0_3 = lbl_8038A290;
                }
                fn_800FADE0(lbl_8038A2C4 + (arg_sp20 + var_f0_3), arg_sp24 - lbl_8038A2C0, lbl_8038A2B4, lbl_8038A2A4, lbl_8038A298);
                M2C_FIELD(arg0, f32 *, 0x16C) = var_f31_3;
                fn_800FB3A0(arg0 + 0x130, (u32) M2C_FIELD(var_r29_3, s32 *, 0), 2U, lbl_8038A2A4, lbl_8038A2A0, lbl_8038A290);
            } else {
                M2C_FIELD(var_r29_3, f32 *, 0x10) = (f32) lbl_8038A290;
                M2C_FIELD(var_r29_3, f32 *, 0x14) = (f32) lbl_8038A290;
                M2C_FIELD(var_r29_3, f32 *, 0x18) = (f32) lbl_8038A290;
                M2C_FIELD(var_r29_3, s32 *, 0) = 0;
            }
        }
        var_r28_3 += 1;
        var_r29_3 += 0x30;
    } while (var_r28_3 < 8);
    var_r28_4 = 0;
    var_r29_4 = (u8 *)&lbl_802DCC50 + 0x3E0;
    do {
        if ((s32) M2C_FIELD(var_r29_4, s32 *, 0) != 0) {
            fn_8015D1C4();
            fn_8015EB54((u32) &arg_sp10, (u32) (var_r29_4 + 0x10), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
            if ((arg_sp10 > lbl_8038A290) && (arg_sp10 < lbl_8038A2A8) && (arg_sp14 > lbl_8038A290) && (arg_sp14 < lbl_8038A2AC) && (M2C_ERROR(/* unknown instruction: cror eq, gt, eq */), ((arg_sp18 == lbl_8038A290) != 0))) {
                var_f31_4 = M2C_FIELD(var_r29_4, f32 *, 0x1C);
                M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                if (var_f31_4 == lbl_8038A2B0) {

                } else {
                    var_f31_4 = lbl_8038A2B0;
                }
                fn_800FADE0(arg_sp10, lbl_8038A2C0 + arg_sp14, lbl_8038A2B4, lbl_8038A294, lbl_8038A298);
                M2C_FIELD(arg0, f32 *, 0xCC) = var_f31_4;
                fn_8016F89C(arg0 + 0x90);
                fn_800FADE0(lbl_8038A2C4 + arg_sp10, lbl_8038A2C0 + arg_sp14, lbl_8038A2B4, lbl_8038A2A0, lbl_8038A298);
                M2C_FIELD(arg0, f32 *, 0x11C) = var_f31_4;
                fn_8016F89C(arg0 + 0xE0);
                if ((s32) M2C_FIELD(var_r29_4, s32 *, 0) > 9) {
                    var_f0_4 = lbl_8038A2A4;
                } else {
                    var_f0_4 = lbl_8038A290;
                }
                fn_800FADE0(lbl_8038A2C4 + (arg_sp10 + var_f0_4), lbl_8038A2C0 + arg_sp14, lbl_8038A2B4, lbl_8038A2A4, lbl_8038A298);
                M2C_FIELD(arg0, f32 *, 0x16C) = var_f31_4;
                fn_800FB3A0(arg0 + 0x130, (u32) M2C_FIELD(var_r29_4, s32 *, 0), 2U, lbl_8038A2A4, lbl_8038A2A0, lbl_8038A290);
            } else {
                M2C_FIELD(var_r29_4, f32 *, 0x10) = (f32) lbl_8038A290;
                M2C_FIELD(var_r29_4, f32 *, 0x14) = (f32) lbl_8038A290;
                M2C_FIELD(var_r29_4, f32 *, 0x18) = (f32) lbl_8038A290;
                M2C_FIELD(var_r29_4, s32 *, 0) = 0;
            }
        }
        var_r28_4 += 1;
        var_r29_4 += 0x30;
    } while (var_r28_4 < 8);
}
