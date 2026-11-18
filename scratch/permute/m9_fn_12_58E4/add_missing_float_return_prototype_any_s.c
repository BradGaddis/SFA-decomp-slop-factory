#include "types.h"

extern void fn_12_5CB4();
extern void fn_12_5CE0();
extern void fn_12_5EC0();
__declspec(section ".data") extern f32 lbl_12_rodata_234;
__declspec(section ".data") extern f32 lbl_12_rodata_23C;
__declspec(section ".data") extern f32 lbl_12_rodata_240;
__declspec(section ".data") extern f32 lbl_12_rodata_250;
__declspec(section ".data") extern const f32 lbl_12_rodata_254;
__declspec(section ".data") extern f32 lbl_12_rodata_2D4;
__declspec(section ".data") extern f32 lbl_12_rodata_304;
__declspec(section ".data") extern f32 lbl_12_rodata_308;
__declspec(section ".data") extern f32 lbl_12_rodata_30C;
extern M2C_UNK lbl_802B2900;
extern volatile f32 lbl_80385B08;

    extern M2C_UNK fn_801239BC;
u32 fn_12_58E4(s32 arg0, s32 arg1, void *arg2, s32 arg3, s8 arg4) {
    s32 temp_r0;
    u32 temp_r3;
    u32 temp_ret;

    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x1B0);
    temp_r3 = temp_ret;
    if (temp_r3 != 0) {
        fn_8002010C(temp_r3, 4U, (*( f32 *)(void *)&(temp_ret)));
        M2C_FIELD(temp_r3, s16 *, 0xC8) = 0x100;
        M2C_FIELD(temp_r3, u32 (**)(void *, void *, void *), 0xC4) = (unsigned int (*)(void *, void *, void *)) (fn_801239BC);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_12_5CE0);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = (int *) (&fn_12_5CB4);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *) (&fn_12_5EC0);
        M2C_FIELD(temp_r3, s16 *, 0x100) = 0x9000;
        M2C_FIELD(temp_r3, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3, u8 *, 0xB0) | 0x80);
        M2C_FIELD(temp_r3, s32 *, 0xA8) = arg1;
        M2C_FIELD(temp_r3, f32 *, 0xF0) = (f32) lbl_12_rodata_254;
        M2C_FIELD(temp_r3, u32 *, 0x34) = -1U;
        M2C_FIELD(temp_r3, s8 *, 0x1A0) = arg4;
        if (!(!(arg1 == 0x16B1))) {
            fn_8001F4C0((void *) temp_r3, 0x190);
            M2C_FIELD(temp_r3, s16 *, 0xE4) = 1;
            M2C_FIELD(temp_r3, u32 *, 0x34) = fn_80067D2C(0x229U, temp_r3, 0U, temp_r3 + 0x40, 0x1801U);
        } else {
            fn_8001F4C0((void *) temp_r3, 0x3C);
            M2C_FIELD(temp_r3, s16 *, 0xE4) = 1;
        }
        M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) M2C_FIELD(arg2, f32 *, 0);
        M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) M2C_FIELD(arg2, f32 *, 4);
        M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) M2C_FIELD(arg2, f32 *, 8);
        M2C_FIELD(temp_r3, s32 *, 0x90) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x94) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x98) = 0;
        temp_r0 = M2C_FIELD(temp_r3, s32 *, 0xA8);
        if (!(temp_r0 < 0x16AB)) {
            if (temp_r0 != 0x16B1) {

            }
block_14:
            M2C_FIELD(temp_r3, f32 *, 0x164) = (f32) lbl_12_rodata_234;
            M2C_FIELD(temp_r3, f32 *, 0x168) = (f32) lbl_12_rodata_234;
            M2C_FIELD(temp_r3, f32 *, 0x16C) = (f32) lbl_12_rodata_2D4;
            M2C_FIELD(temp_r3, f32 *, 0x170) = (f32) lbl_12_rodata_234;
            M2C_FIELD(temp_r3, f32 *, 0x174) = (f32) lbl_12_rodata_234;
            M2C_FIELD(temp_r3, f32 *, 0x178) = (f32) lbl_12_rodata_308;
        } else {
            if (temp_r0 < 0x16A4) {
                if (temp_r0 < 0x16A0) {
                    goto block_14;
                }
                M2C_FIELD(temp_r3, f32 *, 0x164) = (f32) lbl_12_rodata_234;
                M2C_FIELD(temp_r3, f32 *, 0x168) = (f32) lbl_12_rodata_23C;
                M2C_FIELD(temp_r3, f32 *, 0x16C) = (f32) lbl_12_rodata_2D4;
                M2C_FIELD(temp_r3, f32 *, 0x170) = (f32) lbl_12_rodata_234;
                M2C_FIELD(temp_r3, f32 *, 0x174) = (f32) lbl_12_rodata_304;
                M2C_FIELD(temp_r3, f32 *, 0x178) = (f32) lbl_12_rodata_308;
            } else {
                if (temp_r0 < 0x16A7) {
                    goto block_14;
                }
                M2C_FIELD(temp_r3, f32 *, 0x164) = (f32) lbl_12_rodata_23C;
                M2C_FIELD(temp_r3, f32 *, 0x168) = (f32) lbl_12_rodata_234;
                M2C_FIELD(temp_r3, f32 *, 0x16C) = (f32) lbl_12_rodata_2D4;
                M2C_FIELD(temp_r3, f32 *, 0x170) = (f32) lbl_12_rodata_304;
                M2C_FIELD(temp_r3, f32 *, 0x174) = (f32) lbl_12_rodata_234;
                M2C_FIELD(temp_r3, f32 *, 0x178) = (f32) lbl_12_rodata_308;
            }
        }
        M2C_FIELD(temp_r3, f32 *, 0x158) = (f32) lbl_12_rodata_234;
        M2C_FIELD(temp_r3, f32 *, 0x15C) = (f32) lbl_12_rodata_234;
        M2C_FIELD(temp_r3, f32 *, 0x160) = (f32) lbl_12_rodata_234;
        M2C_FIELD(temp_r3, s32 *, 0x17C) = (s32) (temp_r3 + 0x40);
        M2C_FIELD(temp_r3, f32 *, 0x188) = (f32) ((f32) fn_80015AFC(3) / lbl_12_rodata_30C);
        M2C_FIELD(temp_r3, f32 *, 0x18C) = (f32) lbl_80385B08;
        M2C_FIELD(temp_r3, f32 *, 0x190) = (f32) lbl_12_rodata_240;
        M2C_FIELD(temp_r3, s8 *, 0x198) = 0xC8;
        M2C_FIELD(temp_r3, s8 *, 0x199) = 0x7F;
        M2C_FIELD(temp_r3, s8 *, 0x19A) = 0x2F;
        M2C_FIELD(temp_r3, s8 *, 0x19B) = 0xFF;
        M2C_FIELD(temp_r3, s8 *, 0x19C) = 1;
        if (arg3 != 0) {
            if (arg3 & 1) {
                M2C_FIELD(temp_r3, s32 *, 0x94) = (s32) (M2C_FIELD(temp_r3, s32 *, 0x94) + 0x8000);
                M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) (M2C_FIELD(temp_r3, f32 *, 0x80) * lbl_12_rodata_250);
                M2C_FIELD(temp_r3, f32 *, 0x160) = (f32) (M2C_FIELD(temp_r3, f32 *, 0x160) * lbl_12_rodata_250);
                M2C_FIELD(temp_r3, f32 *, 0x16C) = (f32) (M2C_FIELD(temp_r3, f32 *, 0x16C) * lbl_12_rodata_250);
                M2C_FIELD(temp_r3, f32 *, 0x178) = (f32) (M2C_FIELD(temp_r3, f32 *, 0x178) * lbl_12_rodata_250);
            }
            if (arg3 & 2) {
                M2C_FIELD(temp_r3, s32 *, 0x90) = (s32) (M2C_FIELD(temp_r3, s32 *, 0x90) + 0x8000);
            }
            if (arg3 & 4) {
                M2C_FIELD(temp_r3, s32 *, 0x98) = (s32) (M2C_FIELD(temp_r3, s32 *, 0x98) + 0x8000);
                M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) (M2C_FIELD(temp_r3, f32 *, 0x80) * lbl_12_rodata_250);
                M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) (M2C_FIELD(temp_r3, f32 *, 0x84) * lbl_12_rodata_250);
            }
        }
        M2C_FIELD(temp_r3, u8 *, 0xAC) = 2U;
        fn_80123974(temp_r3 + 0x120, temp_r3 + 0x90, (s32) M2C_FIELD(temp_r3, u8 *, 0xAC));
        M2C_FIELD(temp_r3, s32 *, 0x150) = arg0;
        M2C_FIELD(temp_r3, u8 ***, 0x154) = (unsigned char **) ((s32) M2C_FIELD(arg0, M2C_UNK *, 0));
    }
    return temp_r3;
}
