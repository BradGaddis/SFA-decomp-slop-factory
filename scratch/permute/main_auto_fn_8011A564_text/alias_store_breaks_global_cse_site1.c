#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;
extern const f32 lbl_8038A5D4;
extern f32 lbl_8038A5D8;
extern const f32 lbl_8038A5E8;
extern f32 lbl_8038A5F4;
extern const f32 lbl_8038A5FC;
extern const f32 lbl_8038A610;
extern const f32 lbl_8038A62C;
extern const f32 lbl_8038A670;
extern f32 lbl_8038A678;
extern volatile f32 lbl_8038A698;
extern volatile f32 lbl_8038A6A8;
extern const f32 lbl_8038A6AC;
extern const f32 lbl_8038A6B0;
extern const f32 lbl_8038A6B4;

u32 fn_8011A564(u32 arg0, f32 farg0, f32 farg1, f32 farg2) {
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))

    f32 temp_f0;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f3;
    s32 temp_r3;
    u32 var_r3;

    arg_sp10 = lbl_8038A5D8;
    *((s32 *) &arg_sp18) = lbl_8038A5D8;
    temp_f3 = lbl_8038A5D8 * lbl_80385B08;
    temp_f0 = -(lbl_8038A62C * lbl_80385B08);
    *((s32 *) &arg_sp14) = temp_f0;
    temp_f2 = (f32) temp_f0 * lbl_80385B08;
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + temp_f3);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + temp_f2);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + temp_f3);
    var_r3 = fn_800312A0(arg0 + 0x110, arg0 + 0x80, (u32) &arg_sp10, arg0, lbl_8038A670, temp_f2);
    if ((u16) M2C_FIELD(arg0, u16 *, 8) != 0) {
        goto block_2;
    }
    M2C_FIELD(arg0, f32 *, 0xC8) = (f32) -((lbl_8038A5E8 * lbl_80385B08) - M2C_FIELD(arg0, f32 *, 0xC8));
    goto block_22;
block_2:
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0xC4) != lbl_8038A5D4) {
        goto block_5;
    }
    var_r3 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) var_r3 != 0) {
        goto block_5;
    }
    M2C_FIELD(arg0, u32 *, 0x34) = (u32) (var_r3 + 1);
block_5:
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0xC4) != lbl_8038A5D4) {
        goto block_22;
    }
    temp_r3 = M2C_FIELD(arg0, s32 *, 0x13C);
    if (temp_r3 >= 0x888) {
        goto block_8;
    }
    M2C_FIELD(arg0, s32 *, 0x13C) = (s32) (temp_r3 + (s32) (lbl_8038A5F4 * ((lbl_8038A610 * lbl_80385B08) / lbl_8038A5FC)));
    goto block_9;
block_8:
    M2C_FIELD(arg0, s32 *, 0x13C) = 0x888;
block_9:
    var_r3 = M2C_FIELD(arg0, u32 *, 0x140);
    if ((s32) var_r3 >= 0x438E) {
        goto block_11;
    }
    M2C_FIELD(arg0, u32 *, 0x140) = (u32) (var_r3 + (s32) (lbl_8038A5F4 * ((lbl_8038A6A8 * lbl_80385B08) / lbl_8038A5FC)));
    goto block_12;
block_11:
    M2C_FIELD(arg0, u32 *, 0x140) = 0x438EU;
block_12:
    temp_f2_2 = M2C_FIELD(arg0, f32 *, 0x130);
    if (!(temp_f2_2 > lbl_8038A6AC)) {
        goto block_14;
    }
    M2C_FIELD(arg0, f32 *, 0x130) = (f32) -((lbl_8038A6B0 * lbl_80385B08) - temp_f2_2);
    goto block_15;
block_14:
    M2C_FIELD(arg0, f32 *, 0x130) = (f32) lbl_8038A6AC;
block_15:
    temp_f2_3 = M2C_FIELD(arg0, f32 *, 0x138);
    if (!(temp_f2_3 < lbl_8038A678)) {
        goto block_17;
    }
    M2C_FIELD(arg0, f32 *, 0x138) = (f32) ((lbl_8038A678 * lbl_80385B08) + temp_f2_3);
    goto block_18;
block_17:
    M2C_FIELD(arg0, f32 *, 0x138) = (f32) lbl_8038A678;
block_18:
    temp_f2_4 = M2C_FIELD(arg0, f32 *, 0x134);
    if (!(temp_f2_4 > lbl_8038A698)) {
        goto block_20;
    }
    M2C_FIELD(arg0, f32 *, 0x134) = (f32) -((lbl_8038A6B4 * lbl_80385B08) - temp_f2_4);
    goto block_21;
block_20:
    M2C_FIELD(arg0, f32 *, 0x134) = (f32) lbl_8038A698;
block_21:
    M2C_FIELD(arg0, f32 *, 0xC4) = (f32) (M2C_FIELD(arg0, f32 *, 0xC4) + lbl_80385B08);
block_22:
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0xC8) != lbl_8038A5D8) {
        goto block_24;
    }
    M2C_FIELD(arg0, f32 *, 0xC8) = (f32) lbl_8038A5D8;
    var_r3 = fn_8003CFD0((u32) &lbl_802B2900, arg0);
block_24:
    return var_r3;
}
