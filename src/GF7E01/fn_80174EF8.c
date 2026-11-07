#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FA1B0;
__declspec(section ".data") extern M2C_UNK lbl_802FA170;
__declspec(section ".data") extern M2C_UNK lbl_802FB018;
extern f32 lbl_80386900;
extern f32 lbl_80386904;
extern f32 lbl_80386910;
extern f32 lbl_80386914;
extern f32 lbl_80386918;
extern f32 lbl_8038691C;
extern const f32 lbl_8038ADC8;
extern const f32 lbl_8038ADCC;
extern const f32 lbl_8038ADD0;
extern f32 lbl_8038ADD4;
extern f32 lbl_8038ADD8;
void fn_8013B230(M2C_UNK *, f32, f32, f32, f32, f32, f32);
void fn_80175050(f32, f32);
void fn_80174EF8(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    f32 v0, v3, v5, v7;
    if (lbl_80386904 == lbl_80386900) {
        lbl_80386904 = lbl_8038ADCC;
        lbl_80386900 = lbl_8038ADD0;
    }
    fn_8013B230(&lbl_802FA1B0, lbl_80386918, lbl_80386918 + lbl_80386910, lbl_8038691C,
                lbl_8038691C + lbl_80386914, -lbl_80386904, -lbl_80386900);
    fn_8013B230(&lbl_802FA170, lbl_8038ADC8, (f32) M2C_FIELD(&lbl_802FB018, u32 *, 4),
                lbl_8038ADC8, (f32) M2C_FIELD(&lbl_802FB018, u32 *, 0), lbl_8038ADC8,
                lbl_8038ADD4);
    fn_80175050(lbl_80386904, lbl_80386900);
    v0 = M2C_FIELD(&lbl_802FA1B0, f32 *, 0) * farg0;
    v5 = M2C_FIELD(&lbl_802FA1B0, f32 *, 0x14) * farg2;
    v3 = -((lbl_8038ADD8 * farg1) - M2C_FIELD(&lbl_802FA1B0, f32 *, 0xC));
    v7 = (lbl_8038ADD8 * farg3) + M2C_FIELD(&lbl_802FA1B0, f32 *, 0x1C);
    M2C_FIELD(&lbl_802FA1B0, f32 *, 0) = v0;
    M2C_FIELD(&lbl_802FA1B0, f32 *, 0x14) = v5;
    M2C_FIELD(&lbl_802FA1B0, f32 *, 0xC) = v3;
    M2C_FIELD(&lbl_802FA1B0, f32 *, 0x1C) = v7;
}
