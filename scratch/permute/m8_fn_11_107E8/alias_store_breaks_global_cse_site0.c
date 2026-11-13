#include "types.h"

extern void fn_11_109FC();
extern void fn_11_3BF48();
__declspec(section ".data") extern M2C_UNK lbl_11_rodata_B28;
__declspec(section ".data") extern M2C_UNK lbl_11_rodata_B34;
__declspec(section ".data") extern f32 lbl_11_rodata_B40;
__declspec(section ".data") extern f32 lbl_11_rodata_B44;
__declspec(section ".data") extern f32 lbl_11_rodata_B48;
__declspec(section ".data") extern f32 lbl_11_rodata_B4C;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

u32 fn_11_107E8(u32 arg0, void *arg1, s32 arg2, s32 arg3) {
    s32 sp3C;
    s32 sp38;
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 sp8;
    u32 temp_r3;
    u32 temp_ret;

    u32 spC;
    u32 sp1C;
    temp_ret = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x160U);
    *((s32 *) &temp_r3) = temp_ret;
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, s32 *, 0x100) = arg2;
        fn_8002010C(temp_r3, 4U, M2C_BITWISE(f32, temp_ret), M2C_ERROR(/* Read from unset register $f2 */));
        M2C_FIELD(temp_r3, s8 *, 0xAC) = 2;
        M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0xC000);
        M2C_FIELD(temp_r3, s16 *, 0xF4) = (short) ((int *) (0x6E));
        M2C_FIELD(temp_r3, s32 *, 0xA8) = (int) ((int *) (0x690));
        M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_11_109FC);
        M2C_FIELD(temp_r3, M2C_UNK **, 0xC4) = (int *) (&fn_11_3BF48);
        M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) M2C_FIELD(arg1, f32 *, 0);
        M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) M2C_FIELD(arg1, f32 *, 4);
        M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) M2C_FIELD(arg1, f32 *, 8);
        M2C_FIELD(temp_r3, f32 *, 0x124) = (f32) (lbl_11_rodata_B40 * (lbl_11_rodata_B44 * lbl_80385B08));
        M2C_FIELD(temp_r3, f32 *, 0x104) = (f32) lbl_11_rodata_B48;
        M2C_FIELD(temp_r3, s32 *, 0x108) = arg3;
        if ((s32) M2C_FIELD(temp_r3, s32 *, 0x108) >= 0) {
            sp28 = M2C_FIELD(&lbl_11_rodata_B28, s32 *, 0);
            sp2C = M2C_FIELD(&lbl_11_rodata_B28, s32 *, 4);
            sp30 = M2C_FIELD(&lbl_11_rodata_B28, s32 *, 8);
            fn_800D335C((u32) &sp8, 0U, temp_r3, 0xABU, (u32) &sp28, 0U, 0U, 1U, lbl_11_rodata_B4C);
            M2C_FIELD(temp_r3, s32 *, 0x150) = sp8;
            M2C_FIELD(temp_r3, s32 *, 0x154) = spC;
            sp10 = M2C_FIELD(temp_r3, s32 *, 0x150);
            sp14 = M2C_FIELD(temp_r3, s32 *, 0x154);
            fn_800D2EF8(&sp10, temp_r3 + 0x40);
        } else {
            sp34 = M2C_FIELD(&lbl_11_rodata_B34, s32 *, 0);
            sp38 = M2C_FIELD(&lbl_11_rodata_B34, s32 *, 4);
            sp3C = M2C_FIELD(&lbl_11_rodata_B34, s32 *, 8);
            fn_800D335C((u32) &sp18, 0U, temp_r3, 0xACU, (u32) &sp34, 0U, 0U, 1U, lbl_11_rodata_B4C);
            M2C_FIELD(temp_r3, s32 *, 0x150) = sp18;
            M2C_FIELD(temp_r3, s32 *, 0x154) = sp1C;
            sp20 = M2C_FIELD(temp_r3, s32 *, 0x150);
            sp24 = M2C_FIELD(temp_r3, s32 *, 0x154);
            fn_800D2EF8(&sp20, temp_r3 + 0x40);
        }
    }
    return temp_r3;
}
