#include "types.h"

typedef struct S_fn_19_8340_0 {
    u8 pad_000[0x10];
    s32 f_010;
    u8 pad_014[0xC];
    s32 f_020;
    u8 pad_024[0x1A];
    u16 f_03E;
} S_fn_19_8340_0;
extern s32 fn_19_8000(u32);
extern void _restgpr_28(s32);
extern void _savegpr_28(void);
extern u8 lbl_19_bss_18[];

s32 fn_19_8340(S_fn_19_8340_0 * __restrict arg0, M2C_UNK arg_sp0) {
    S_fn_19_8340_0 *self = arg0;
    s16 temp_r3;
    s32 temp_r0;
    u16 temp_r29;
    u16 temp_r3_2;
    u16 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r3_5;
    u8 *temp_r28;
    u8 *temp_r30;
    u8 *temp_r4;
    u8 *temp_r4_2;
    u8 *temp_r5;
    u8 temp_r3_6;
    u8 temp_r6;

    if ((s8) M2C_FIELD(lbl_19_bss_18, u8 *, 0x39A) == 0) {
        M2C_FIELD(lbl_19_bss_18, s16 *, 0x398) = 0;
        M2C_FIELD(lbl_19_bss_18, u8 *, 0x39A) = 1U;
    }
    temp_r30 = lbl_19_bss_18 + 0xBC;
    M2C_FIELD(lbl_19_bss_18, s32 *, 0x390) = (s32) (M2C_FIELD(lbl_19_bss_18, s32 *, 0x390) + 1);
    temp_r29 = (u16) M2C_FIELD(temp_r30, s32 *, 8);
    M2C_FIELD(lbl_19_bss_18, s32 *, 0x394) = (s32) (M2C_FIELD(lbl_19_bss_18, s32 *, 0x394) + 1);
    if (((u8) M2C_FIELD(lbl_19_bss_18, u8 *, 0xBC) == 0) || ((u32) M2C_FIELD(temp_r30, u32 *, 0x20) == 0U)) {
        temp_r4 = lbl_19_bss_18 + 0xBC;
        temp_r3_2 = M2C_FIELD(temp_r4, u16 *, 0x3E);
        if (temp_r3_2 != 0) {
            M2C_FIELD(temp_r4, u16 *, 0x3E) = (u16) (temp_r3_2 - 1);
        }
    } else {
        temp_r3_3 = M2C_FIELD(temp_r30, u16 *, 0x3E);
        if (temp_r3_3 < 0x20U) {
            M2C_FIELD(temp_r30, u16 *, 0x3E) = (u16) (temp_r3_3 + 1);
        }
    }
    temp_r28 = lbl_19_bss_18 + 0xBC;
    temp_r6 = ((s32) (0x7F - M2C_FIELD(lbl_19_bss_18, s32 *, 0x384)) >> 3) + 0x10;
    temp_r0 = (s32) M2C_FIELD(temp_r28, u16 *, 4) + M2C_FIELD(temp_r30, s32 *, 8);
    temp_r3 = fn_19_8000((u32) M2C_FIELD(temp_r28, u16 *, 4)) * temp_r6;
    M2C_FIELD(temp_r28, u16 *, 4) = temp_r0;
    M2C_FIELD(temp_r28, u8 *, 0x1C) = temp_r6;
    M2C_FIELD(temp_r28, u16 *, 4) = (s32) (temp_r0 & 0x1FFFFF);
    M2C_FIELD(temp_r28, u16 *, 0x40) = temp_r29;
    if ((u32) M2C_FIELD(temp_r28, u32 *, 0x14) == 0U) {
        if ((u32) M2C_FIELD(lbl_19_bss_18, u32 *, 0x364) != 0U) {
            temp_r3_4 = M2C_FIELD(temp_r28, u32 *, 0x10);
            if (temp_r3_4 != 0U) {
                M2C_FIELD(temp_r28, u32 *, 0x10) = (u32) (temp_r3_4 - 1);
            }
        }
        if (((u32) M2C_FIELD((lbl_19_bss_18 + 0xBC), u32 *, 0x10) == 0U) && ((u32) M2C_FIELD(temp_r28, u32 *, 0x14) == 0U)) {
            M2C_FIELD(lbl_19_bss_18, u8 *, 0xBC) = 0U;
        }
        temp_r5 = lbl_19_bss_18 + 0xBC;
        temp_r3_5 = M2C_FIELD(temp_r5, u32 *, 0x20);
        if ((temp_r3_5 != 0U) && ((u32) M2C_FIELD(lbl_19_bss_18, u32 *, 0x364) != 0U)) {
            M2C_FIELD(temp_r5, u32 *, 0x20) = (u32) (temp_r3_5 - 1);
        }
    }
    if (((u32) M2C_FIELD((lbl_19_bss_18 + 0xBC), u32 *, 0x20) == 0U) && ((u32) M2C_FIELD(temp_r28, u32 *, 0x14) == 0U)) {
        M2C_FIELD(lbl_19_bss_18, u8 *, 0xBC) = 0U;
    }
    temp_r4_2 = lbl_19_bss_18 + 0xBC;
    temp_r3_6 = M2C_FIELD(temp_r4_2, u8 *, 0x4A);
    if (temp_r3_6 != 0) {
        M2C_FIELD(temp_r4_2, u8 *, 0x4A) = (u8) (temp_r3_6 - 1);
    }
    return (s32) (s16) ((s32) (temp_r3 * M2C_FIELD((lbl_19_bss_18 + 0xBC), u16 *, 0x3E)) >> 5);
}
