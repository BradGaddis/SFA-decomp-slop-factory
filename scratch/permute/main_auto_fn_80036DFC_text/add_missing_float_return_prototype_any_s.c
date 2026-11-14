#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern f32 lbl_80385B08;
extern f32 lbl_80385D08;
extern u8 lbl_80385D0C;
extern f32 lbl_80385D10;
extern u8 lbl_80385D14;
extern f32 lbl_80385D18;
extern u8 lbl_80385D1C;
extern s32 lbl_80385D20;
extern u8 lbl_80385D24;
extern const f32 lbl_8038736C;
extern const f32 lbl_80387370;
extern f32 lbl_80387380;
extern f32 lbl_8038738C;
extern const f32 lbl_80387398;
extern const f32 lbl_803873AC;
extern const f32 lbl_803873B0;
extern const f32 lbl_803873B8;
extern f32 lbl_80387404;
extern f32 lbl_80387408;
extern f32 lbl_8038740C;
extern const f32 lbl_80387410;

void fn_80036DFC(f32 farg0, f32 farg1, f32 farg2) {
    u8 sp_frame[64] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x8))
#define arg_sp10 (*(M2C_UNK *)(sp_frame + 0x8))
#define arg_sp30 (*(f32 *)(sp_frame + 0x28))
#define arg_sp34 (*(f32 *)(sp_frame + 0x2C))
#define arg_sp4C (*(f32 *)(sp_frame + 0x44))

    f32 var_f3;
    f32 __attribute__((aligned(16))) var_f2;
    f32 __attribute__((aligned(16))) var_f1;

    if ((s8) lbl_80385D0C == 0) {
        lbl_80385D0C = 1;
        lbl_80385D08 = lbl_80387370;
    }
    if ((s8) lbl_80385D14 == 0) {
        lbl_80385D14 = 1;
        lbl_80385D10 = lbl_803873AC;
    }
    if ((s8) lbl_80385D1C == 0) {
        lbl_80385D1C = 1;
        lbl_80385D18 = lbl_80387380;
    }
    if ((s8) lbl_80385D24 == 0) {
        lbl_80385D20 = 0;
        lbl_80385D24 = 1;
    }
    if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) == 4) || ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) == 5)) {
        if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1)) {
            var_f2 = lbl_80385B08 + lbl_80385D08;
            lbl_80385D08 = var_f2;
            lbl_80385D20 = (lbl_80385D20 + 1) % 10;
            if (var_f2 > lbl_80387398) {
                var_f2 = lbl_80387370;
            }
            var_f3 = lbl_80385D10 + lbl_80385B08;
            lbl_80385D08 = var_f2;
            lbl_80385D10 = var_f3;
            if (var_f3 > lbl_80387398) {
                var_f3 = lbl_80387370;
            }
            var_f1 = lbl_80385D18 + lbl_80385B08;
            lbl_80385D10 = var_f3;
            lbl_80385D18 = var_f1;
            if (var_f1 > lbl_80387398) {
                var_f1 = lbl_80387370;
            }
            lbl_80385D18 = var_f1;
        }
        if ((s32) lbl_80385D20 < 7) {
            fn_800FADE0(lbl_80387404, lbl_80387408, lbl_8038736C, lbl_8038740C, lbl_8038738C);
            fn_8016F89C((u32) &arg_sp10);
            fn_800FADE0(lbl_80387410, lbl_80387408, lbl_8038736C, lbl_803873B8, lbl_803873B8);
            arg_sp34 = lbl_80385D08;
            arg_sp30 = lbl_80385D08;
            arg_sp4C = fn_8015EFD0((s32) (lbl_803873B0 * (lbl_80385D08 / lbl_80387398)));
            fn_8016F89C((u32) &arg_sp10);
            arg_sp34 = lbl_80385D10;
            arg_sp30 = lbl_80385D10;
            /* add `extern f32 fn_8015EFD0(s32);` at file scope if retail shows a bare `bl` with no conversion */
            arg_sp4C = fn_8015EFD0((s32) (lbl_803873B0 * (lbl_80385D10 / lbl_80387398)));
            fn_8016F89C((u32) &arg_sp10);
            arg_sp34 = lbl_80385D18;
            arg_sp30 = lbl_80385D18;
            arg_sp4C = fn_8015EFD0((s32) (lbl_803873B0 * (lbl_80385D18 / lbl_80387398)));
            fn_8016F89C((u32) &arg_sp10);
        }
        if ((s32) lbl_80385D20 == 0) {
            fn_80091E9C(0xA3U, 0U, 0U, 0U, lbl_80387380, lbl_80387370);
        }
    }
}
