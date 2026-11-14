#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8022BA58;
__declspec(section ".data") extern M2C_UNK lbl_802BD430;
extern const f64 lbl_80388100;
extern const f32 lbl_80388108;
extern const f32 lbl_80388110;
extern f32 lbl_8038812C;
extern f64 lbl_80388160;

u32 fn_80077084(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    M2C_UNK sp8;
    f64 var_f7;
    u8 *var_r4;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f7;
    u8 *var_r3;
    s32 var_ctr;

    temp_f0 = __fres(farg0);
    M2C_FIELD(&lbl_802BD430, f32 *, 0) = farg0;
    temp_f7 = __fres(farg1);
    M2C_FIELD(&lbl_802BD430, f32 *, 8) = temp_f0;
    M2C_FIELD(&lbl_802BD430, f32 *, 4) = farg1;
    M2C_FIELD(&lbl_802BD430, f32 *, 0xC) = temp_f7;
    temp_f1 = (farg0 * farg0) + (farg1 * farg1);
    if (lbl_80388108 == temp_f1) {
        var_f7 = lbl_80388100;
    } else {
        var_f7 = (f64) temp_f1 * __frsqrte(temp_f1);
    }
    temp_f0_2 = __fres(farg4);
    M2C_FIELD(&lbl_802BD430, f32 *, 0x14) = farg2;
    M2C_FIELD(&lbl_802BD430, s16 *, 0x42E) = 1;
    M2C_FIELD(&lbl_802BD430, s16 *, 0x430) = 1;
    M2C_FIELD(&lbl_802BD430, s16 *, 0x432) = 0;
    M2C_FIELD(&lbl_802BD430, f32 *, 0x418) = (f32) lbl_80388108;
    M2C_FIELD(&lbl_802BD430, f32 *, 0x41C) = (f32) lbl_80388108;
    M2C_FIELD(&lbl_802BD430, f32 *, 0x10) = (f32) ((lbl_80388160 * var_f7) + (f64) (lbl_8038812C * farg3));
    M2C_FIELD(&lbl_802BD430, f32 *, 0x420) = farg4;
    M2C_FIELD(&lbl_802BD430, f32 *, 0x424) = temp_f0_2;
    M2C_FIELD(&lbl_802BD430, f32 *, 0x428) = farg3;
    M2C_FIELD(&lbl_802BD430, s16 *, 0x42C) = 0;
    M2C_FIELD(&lbl_802BD430, s32 *, 0x434) = 0x100010EE;
    M2C_FIELD(&lbl_802BD430, M2C_UNK **, 0x47C) = &lbl_8022BA58;
    M2C_FIELD(&lbl_802BD430, s16 *, 0x440) = (s16) M2C_FIELD(&lbl_8022BA58, s16 *, 0);
    M2C_FIELD(&lbl_802BD430, s16 *, 0x442) = (s16) M2C_FIELD(&lbl_8022BA58, s16 *, 2);
    M2C_FIELD(&lbl_802BD430, s16 *, 0x444) = (s16) M2C_FIELD(&lbl_8022BA58, s16 *, 4);
    M2C_FIELD(&lbl_802BD430, f32 *, 0x448) = (f32) M2C_FIELD(&lbl_8022BA58, f32 *, 8);
    M2C_FIELD(&lbl_802BD430, s16 *, 0x44C) = (s16) M2C_FIELD(&lbl_8022BA58, s16 *, 0xC);
    M2C_FIELD(&lbl_802BD430, s16 *, 0x44E) = (s16) M2C_FIELD(&lbl_8022BA58, s16 *, 0xE);
    M2C_FIELD(&lbl_802BD430, s16 *, 0x450) = (s16) M2C_FIELD(&lbl_8022BA58, s16 *, 0x10);
    M2C_FIELD(&lbl_802BD430, f32 *, 0x454) = (f32) M2C_FIELD(&lbl_8022BA58, f32 *, 0x14);
    M2C_FIELD(&lbl_802BD430, s16 *, 0x458) = (s16) M2C_FIELD(&lbl_8022BA58, s16 *, 0x18);
    M2C_FIELD(&lbl_802BD430, s16 *, 0x45A) = (s16) M2C_FIELD(&lbl_8022BA58, s16 *, 0x1A);
    M2C_FIELD(&lbl_802BD430, s16 *, 0x45C) = (s16) M2C_FIELD(&lbl_8022BA58, s16 *, 0x1C);
    M2C_FIELD(&lbl_802BD430, f32 *, 0x460) = (f32) M2C_FIELD(&lbl_8022BA58, f32 *, 0x20);
    M2C_FIELD(&lbl_802BD430, s16 *, 0x464) = (s16) M2C_FIELD(&lbl_8022BA58, s16 *, 0x24);
    M2C_FIELD(&lbl_802BD430, s16 *, 0x466) = (s16) M2C_FIELD(&lbl_8022BA58, s16 *, 0x26);
    M2C_FIELD(&lbl_802BD430, s16 *, 0x468) = (s16) M2C_FIELD(&lbl_8022BA58, s16 *, 0x28);
    M2C_FIELD(&lbl_802BD430, f32 *, 0x46C) = (f32) M2C_FIELD(&lbl_8022BA58, f32 *, 0x2C);
    M2C_FIELD(&lbl_802BD430, s16 *, 0x470) = (s16) M2C_FIELD(&lbl_8022BA58, s16 *, 0x30);
    M2C_FIELD(&lbl_802BD430, s16 *, 0x472) = (s16) M2C_FIELD(&lbl_8022BA58, s16 *, 0x32);
    M2C_FIELD(&lbl_802BD430, s16 *, 0x474) = (s16) M2C_FIELD(&lbl_8022BA58, s16 *, 0x34);
    M2C_FIELD(&lbl_802BD430, f32 *, 0x478) = (f32) M2C_FIELD(&lbl_8022BA58, f32 *, 0x38);
    fn_8017B684(0x100010EE, (u8 *)&lbl_802BD430 + 0x438, (u8 *)&lbl_802BD430 + 0x43C, &sp8);
    var_r3 = (u8 *)(&lbl_802BD430);
    var_r4 = (u8 *)(&lbl_802BD430);
    u32* p = (u32*)((void*)0);
for (var_ctr = 0; var_ctr < 4; var_ctr++) {
(?P<body>)(?P<tail>})
    return (u32) var_r3;
}
