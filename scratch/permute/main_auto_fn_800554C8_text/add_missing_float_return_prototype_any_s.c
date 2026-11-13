#include "types.h"

extern M2C_UNK fn_80047A38();                           /* extern */
extern M2C_UNK fn_80047A90();                           /* extern */
extern f32 fn_80047C18();                /* extern */
extern void fn_8005729C();
__declspec(section ".data") extern M2C_UNK lbl_80227B58;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_803879E4;
extern const f32 lbl_803879E8;
extern const f32 lbl_80387A00;

    extern M2C_UNK fn_800558B0;
    extern M2C_UNK fn_80055918;
    extern M2C_UNK fn_800559EC;
    extern M2C_UNK fn_80055A4C;
    extern M2C_UNK fn_8005711C;
u32 fn_800554C8(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))

    f32 var_f1;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r5;
    u8 temp_r3_3;

    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    f32 __m2c_bw4;
    temp_r3 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x340);
    if (temp_r3 == 0) {
        goto block_36;
    }
    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x190);
    if (temp_r3_2 == 0) {
        goto block_3;
    }
    M2C_FIELD(temp_r3, u32 *, 0x338) = temp_r3_2;
    goto block_4;
block_3:
    fn_8003CFD0((u32) &lbl_802B2900, temp_r3);
    return 0U;
block_4:
    M2C_FIELD(temp_r3, s8 *, 0x2B0) = (s8) arg3;
    M2C_FIELD(temp_r3, s8 *, 0x2B1) = (s8) *((u8 *)&lbl_80227B58 + (arg3 * 2));
    M2C_FIELD(temp_r3, s8 *, 0x2B2) = 1;
    M2C_FIELD(temp_r3, s8 *, 0x100) = 2;
    M2C_FIELD(temp_r3, s8 *, 0x101) = (s8) arg1;
    M2C_FIELD(temp_r3, u8 *, 0x2C0) = 0U;
    if ((s32) arg1 == 2) {
        goto block_14;
    }
    if ((s32) arg1 >= 2) {
        goto block_9;
    }
    if ((s32) arg1 == 0) {
        goto block_12;
    }
    if ((s32) arg1 >= 0) {
        goto block_13;
    }
    goto block_17;
block_9:
    if ((s32) arg1 == 4) {
        goto block_16;
    }
    if ((s32) arg1 >= 4) {
        goto block_17;
    }
    goto block_15;
block_12:
    M2C_FIELD(temp_r3, u8 *, 0x2C0) = 4U;
    goto block_17;
block_13:
    M2C_FIELD(temp_r3, u8 *, 0x2C0) = 8U;
    goto block_17;
block_14:
    M2C_FIELD(temp_r3, u8 *, 0x2C0) = 7U;
    goto block_17;
block_15:
    M2C_FIELD(temp_r3, u8 *, 0x2C0) = 4U;
    goto block_17;
block_16:
    M2C_FIELD(temp_r3, u8 *, 0x2C0) = 4U;
block_17:
    M2C_FIELD(temp_r3, u16 *, 0x102) = 0xDU;
    if (!(M2C_FIELD(temp_r3, u8 *, 0x2C0) & 1)) {
        goto block_19;
    }
    M2C_FIELD(temp_r3, u16 *, 0x102) = (u16) (M2C_FIELD(temp_r3, u16 *, 0x102) | 0x80);
block_19:
    fn_800466A4((void *) temp_r3, 2, (s32) arg2);
    if (M2C_FIELD(temp_r3, u8 *, 0x2C0) & 2) {
        goto block_21;
    }
    M2C_FIELD(temp_r3, s8 *, 0x253) = 0;
block_21:
    if (!(M2C_FIELD(temp_r3, u8 *, 0x2C0) & 8)) {
        goto block_23;
    }
    M2C_FIELD(temp_r3, s8 *, 0x250) = 0;
block_23:
    if ((s32) arg2 != 0) {
        goto block_27;
    }
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) != 1) {
        goto block_26;
    }
    __m2c_bw1 = (fn_800483B8(temp_r3, 1U));
    var_f1 = (*( f32 *)(void *)&__m2c_bw1);
    goto block_28;
block_26:
    __m2c_bw2 = (fn_800483B8(temp_r3, 0U));
    var_f1 = (*( f32 *)(void *)&__m2c_bw2);
    goto block_28;
