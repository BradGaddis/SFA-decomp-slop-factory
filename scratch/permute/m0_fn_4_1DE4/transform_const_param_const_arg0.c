#include "types.h"

__declspec(section ".data") extern f32 lbl_4_rodata_100;
__declspec(section ".data") extern f32 lbl_4_rodata_104;
__declspec(section ".data") extern f32 lbl_4_rodata_108;
__declspec(section ".data") extern f32 lbl_4_rodata_10C;
__declspec(section ".data") extern f32 lbl_4_rodata_110;
__declspec(section ".data") extern f32 lbl_4_rodata_B0;
__declspec(section ".data") extern f32 lbl_4_rodata_BC;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

void fn_4_1DE4(void const *arg0) {
    f32 temp_f0;
    f32 var_f2;
    s32 temp_r0;

    if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1) {
        goto block_19;
    }
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x34);
    if (temp_r0 == 1) {
        goto block_11;
    }
    if (temp_r0 >= 1) {
        goto block_5;
    }
    if (temp_r0 >= 0) {
        goto block_7;
    }
    goto block_18;
block_5:
    if (temp_r0 >= 3) {
        goto block_18;
    }
    goto block_16;
block_7:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x90) != 0) {
        goto block_9;
    }
    fn_8001D398(5);
    M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_4_rodata_100;
    M2C_FIELD(arg0, f32 *, 0x60) = (f32) lbl_4_rodata_100;
    M2C_FIELD(arg0, f32 *, 0x94) = (f32) lbl_4_rodata_104;
    goto block_10;
block_9:
    M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_4_rodata_108;
    M2C_FIELD(arg0, f32 *, 0x60) = (f32) lbl_4_rodata_108;
    M2C_FIELD(arg0, f32 *, 0x94) = (f32) lbl_4_rodata_10C;
block_10:
    fn_80091E9C(0xDE - M2C_FIELD(arg0, s32 *, 0x90), 0U, 0U, 0U, lbl_4_rodata_BC, lbl_4_rodata_B0);
    M2C_FIELD(arg0, f32 *, 0x98) = (f32) lbl_4_rodata_BC;
    M2C_FIELD(arg0, f32 *, 0x70) = (f32) lbl_4_rodata_BC;
    M2C_FIELD(arg0, f32 *, 0x74) = (f32) lbl_4_rodata_BC;
    M2C_FIELD(arg0, f32 *, 0x78) = (f32) lbl_4_rodata_BC;
    M2C_FIELD(arg0, f32 *, 0x7C) = (f32) lbl_4_rodata_B0;
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
block_11:
    var_f2 = lbl_4_rodata_BC;
    M2C_FIELD(arg0, f32 *, 0x7C) = (f32) (M2C_FIELD(arg0, f32 *, 0x7C) + lbl_4_rodata_110);
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x7C);
    if (!(temp_f0 > var_f2)) {
        goto block_13;
    }
    goto block_14;
block_13:
    var_f2 = temp_f0;
block_14:
    M2C_FIELD(arg0, f32 *, 0x7C) = var_f2;
    M2C_FIELD(arg0, f32 *, 0x98) = (f32) (M2C_FIELD(arg0, f32 *, 0x98) - lbl_80385B08);
    if (!(M2C_FIELD(arg0, f32 *, 0x98) < lbl_4_rodata_B0)) {
        goto block_18;
    }
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
    goto block_18;
block_16:
    M2C_FIELD(arg0, f32 *, 0x7C) = (f32) (M2C_FIELD(arg0, f32 *, 0x7C) - lbl_4_rodata_110);
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0x7C) != lbl_4_rodata_B0) {
        goto block_18;
    }
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
    return;
block_18:
    M2C_FIELD(arg0, f32 *, 0x60) = (f32) (M2C_FIELD(arg0, f32 *, 0x60) + M2C_FIELD(arg0, f32 *, 0x94));
    M2C_FIELD(arg0, f32 *, 0x64) = (f32) (M2C_FIELD(arg0, f32 *, 0x64) + M2C_FIELD(arg0, f32 *, 0x94));
block_19:
    return;
}