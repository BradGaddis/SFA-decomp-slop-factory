#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8001CDA4();

__declspec(section ".data") extern M2C_UNK lbl_80223560;
__declspec(section ".data") extern M2C_UNK lbl_8022A350;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802BD0B0;
__declspec(section ".data") extern M2C_UNK lbl_802BD0D8;
extern "C" f32 lbl_80385B00;
extern "C" s32 lbl_80385B04;
extern "C" u32 lbl_80385B30;
extern "C" u32 lbl_80385B34;
extern "C" s32 lbl_80385DCC;
extern "C" f32 lbl_80385DE0;
extern "C" s32 lbl_80385DE4;
extern "C" u8 lbl_80385E30;
extern "C" f32 lbl_80385E34;
extern "C" s32 lbl_80385E38;
extern "C" s32 lbl_80385E44;
extern "C" s16 lbl_80385E6A;
extern "C" const f32 lbl_80387DE8;
extern "C" const f32 lbl_80387DEC;
extern "C" const f32 lbl_80387E28;
extern "C" const f32 lbl_80387E68;
extern "C" const f32 lbl_80387EC8;
extern "C" const f32 lbl_80387FA8;
extern "C" const f32 lbl_80387FAC;
extern "C" const f32 lbl_80387FB0;
extern "C" f32 lbl_80387FB4;
extern "C" f32 lbl_80387FB8;

extern "C" u32 fn_80071288(f32 farg0, f32 farg1, f32 farg2, M2C_UNK *arg1) {
    M2C_UNK (*temp_r12)(M2C_UNK *);
    M2C_UNK *var_r4;
    f32 temp_f2;
    f32 var_f2;
    f32 temp_f3;
    u32 var_r5;

    var_r4 = arg1;
    if (a = (s32) lbl_80385E44;   /* once, before the first call that uses it */ != 0) {
        goto block_18;
    }
    if (fn_8001CDA4() != 0) {
        goto block_17;
    }
    var_r5 = lbl_80385B30;
    if ((u32) lbl_80385B34 <= var_r5) {
        goto block_4;
    }
    var_r5 = lbl_80385B34;
block_4:
  var_f2 = (lbl_80387EC8 * (f32) var_r5) / (f32) (*(u32 *)0x800000F8 / 240);
     var_r4 = (M2C_UNK *)0x43300000;
    if (!(lbl_80385B00 > lbl_80387DE8)) {
        goto block_6;
    }
    var_f2 -= lbl_80387E68;
block_6:
    temp_f3 = var_f2 - lbl_80387FA8;
    if (!(temp_f3 > lbl_80387DEC)) {
        goto block_9;
    }
    if (!(lbl_80385DE0 > lbl_80387E28)) {
        goto block_9;
    }
    lbl_80385DE0 = -((lbl_80387FAC * temp_f3) - lbl_80385DE0);
block_9:
    temp_f2 = lbl_80387FB0 - var_f2;
    if (!(temp_f2 > lbl_80387DEC)) {
        goto block_12;
    }
    if (!(lbl_80385DE0 < lbl_80387FB4)) {
        goto block_12;
    }
    lbl_80385DE0 += lbl_80387FAC * temp_f2;
block_12:
    if (!(lbl_80385DE0 < lbl_80387FB8)) {
        goto block_14;
    }
    lbl_80385DE0 = lbl_80387FB8;
block_14:
    if (!(lbl_80385DE0 > lbl_80387FB4)) {
        goto block_16;
    }
    lbl_80385DE0 = lbl_80387FB4;
block_16:
    lbl_80385E38 = 0;
    goto block_19;
block_17:
    var_r4 = &lbl_80223560;
    lbl_80385E38 = 1;
    lbl_80385DE0 = M2C_FIELD(((u8 *)&lbl_80223560 + (M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) * 0x14)), f32 *, 0x10);
    goto block_19;
block_18:
    lbl_80385E44 -= 1;
    lbl_80385DE0 = lbl_80387DE8;
    lbl_80385E38 = 0;
block_19:
    if ((s8) lbl_80385E30 == 0) {
        goto block_21;
    }
    var_r4 = &lbl_802BD0B0;
    M2C_FIELD(&lbl_802BD0B0, f32 *, 0) = (f32) lbl_80387DEC;
    M2C_FIELD(&lbl_802BD0D8, s16 *, 0) = 0;
    M2C_FIELD(&lbl_802BD0B0, f32 *, 4) = (f32) lbl_80387DEC;
    M2C_FIELD(&lbl_802BD0D8, s16 *, 2) = 0;
    M2C_FIELD(&lbl_802BD0B0, f32 *, 8) = (f32) lbl_80387DEC;
    M2C_FIELD(&lbl_802BD0D8, s16 *, 4) = 0;
    M2C_FIELD(&lbl_802BD0B0, f32 *, 0xC) = (f32) lbl_80387DEC;
    M2C_FIELD(&lbl_802BD0D8, s16 *, 6) = 0;
    M2C_FIELD(&lbl_802BD0B0, f32 *, 0x10) = (f32) lbl_80387DEC;
    M2C_FIELD(&lbl_802BD0D8, s16 *, 8) = 0;
    M2C_FIELD(&lbl_802BD0B0, f32 *, 0x14) = (f32) lbl_80387DEC;
    M2C_FIELD(&lbl_802BD0D8, s16 *, 0xA) = 0;
    M2C_FIELD(&lbl_802BD0B0, f32 *, 0x18) = (f32) lbl_80387DEC;
    M2C_FIELD(&lbl_802BD0D8, s16 *, 0xC) = 0;
    M2C_FIELD(&lbl_802BD0B0, f32 *, 0x1C) = (f32) lbl_80387DEC;
    M2C_FIELD(&lbl_802BD0D8, s16 *, 0xE) = 0;
    M2C_FIELD(&lbl_802BD0B0, f32 *, 0x20) = (f32) lbl_80387DEC;
    M2C_FIELD(&lbl_802BD0D8, s16 *, 0x10) = 0;
    M2C_FIELD(&lbl_802BD0B0, f32 *, 0x24) = (f32) lbl_80387DEC;
    M2C_FIELD(&lbl_802BD0D8, s16 *, 0x12) = 0;
block_21:
    temp_r12 = (int (*)(int *)) (*((u8 *)&lbl_8022A350 + (lbl_80385DCC * 4)));
    lbl_80385E34 = lbl_80387DE8;
    if (temp_r12 == NULL) {
        goto block_23;
    }
    temp_r12(var_r4);
block_23:
    lbl_80385E30 = 0;
    lbl_80385DE4 += lbl_80385B04;
    lbl_80385E6A = 0;
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) != 0x2D) {
        goto block_26;
    }
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) < 3U) {
        goto block_26;
    }
    lbl_80385E6A = 1;
block_26:
    return (u32) &lbl_802A2B60;
}
