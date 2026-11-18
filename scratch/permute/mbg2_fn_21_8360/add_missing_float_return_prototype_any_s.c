#include "types.h"

s8 fn_21_8020(u16);                                 /* extern */
__declspec(section ".data") extern M2C_UNK lbl_21_bss_18;

s16 fn_21_8360(M2C_UNK arg_sp0) {
    u16 s0;
    s16 __attribute__((aligned(16))) temp_r3;
    s32 temp_r0;
    u16 temp_r29;
    u16 temp_r3_2;
    u16 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r3_5;
    u8 temp_r3_6;
    u8 temp_r6;
    void *temp_r28;
    void *temp_r30;
    void *temp_r4;
    void *temp_r5;
    u32 b0;
    void *temp_r4_2;

    if ((s8) M2C_FIELD(&lbl_21_bss_18, u8 *, 0x39A) == 0) {
        M2C_FIELD(&lbl_21_bss_18, s16 *, 0x398) = 0;
        M2C_FIELD(&lbl_21_bss_18, u8 *, 0x39A) = 1U;
    }
    temp_r30 = (u8 *)&lbl_21_bss_18 + 0xBC;
    M2C_FIELD(&lbl_21_bss_18, s32 *, 0x390) = (s32) (M2C_FIELD(&lbl_21_bss_18, s32 *, 0x390) + 1);
    temp_r29 = (u16) M2C_FIELD(temp_r30, s32 *, 8);
    M2C_FIELD(&lbl_21_bss_18, s32 *, 0x394) = (s32) (M2C_FIELD(&lbl_21_bss_18, s32 *, 0x394) + 1);
    if (((u8) M2C_FIELD(&lbl_21_bss_18, u8 *, 0xBC) == 0) || ((u32) M2C_FIELD(temp_r30, u32 *, 0x20) == 0U)) {
  temp_r3_2 = M2C_FIELD(temp_r4, u16 *, 0x3E);
   temp_r4 = (u8 *)&lbl_21_bss_18 + 0xBC;
        if (temp_r3_2 != 0) {
            M2C_FIELD(temp_r4, u16 *, 0x3E) = (u16) (temp_r3_2 - 1);
        }
    } else {
        temp_r3_3 = M2C_FIELD(temp_r30, u16 *, 0x3E);
        if ((temp_r3_3 < 0x20U) != 0) {
            M2C_FIELD(temp_r30, u16 *, 0x3E) = (u16) (temp_r3_3 + 1);
        }
    }
  temp_r6 = ((s32) (0x7F - M2C_FIELD(&lbl_21_bss_18, s32 *, 0x384)) >> 3) + 0x10;
     temp_r28 = (u8 *)&lbl_21_bss_18 + 0xBC;
    temp_r0 = (s32) M2C_FIELD(temp_r28, u16 *, 4) + M2C_FIELD(temp_r30, s32 *, 8);
    /* add `extern f32 fn_21_8020(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3 = fn_21_8020(M2C_FIELD(temp_r28, u16 *, 4)) * temp_r6;
    M2C_FIELD(temp_r28, u16 *, 4) = temp_r0;
    M2C_FIELD(temp_r28, u8 *, 0x1C) = temp_r6;
    M2C_FIELD(temp_r28, u16 *, 4) = (s32) (temp_r0 & 0x1FFFFF);
    M2C_FIELD(temp_r28, u16 *, 0x40) = temp_r29;
    if ((u32) M2C_FIELD(temp_r28, u32 *, 0x14) == 0U) {
        if ((u32) M2C_FIELD(&lbl_21_bss_18, u32 *, 0x364) != 0U) {
            temp_r3_4 = M2C_FIELD(temp_r28, u32 *, 0x10);
            if (temp_r3_4 != 0U) {
                M2C_FIELD(temp_r28, u32 *, 0x10) = (u32) (temp_r3_4 - 1);
            }
        }
        if (((u32) M2C_FIELD(((u8 *)&lbl_21_bss_18 + 0xBC), u32 *, 0x10) == 0U) && ((u32) M2C_FIELD(temp_r28, u32 *, 0x14) == 0U)) {
            M2C_FIELD(&lbl_21_bss_18, u8 *, 0xBC) = 0U;
        }
        temp_r5 = (u8 *)&lbl_21_bss_18 + 0xBC;
        temp_r3_5 = M2C_FIELD(temp_r5, u32 *, 0x20);
        if ((temp_r3_5 != 0U) && ((u32) M2C_FIELD(&lbl_21_bss_18, u32 *, 0x364) != 0U)) {
            M2C_FIELD(temp_r5, u32 *, 0x20) = (u32) (temp_r3_5 - 1);
        }
    }
    if (((u32) M2C_FIELD(((u8 *)&lbl_21_bss_18 + 0xBC), u32 *, 0x20) == 0U) && ((u32) M2C_FIELD(temp_r28, u32 *, 0x14) == 0U)) {
        M2C_FIELD(&lbl_21_bss_18, u8 *, 0xBC) = 0U;
    }
    temp_r4_2 = (u8 *)&lbl_21_bss_18 + 0xBC;
    temp_r3_6 = M2C_FIELD(temp_r4_2, u8 *, 0x4A);
    if (temp_r3_6 != 0) {
        M2C_FIELD(temp_r4_2, u8 *, 0x4A) = (u8) (temp_r3_6 - 1);
    }
    return (s16) ((s32) (temp_r3 * M2C_FIELD(((u8 *)&lbl_21_bss_18 + 0xBC), u16 *, 0x3E)) >> 5);
}
