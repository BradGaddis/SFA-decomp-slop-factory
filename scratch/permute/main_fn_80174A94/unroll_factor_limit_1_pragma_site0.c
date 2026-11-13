#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FA0A0;
__declspec(section ".data") extern M2C_UNK lbl_802FB018;
extern u32 lbl_80385790;
extern u32 lbl_803869C4;
extern M2C_UNK lbl_803869C8;
extern const f32 lbl_8038ADB8;

void fn_80174A94(u32 arg0, f32 farg0, f32 farg1, f32 farg2, s32 arg1, s32 arg2, s32 arg3, s32 arg7) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 var_r10;
    u32 temp_r31;

    var_r10 = arg7;
    temp_r0 = arg0 & 0x300;
    M2C_FIELD(&lbl_802FB018, s32 *, 0x14) = (s32) ((arg0 >> 4U) & 3);
    M2C_FIELD(&lbl_802FB018, s32 *, 0x18) = arg1;
    M2C_FIELD(&lbl_802FB018, s32 *, 0x1C) = arg3;
    M2C_FIELD(&lbl_802FB018, s32 *, 0x20) = arg2;
    if (temp_r0 == 0x100) {
        goto block_7;
    }
    if (temp_r0 >= 0x100) {
        goto block_4;
    }
    if (temp_r0 == 0) {
        goto block_6;
    }
    goto block_9;
block_4:
    if (temp_r0 == 0x200) {
        goto block_8;
    }
    goto block_9;
block_6:
    M2C_FIELD(&lbl_802FB018, u32 *, 0) = 0x140U;
    goto block_9;
block_7:
    M2C_FIELD(&lbl_802FB018, u32 *, 0) = 0x280U;
    goto block_9;
block_8:
    M2C_FIELD(&lbl_802FB018, u32 *, 0) = 0x200U;
block_9:
    temp_r0_2 = arg0 & 0xC00;
    if (temp_r0_2 == 0x800) {
        goto block_19;
    }
    if (temp_r0_2 >= 0x800) {
        goto block_15;
    }
    if (temp_r0_2 == 0x400) {
        goto block_18;
    }
    if (temp_r0_2 >= 0x400) {
        goto block_21;
    }
    if (temp_r0_2 == 0) {
        goto block_17;
    }
    goto block_21;
block_15:
    if (temp_r0_2 == 0xC00) {
        goto block_20;
    }
    goto block_21;
block_17:
    var_r10 = 0xE0;
    M2C_FIELD(&lbl_802FB018, u32 *, 4) = 0xE0U;
    goto block_21;
block_18:
    var_r10 = 0x1E0;
    M2C_FIELD(&lbl_802FB018, u32 *, 4) = 0x1C0U;
    goto block_21;
block_19:
    var_r10 = 0x200;
    M2C_FIELD(&lbl_802FB018, u32 *, 4) = 0x1C0U;
    goto block_21;
block_20:
    var_r10 = 0x240;
    M2C_FIELD(&lbl_802FB018, u32 *, 4) = 0x1C0U;
block_21:
    temp_r31 = (((u16) M2C_FIELD(&lbl_802FB018, u32 *, 0) + 0xF) & 0xFFF0) * var_r10 * 2;
    M2C_FIELD(&lbl_802FA0A0, f32 *, 0) = (f32) (lbl_8038ADB8 - (f32) ((u32) M2C_FIELD(&lbl_802FB018, u32 *, 0) >> 1U));
    M2C_FIELD(&lbl_802FA0A0, f32 *, 4) = (f32) (lbl_8038ADB8 - (f32) ((u32) M2C_FIELD(&lbl_802FB018, u32 *, 4) >> 1U));
    M2C_FIELD(&lbl_802FA0A0, f32 *, 8) = (f32) M2C_FIELD(&lbl_802FB018, u32 *, 0);
    M2C_FIELD(&lbl_802FA0A0, f32 *, 0xC) = (f32) M2C_FIELD(&lbl_802FB018, u32 *, 4);
    M2C_FIELD(&lbl_803869C8, u32 *, 0) = fn_8012E820(lbl_80385790, temp_r31);
    M2C_FIELD(&lbl_803869C8, u32 *, 4) = fn_8012E820(lbl_80385790, temp_r31);
    lbl_803869C4 = M2C_FIELD(&lbl_803869C8, u32 *, 0);
    fn_80176068();
    return;
}