block_27:
    __m2c_bw3 = (fn_800483B8(temp_r3, 2U));
    var_f1 = (*( f32 *)(void *)&__m2c_bw3);
block_28:
    fn_8002010C(temp_r3, 6U, var_f1, ((s32)0));
    if (!(M2C_FIELD(temp_r3, u8 *, 0x2C0) & 2)) {
        goto block_30;
    }
    M2C_FIELD(temp_r3, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(temp_r3, s16 *, 0x25E), temp_r3, 0U, temp_r3 + 0x40, M2C_FIELD(temp_r3, u16 *, 0x102) | 0x1800);
    M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0x2020);
    goto block_31;
block_30:
    M2C_FIELD(temp_r3, s16 *, 0xDC) = -1;
    M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0x20);
block_31:
    M2C_FIELD(temp_r3, u32 (**)(void *, void *), 0xC4) = (unsigned int (*)(void *, void *)) (fn_8005711C);
    M2C_FIELD(temp_r3, s8 *, 0xE6) = 7;
    M2C_FIELD(temp_r3, M2C_UNK **, 0xF4) = (int *) (&fn_8005729C);
    M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) lbl_803879E4;
    M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) lbl_803879E4;
    M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) lbl_803879E4;
    M2C_FIELD(temp_r3, s32 *, 0x98) = 0;
    M2C_FIELD(temp_r3, s32 *, 0x94) = 0;
    M2C_FIELD(temp_r3, s32 *, 0x90) = 0;
    fn_8003A450(temp_r3 + 0x104);
    M2C_FIELD(temp_r3, s16 *, 0x10C) = 0;
    fn_80047A90(temp_r3);
    fn_80047A38(temp_r3);
    fn_80047334((void *) temp_r3);
    fn_800464D8((s32) temp_r3);
    M2C_FIELD(M2C_FIELD(temp_r3, u32 *, 0x338), s8 *, 0x48) = 0;
    temp_r5 = M2C_FIELD(temp_r3, u32 *, 0x338);
    M2C_FIELD(temp_r5, s8 *, 0x180) = 0;
    M2C_FIELD(temp_r3, f32 *, 0x110) = (f32) lbl_80387A00;
    M2C_FIELD(temp_r3, s32 *, 0x2AC) = 0;
    M2C_FIELD(temp_r3, f32 *, 0x330) = (f32) lbl_803879E8;
    M2C_FIELD(temp_r3, f32 *, 0x334) = (f32) lbl_803879E8;
    __m2c_bw4 = (fn_8008C92C(temp_r3 + 0x80, temp_r3 + 0x2E0, temp_r3 + 0x310, temp_r3 + 0x2D0, temp_r3, 6U, 0U, fn_80047C18(temp_r3, arg1, temp_r5, lbl_80387A00), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
    fn_8008C92C(temp_r3 + 0x80, temp_r3 + 0x2F8, temp_r3 + 0x31C, (u32) &arg_sp10, temp_r3, 6U, 1U, (*( f32 *)(void *)&__m2c_bw4), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_80049B98(temp_r3);
    temp_r3_3 = M2C_FIELD(temp_r3, u8 *, 0x2C0);
    if (!(temp_r3_3 & 2)) {
        goto block_35;
    }
    if (!(temp_r3_3 & 4)) {
        goto block_34;
    }
    fn_800447A4(temp_r3, 0U, 1U, ((s32)0), ((s32)0));
    fn_800447A4(temp_r3, 1U, 1U, ((s32)0), ((s32)0));
    goto block_35;
block_34:
    fn_800447A4(temp_r3, 0U, 0U, ((s32)0), ((s32)0));
    fn_800447A4(temp_r3, 1U, 0U, ((s32)0), ((s32)0));
block_35:
    fn_80020288((s32) temp_r3, 6);
    M2C_FIELD(temp_r3, u32 (**)(u32), 0x20) = (unsigned int (*)(unsigned int)) (fn_80055A4C);
    M2C_FIELD(temp_r3, void (**)(void *), 0x24) = (void (*)(void *)) (fn_800559EC);
    M2C_FIELD(temp_r3, void (**)(void *), 0x2C) = (void (*)(void *)) (fn_80055918);
    M2C_FIELD(temp_r3, void (**)(void *), 0x28) = (void (*)(void *)) (fn_800558B0);
    M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
block_36:
    return temp_r3;
}
