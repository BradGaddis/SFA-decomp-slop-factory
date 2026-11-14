#include "types.h"




#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8017B684(M2C_UNK, void *, void *, void *);

__declspec(section ".data") extern M2C_UNK lbl_8022BA58;
__declspec(section ".data") extern M2C_UNK lbl_802BD430;
extern "C" const f64 lbl_80388100;
extern "C" const f32 lbl_80388108;
extern "C" const f32 lbl_80388110;
extern "C" f32 lbl_8038812C;
extern "C" f64 lbl_80388160;

extern "C" u32 fn_80077084(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    M2C_UNK sp8;
    M2C_UNK *var_r3;
    M2C_UNK *var_r4;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f7;
    f64 var_f7;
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
    fn_8017B684(0x100010EE,(void *)((void *)((u8 *)&lbl_802BD430 + 0x438)),(void *)((void *)((u8 *)&lbl_802BD430 + 0x43C)),(void *)((void *)(&sp8)));
    var_r3 = &lbl_802BD430;
    var_r4 = &lbl_802BD430;
    for (var_ctr = 0; var_ctr < 4; var_ctr++) {
        M2C_FIELD(var_r3, f32 *, 0x18) = (f32) lbl_80388108;
        M2C_FIELD(var_r4, f32 *, 0x118) = (f32) lbl_80388108;
        M2C_FIELD(var_r4, f32 *, 0x11C) = (f32) lbl_80388110;
        M2C_FIELD(var_r4, f32 *, 0x120) = (f32) lbl_80388108;
        M2C_FIELD(var_r3, f32 *, 0x1C) = (f32) lbl_80388108;
        M2C_FIELD(var_r4, f32 *, 0x124) = (f32) lbl_80388108;
        M2C_FIELD(var_r4, f32 *, 0x128) = (f32) lbl_80388110;
        M2C_FIELD(var_r4, f32 *, 0x12C) = (f32) lbl_80388108;
        M2C_FIELD(var_r3, f32 *, 0x20) = (f32) lbl_80388108;
        M2C_FIELD(var_r4, f32 *, 0x130) = (f32) lbl_80388108;
        M2C_FIELD(var_r4, f32 *, 0x134) = (f32) lbl_80388110;
        M2C_FIELD(var_r4, f32 *, 0x138) = (f32) lbl_80388108;
        M2C_FIELD(var_r3, f32 *, 0x24) = (f32) lbl_80388108;
        M2C_FIELD(var_r4, f32 *, 0x13C) = (f32) lbl_80388108;
        M2C_FIELD(var_r4, f32 *, 0x140) = (f32) lbl_80388110;
        M2C_FIELD(var_r4, f32 *, 0x144) = (f32) lbl_80388108;
        M2C_FIELD(var_r3, f32 *, 0x28) = (f32) lbl_80388108;
        M2C_FIELD(var_r4, f32 *, 0x148) = (f32) lbl_80388108;
        M2C_FIELD(var_r4, f32 *, 0x14C) = (f32) lbl_80388110;
        M2C_FIELD(var_r4, f32 *, 0x150) = (f32) lbl_80388108;
        M2C_FIELD(var_r3, f32 *, 0x2C) = (f32) lbl_80388108;
        M2C_FIELD(var_r4, f32 *, 0x154) = (f32) lbl_80388108;
        M2C_FIELD(var_r4, f32 *, 0x158) = (f32) lbl_80388110;
        M2C_FIELD(var_r4, f32 *, 0x15C) = (f32) lbl_80388108;
        M2C_FIELD(var_r3, f32 *, 0x30) = (f32) lbl_80388108;
        M2C_FIELD(var_r4, f32 *, 0x160) = (f32) lbl_80388108;
        M2C_FIELD(var_r4, f32 *, 0x164) = (f32) lbl_80388110;
        M2C_FIELD(var_r4, f32 *, 0x168) = (f32) lbl_80388108;
        M2C_FIELD(var_r3, f32 *, 0x34) = (f32) lbl_80388108;
        M2C_FIELD(var_r4, f32 *, 0x16C) = (f32) lbl_80388108;
        M2C_FIELD(var_r4, f32 *, 0x170) = (f32) lbl_80388110;
        M2C_FIELD(var_r4, f32 *, 0x174) = (f32) lbl_80388108;
        M2C_FIELD(var_r3, f32 *, 0x38) = (f32) lbl_80388108;
        M2C_FIELD(var_r4, f32 *, 0x178) = (f32) lbl_80388108;
        M2C_FIELD(var_r4, f32 *, 0x17C) = (f32) lbl_80388110;
        M2C_FIELD(var_r4, f32 *, 0x180) = (f32) lbl_80388108;
        M2C_FIELD(var_r3, f32 *, 0x3C) = (f32) lbl_80388108;
        M2C_FIELD(var_r4, f32 *, 0x184) = (f32) lbl_80388108;
        M2C_FIELD(var_r4, f32 *, 0x188) = (f32) lbl_80388110;
        M2C_FIELD(var_r4, f32 *, 0x18C) = (f32) lbl_80388108;
        M2C_FIELD(var_r3, f32 *, 0x40) = (f32) lbl_80388108;
        M2C_FIELD(var_r4, f32 *, 0x190) = (f32) lbl_80388108;
        M2C_FIELD(var_r4, f32 *, 0x194) = (f32) lbl_80388110;
        M2C_FIELD(var_r4, f32 *, 0x198) = (f32) lbl_80388108;
        M2C_FIELD(var_r3, f32 *, 0x44) = (f32) lbl_80388108;
        M2C_FIELD(var_r4, f32 *, 0x19C) = (f32) lbl_80388108;
        M2C_FIELD(var_r4, f32 *, 0x1A0) = (f32) lbl_80388110;
        M2C_FIELD(var_r4, f32 *, 0x1A4) = (f32) lbl_80388108;
        M2C_FIELD(var_r3, f32 *, 0x48) = (f32) lbl_80388108;
        M2C_FIELD(var_r4, f32 *, 0x1A8) = (f32) lbl_80388108;
        M2C_FIELD(var_r4, f32 *, 0x1AC) = (f32) lbl_80388110;
        M2C_FIELD(var_r4, f32 *, 0x1B0) = (f32) lbl_80388108;
        M2C_FIELD(var_r3, f32 *, 0x4C) = (f32) lbl_80388108;
        M2C_FIELD(var_r4, f32 *, 0x1B4) = (f32) lbl_80388108;
        M2C_FIELD(var_r4, f32 *, 0x1B8) = (f32) lbl_80388110;
        M2C_FIELD(var_r4, f32 *, 0x1BC) = (f32) lbl_80388108;
        M2C_FIELD(var_r3, f32 *, 0x50) = (f32) lbl_80388108;
        M2C_FIELD(var_r4, f32 *, 0x1C0) = (f32) lbl_80388108;
        M2C_FIELD(var_r4, f32 *, 0x1C4) = (f32) lbl_80388110;
        M2C_FIELD(var_r4, f32 *, 0x1C8) = (f32) lbl_80388108;
        M2C_FIELD(var_r3, f32 *, 0x54) = (f32) lbl_80388108;
        var_r3 += 0x40;
        M2C_FIELD(var_r4, f32 *, 0x1CC) = (f32) lbl_80388108;
        M2C_FIELD(var_r4, f32 *, 0x1D0) = (f32) lbl_80388110;
        M2C_FIELD(var_r4, f32 *, 0x1D4) = (f32) lbl_80388108;
        var_r4 = (u8 *) var_r4 + 0xC0;
    }
    return (u32) var_r3;
}
