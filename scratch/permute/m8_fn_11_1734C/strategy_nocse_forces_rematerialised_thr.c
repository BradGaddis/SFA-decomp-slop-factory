#include "types.h"

extern M2C_UNK fn_11_3C2E4();                           /* extern */
extern M2C_UNK fn_11_3C504(); /* extern */
extern M2C_UNK fn_11_41ADC(); /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_CB8;
__declspec(section ".data") extern f32 lbl_11_rodata_CBC;
__declspec(section ".data") extern f32 lbl_11_rodata_CC0;
__declspec(section ".data") extern f32 lbl_11_rodata_CC8;
__declspec(section ".data") extern f32 lbl_11_rodata_D04;

s32 fn_11_1734C(u8 * __restrict arg0, void * __restrict arg1, u8 * __restrict arg2) {
    u8 *self = arg0;
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))

    f32 temp_f3;
    s16 temp_r0_3;
    s16 temp_r0_4;
    s16 temp_r3;
    s16 temp_r3_3;
    s8 var_r0;
    u16 temp_r0;
    u16 temp_r0_2;
    u32 temp_r3_2;
    u32 temp_ret;
    u32 var_r30;

    M2C_FIELD(self, u16 *, 0x12E) = (u16) (M2C_FIELD(self, u16 *, 0x12E) | 0x200);
    temp_r3 = M2C_FIELD(self, s16 *, 0xF4);
    if (temp_r3 >= 0x2C) {
        goto block_4;
    }
    keep the source, add -opt nocse so 0x23 is reloaded per chain {
        goto block_12;
    }
    goto block_12;
block_4:
    if (temp_r3 == 0x42) {
        goto block_7;
    }
    if (0x42 <= temp_r3) {
        goto block_12;
    }
    if (temp_r3 >= 0x2E) {
        goto block_12;
    }
block_7:
    temp_r0 = M2C_FIELD(arg1, u16 *, 0x28);
    if (temp_r0 == 0) {
        goto block_9;
    }
    if (temp_r0 != 8) {
        goto block_12;
    }
block_9:
    var_r0 = 0x1C;
    if (temp_r3 != 0x42) {
        goto block_11;
    }
    var_r0 = 0x1D;
block_11:
    M2C_FIELD(arg2, s8 *, 0x20) = var_r0;
    fn_11_3C2E4(M2C_FIELD(self, s16 *, 0xF4));
    return 0;
block_12:
    temp_ret = fn_8001EEC0((u32) arg1, (u32) arg1);
    temp_r0_2 = M2C_FIELD(arg1, u16 *, 0x28);
    var_r30 = temp_ret;
    if ((s32) temp_r0_2 == 0x45) {
        goto block_14;
    }
    goto block_15;
block_14:
    var_r30 = 0;
block_15:
    temp_r3_2 = fn_8001F194((u32) temp_r0_2, (u32) (u64) temp_ret);
    M2C_FIELD(self, f32 *, 0x1CC) = (f32) M2C_FIELD(arg2, f32 *, 8);
    M2C_FIELD(self, f32 *, 0x1D0) = (f32) M2C_FIELD(arg2, f32 *, 0xC);
    M2C_FIELD(self, f32 *, 0x1D4) = (f32) M2C_FIELD(arg2, f32 *, 0x10);
    if ((s16) M2C_FIELD(temp_r3_2, s16 *, 6) <= 0) {
        goto block_30;
    }
    temp_r3_3 = M2C_FIELD(self, s16 *, 0xF4);
    if (temp_r3_3 == 0x21) {
        goto block_23;
    }
    if (temp_r3_3 == 0x22) {
        goto block_23;
    }
    if ((u16) (temp_r3_3 - 0x2A) <= 1U) {
        goto block_23;
    }
    if ((u16) (temp_r3_3 - 0x2C) <= 1U) {
        goto block_21;
    }
    if (temp_r3_3 != 0x42) {
        goto block_30;
    }
block_21:
    if ((u16) M2C_FIELD(arg1, u16 *, 0x28) == 0x26) {
        goto block_30;
    }
    if ((M2C_FIELD(self, s16 *, 0xDE) - var_r30) > 0) {
        goto block_30;
    }
block_23:
    fn_11_41ADC(self + 0x40, self + 0x1A0, self + 0x1B0, arg1);
    temp_r0_3 = M2C_FIELD(self, s16 *, 0xF4);
    if (temp_r0_3 == 0x2C) {
        goto block_26;
    }
    if (temp_r0_3 == 0x2D) {
        goto block_26;
    }
    if (temp_r0_3 != 0x42) {
        goto block_27;
    }
block_26:
    M2C_FIELD(self, f32 *, 0x1A4) = (f32) (M2C_FIELD(self, f32 *, 0x1A4) * lbl_11_rodata_D04);
block_27:
    if ((u16) M2C_FIELD(arg1, u16 *, 0x28) != 0x26) {
        goto block_29;
    }
    M2C_FIELD(self, u16 *, 0x12E) = (u16) (M2C_FIELD(self, u16 *, 0x12E) | 0x1000);
block_29:
    M2C_FIELD(self, u16 *, 0x12E) = (u16) (M2C_FIELD(self, u16 *, 0x12E) | 0x40);
block_30:
    temp_r0_4 = M2C_FIELD(self, s16 *, 0xDE);
    if (temp_r0_4 <= 0) {
        goto block_35;
    }
    if ((s32) var_r30 <= 0) {
        goto block_35;
    }
    M2C_FIELD(self, s16 *, 0xDE) = (s16) (temp_r0_4 - var_r30);
    M2C_FIELD(self, f32 *, 0xE8) = (f32) lbl_11_rodata_CC0;
    fn_800EB088((u32) (arg2 + 8), (u32) M2C_FIELD(arg1, u8 *, 0x2A), 5U, 0U);
    if ((s16) M2C_FIELD(self, s16 *, 0xDE) > 0) {
        goto block_34;
    }
    M2C_FIELD(self, s16 *, 0xDE) = 0;
    M2C_FIELD(self, u16 *, 6) = (u16) (M2C_FIELD(self, u16 *, 6) & 0xFFFFFFFD);
    fn_80020FD4((u32) self);
    return 1;
block_34:
    fn_8009145C(0x36U, (u32) (self + 0x80), 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_11_rodata_CC0, lbl_11_rodata_CBC);
block_35:
    arg_sp10 = M2C_FIELD(self, f32 *, 0x80) - M2C_FIELD(arg2, f32 *, 8);
    arg_sp14 = M2C_FIELD(self, f32 *, 0x84) - M2C_FIELD(arg2, f32 *, 0xC);
    temp_f3 = M2C_FIELD(self, f32 *, 0x88);
    arg_sp18 = temp_f3 - M2C_FIELD(arg2, f32 *, 0x10);
    fn_11_3C504(self + 0x160, &arg_sp10, 0, &lbl_11_rodata_CC8, lbl_11_rodata_CC8, lbl_11_rodata_CB8, temp_f3);
    return 0;
}
