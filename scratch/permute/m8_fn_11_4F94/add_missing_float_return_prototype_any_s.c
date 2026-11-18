#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern void fn_11_4DA0();
extern void fn_11_4E58();
extern void fn_11_5440();
__declspec(section ".data") extern const f32 lbl_11_rodata_6C8;
__declspec(section ".data") extern const f32 lbl_11_rodata_6D4;
__declspec(section ".data") extern const f32 lbl_11_rodata_6D8;
__declspec(section ".data") extern const f32 lbl_11_rodata_6DC;
__declspec(section ".data") extern const f32 lbl_11_rodata_6E0;
__declspec(section ".data") extern f32 lbl_11_rodata_6E4;
__declspec(section ".data") extern f32 lbl_11_rodata_6E8;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802B2900;
extern volatile s32 lbl_80385AF4;
extern volatile f32 lbl_80385B08;

void fn_11_4F94(u8 *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))

    s16 temp_r3_2;
    s32 __attribute__((aligned(16))) temp_r3_3;
    s32 __attribute__((aligned(16))) temp_r3_4;
    s32 temp_r4;
    s32 temp_r5;
    s32 temp_r3;
    u32 temp_r3_5;
    u32 temp_ret;
    u8 *temp_r30;

    __typeof__(fn_80027C58(0U, (u32) (arg0 + 0x80), (u32) M2C_FIELD(arg0, s16 *, 0x16C), 0U, 0U)) __m2c_bw1;
    if ((s32) M2C_FIELD(arg0, s32 *, 0x34) != 0) {
        goto block_2;
    }
    fn_8008C92C((u32) (arg0 + 0x80), (u32) (arg0 + 0x120), (u32) (arg0 + 0x138), (u32) (arg0 + 0x150), (u32) arg0, 0x10U, 0U, farg0, farg1, farg2, farg3, farg4, farg5, farg6);
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
block_2:
    M2C_FIELD(arg0, f32 *, 0x160) = fn_800317AC(0x44C, (s32) &lbl_11_rodata_6D8, 0x43300000, (s32) &lbl_11_rodata_6D4);
    temp_r3 = M2C_FIELD(arg0, s32 *, 0x34);
    if (temp_r3 != 1) {
        goto block_7;
    }
    temp_r5 = M2C_FIELD(arg0, s16 *, 0xDE);
    if ((temp_r5 <= 0) != 0) {
        goto block_6;
    }
    M2C_FIELD(arg0, s16 *, 0xDE) = (s16) (temp_r5 + (0x78 / (s32) lbl_80385AF4));
    temp_r3_2 = M2C_FIELD(arg0, s16 *, 0xE0);
    if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) <= temp_r3_2) {
        goto block_19;
    }
    M2C_FIELD(arg0, s16 *, 0xDE) = temp_r3_2;
    goto block_19;
block_6:
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (temp_r3 + 1);
    goto block_19;
block_7:
    if (temp_r3 != 2) {
        goto block_14;
    }
    M2C_FIELD(arg0, f32 *, 0x164) = (f32) (M2C_FIELD(arg0, f32 *, 0x164) - lbl_80385B08);
    if (!(M2C_FIELD(arg0, f32 *, 0x164) < lbl_11_rodata_6C8)) {
        goto block_19;
    }
    __m2c_bw1 = (fn_80027C58(0U, (u32) (arg0 + 0x80), (u32) M2C_FIELD(arg0, s16 *, 0x16C), 0U, 0U));
    fn_800969D0((u32) M2C_FIELD(arg0, s16 *, 0x168), (u32) (arg0 + 0x80), ((s32)0), ((s32)0), (*( f32 *)(void *)&__m2c_bw1), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    if (!(M2C_FIELD(arg0, u8 *, 0x16A) & 1)) {
        goto block_13;
    }
    M2C_FIELD(arg0, f32 *, 0x110) = (f32) lbl_11_rodata_6C8;
    M2C_FIELD(arg0, f32 *, 0x114) = (f32) lbl_11_rodata_6DC;
    if (M2C_FIELD(arg0, f32 *, 0x114)) M2C_FIELD(arg0, f32 *, 0x118) = (f32) lbl_11_rodata_6C8;
    M2C_FIELD(arg0, f32 *, 0x100) = (f32) lbl_11_rodata_6E0;
    M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) & 0xFFFFFFFD);
    temp_r3_3 = M2C_FIELD(arg0, s16 *, 0xDC);
    if (0 > temp_r3_3) {
        goto block_12;
    }
    fn_80067B58((u32) temp_r3_3);
block_12:
    M2C_FIELD(arg0, f32 *, 0x160) = (f32) lbl_11_rodata_6D4;
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
    goto block_19;
block_13:
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
    return;
block_14:
    M2C_FIELD(arg0, f32 *, 0x100) = (f32) (M2C_FIELD(arg0, f32 *, 0x100) - lbl_80385B08);
    if (!(M2C_FIELD(arg0, f32 *, 0x100) < lbl_11_rodata_6C8)) {
        goto block_16;
    }
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
    return;
block_16:
    M2C_FIELD(arg0, f32 *, 0x104) = (f32) (M2C_FIELD(arg0, f32 *, 0x104) - lbl_80385B08);
    if (!(M2C_FIELD(arg0, f32 *, 0x104) < lbl_11_rodata_6C8)) {
        goto block_18;
    }
    fn_800D335C((u32) &arg_sp10, 0U, 0U, 0x18U, (u32) (arg0 + 0x80), 0U, 0U, 1U, lbl_11_rodata_6D4);
    M2C_FIELD(arg0, f32 *, 0x104) = (f32) lbl_11_rodata_6E4;
block_18:
    M2C_FIELD(arg0, f32 *, 0x114) = (f32) -((lbl_11_rodata_6E8 * lbl_80385B08) - M2C_FIELD(arg0, f32 *, 0x114));
    fn_8015E8DC(&arg_sp20, arg0 + 0x110, (s32) &lbl_11_rodata_6E8);
    M2C_FIELD(arg0, f32 *, 0x110) = (f32) (M2C_FIELD(arg0, f32 *, 0x110) - arg_sp20);
    M2C_FIELD(arg0, f32 *, 0x114) = (f32) (M2C_FIELD(arg0, f32 *, 0x114) - arg_sp24);
    M2C_FIELD(arg0, f32 *, 0x118) = (f32) (M2C_FIELD(arg0, f32 *, 0x118) - arg_sp28);
    fn_8015E8DC(&arg_sp20, arg0 + 0x110, (s32) &lbl_80385B08);
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + arg_sp20);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg_sp24);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + arg_sp28);
block_19:
    temp_r3_4 = M2C_FIELD(arg0, s16 *, 0xDC);
    if (!(temp_r3_4 >= 0)) {
        goto block_32;
    }
    if (fn_8005F5EC((s32) temp_r3_4) == (u32) arg0) {
        goto block_32;
    }
    temp_r30 = M2C_FIELD(arg0, void **, 0x170);
    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, M2C_FIELD(arg0, s32 *, 0x10), -1, 0x180);
    *((s32 *) &temp_r3_5) = temp_ret;
    if (!temp_r3_5) {
        goto block_31;
    }
    fn_8002010C(temp_r3_5, 4U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
    M2C_FIELD(temp_r3_5, u16 *, 0xC8) = 0xA00U;
    if (!(M2C_FIELD(temp_r30, u8 *, 0xC) & 2)) {
        goto block_24;
    }
    M2C_FIELD(temp_r3_5, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3_5, u16 *, 0xC8) | 0xC000);
block_24:
    fn_8001F4C0((void *) temp_r3_5, (s32) M2C_FIELD(temp_r30, u16 *, 0));
    M2C_FIELD(temp_r3_5, s16 *, 0xE4) = 0;
    M2C_FIELD(temp_r3_5, s32 *, 0xA8) = (s32) M2C_FIELD(temp_r30, u16 *, 2);
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E) != 1) {
        goto block_27;
    }
    if ((s16) M2C_FIELD(temp_r30, s16 *, 4) != 0x94) {
        goto block_27;
    }
    M2C_FIELD(temp_r3_5, s32 *, 0xA8) = 0x59C;
block_27:
    M2C_FIELD(temp_r3_5, u16 *, 0x16C) = (u16) M2C_FIELD(temp_r30, u16 *, 0xA);
    temp_r4 = M2C_FIELD(temp_r30, s16 *, 4);
    if (!(temp_r4 >= 0)) {
        goto block_30;
    }
    fn_80025FD0((void *) temp_r3_5, (s32) temp_r4, (s32) temp_r3_5, 0x1FF);
    if ((s16) M2C_FIELD(temp_r30, s16 *, 4) != 0x29F) {
        goto block_30;
    }
    fn_80067D2C(0x2A0U, temp_r3_5, 0U, temp_r3_5 + 0x40, 0x200EU);
block_30:
    M2C_FIELD(temp_r3_5, void (**)(void *, f32, f32, f32, f32, f32, f32, f32, void *, M2C_UNK, f32, f32, f32), 0x20) = (void (*)(void *, float, float, float, float, float, float, float, void *, int, float, float, float)) (fn_11_4F94);
    M2C_FIELD(temp_r3_5, M2C_UNK **, 0x24) = (int *) (&fn_11_5440);
    M2C_FIELD(temp_r3_5, M2C_UNK **, 0x2C) = (int *) (&fn_11_4E58);
    M2C_FIELD(temp_r3_5, M2C_UNK **, 0xC4) = (int *) (&fn_11_4DA0);
    M2C_FIELD(temp_r3_5, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x80);
    M2C_FIELD(temp_r3_5, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x84);
    M2C_FIELD(temp_r3_5, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x88);
    M2C_FIELD(temp_r3_5, s16 *, 0x168) = (s16) M2C_FIELD(temp_r30, s16 *, 6);
    M2C_FIELD(temp_r3_5, void **, 0x170) = temp_r30;
block_31:
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
block_32:
    return;
}
