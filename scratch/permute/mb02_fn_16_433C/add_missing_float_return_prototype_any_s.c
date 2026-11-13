#include "types.h"

extern M2C_UNK fn_16_1040();                            /* extern */
extern M2C_UNK fn_16_22D0();                   /* extern */
extern M2C_UNK fn_16_53A0();     /* extern */
extern void fn_16_14B4();
extern void fn_16_18A4();
extern void fn_16_1B9C();
extern void fn_16_1E70();
extern void fn_16_1E78();
extern void fn_16_1F1C();
extern void fn_16_20D8();
extern void fn_16_24C8();
extern void fn_16_260C();
__declspec(section ".data") extern M2C_UNK lbl_16_bss_260;
__declspec(section ".data") extern M2C_UNK lbl_16_data_0;
__declspec(section ".data") extern M2C_UNK lbl_16_rodata_148;
__declspec(section ".data") extern M2C_UNK lbl_16_rodata_150;
__declspec(section ".data") extern const f32 lbl_16_rodata_23C;
__declspec(section ".data") extern const f32 lbl_16_rodata_244;
__declspec(section ".data") extern const f32 lbl_16_rodata_27C;
__declspec(section ".data") extern const f32 lbl_16_rodata_2DC;
__declspec(section ".data") extern const f32 lbl_16_rodata_338;
__declspec(section ".data") extern M2C_UNK lbl_16_rodata_70;
extern M2C_UNK lbl_80223470;
extern M2C_UNK lbl_80223480;
extern M2C_UNK lbl_802A2B50;
extern M2C_UNK lbl_802B2900;
extern u8 lbl_80385C90;
extern void *lbl_80386450;

void fn_16_433C(u32 arg0, void *arg1) {
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f2;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 var_r27;
    s32 var_r28;
    u32 temp_r3;
    u32 temp_r3_10;
    u32 temp_r3_11;
    u32 temp_r3_12;
    u32 temp_r3_13;
    u32 temp_r3_14;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r3_5;
    u32 temp_r3_6;
    u32 temp_r3_7;
    u32 temp_r3_8;
    u32 temp_r3_9;
    u32 temp_ret;
    u32 temp_ret_10;
    u32 temp_ret_11;
    u32 temp_ret_12;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 temp_ret_5;
    u32 temp_ret_6;
    u32 temp_ret_7;
    u32 temp_ret_8;
    u32 temp_ret_9;
    void *temp_r4;
    u8 *var_r26;
    u8 *var_r29;

    temp_r0 = lbl_80385C90 * 0x10;
    temp_r4 = (u8 *)&lbl_16_rodata_70 + temp_r0;
    temp_f2 = *((u8 *)&lbl_16_rodata_70 + temp_r0);
    temp_f1 = M2C_FIELD(temp_r4, f32 *, 4);
    M2C_FIELD(&lbl_16_data_0, f32 *, 0x234) = temp_f2;
    M2C_FIELD(&lbl_16_data_0, f32 *, 0x220) = temp_f1;
    M2C_FIELD(&lbl_16_data_0, f32 *, 0x224) = (f32) M2C_FIELD(temp_r4, f32 *, 8);
    fn_8002010C(arg0, 4U, temp_f1, temp_f2);
    M2C_FIELD(arg0, s16 *, 0xE4) = 0xB;
    M2C_FIELD(arg0, s8 *, 0xAC) = 2;
    M2C_FIELD(arg0, M2C_UNK **, 0x20) = (int *) (&fn_16_260C);
    M2C_FIELD(arg0, M2C_UNK **, 0x2C) = (int *) (&fn_16_24C8);
    M2C_FIELD(arg0, s32 *, 0x24) = 0;
    M2C_FIELD(arg0, s16 *, 0x3CC) = fn_80067D2C(0x1F4U, arg0, 0U, arg0 + 0x40, 0x100DU);
    M2C_FIELD(arg0, u16 *, 0xC8) = (u16) (M2C_FIELD(arg0, u16 *, 0xC8) | 0x2100);
    M2C_FIELD(arg0, M2C_UNK **, 0xC4) = (int *) (&fn_16_1E70);
    fn_8001F4C0((void *) arg0, (s32) (u16) M2C_FIELD(&lbl_16_data_0, s16 *, 0x240));
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg1, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg1, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg1, f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0x314) = (f32) lbl_16_rodata_27C;
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) lbl_16_rodata_2DC;
    M2C_FIELD(arg0, f32 *, 0x300) = (f32) M2C_FIELD(&lbl_80223470, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x304) = (f32) M2C_FIELD(&lbl_80223470, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x308) = (f32) M2C_FIELD(&lbl_80223470, f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0x3C0) = (f32) M2C_FIELD(&lbl_80223470, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x3C4) = (f32) M2C_FIELD(&lbl_80223470, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x3C8) = (f32) M2C_FIELD(&lbl_80223470, f32 *, 8);
    fn_8015D1C4();
    fn_8015D484(M2C_FIELD(arg0, u32 *, 0x94), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    M2C_FIELD(arg0, f32 *, 0x2F0) = (f32) M2C_FIELD(&lbl_80223480, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x2F4) = (f32) M2C_FIELD(&lbl_80223480, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x2F8) = (f32) M2C_FIELD(&lbl_80223480, f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0x3B0) = (f32) lbl_16_rodata_244;
    M2C_FIELD(arg0, f32 *, 0x3AC) = (f32) lbl_16_rodata_244;
    M2C_FIELD(arg0, f32 *, 0x3D4) = (f32) lbl_16_rodata_338;
    fn_80032044(arg0 + 0x40, arg0 + 0x300, arg0 + 0x2F0, (s32) &lbl_16_rodata_338, (s32) &lbl_16_rodata_244, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    M2C_FIELD(arg0, f32 *, 0x4C) = (f32) lbl_16_rodata_23C;
    M2C_FIELD(arg0, f32 *, 0x5C) = (f32) lbl_16_rodata_23C;
    M2C_FIELD(arg0, f32 *, 0x6C) = (f32) lbl_16_rodata_23C;
    M2C_FIELD(arg0, f32 *, 0x7C) = (f32) lbl_16_rodata_244;
    M2C_FIELD(arg0, f32 *, 0x70) = (f32) M2C_FIELD(arg0, f32 *, 0x80);
    M2C_FIELD(arg0, f32 *, 0x74) = (f32) M2C_FIELD(arg0, f32 *, 0x84);
    M2C_FIELD(arg0, f32 *, 0x78) = (f32) M2C_FIELD(arg0, f32 *, 0x88);
    fn_16_53A0(arg0 + 0x100, (u8 *)&lbl_16_data_0 + 0x250, arg0 + 0x40, arg0, lbl_16_rodata_23C);
    fn_16_22D0(arg0, 0);
    fn_16_22D0(arg0, 1);
    fn_16_22D0(arg0, 2);
    fn_16_22D0(arg0, 3);
    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x400);
    temp_r3 = temp_ret;
    if (temp_r3 == 0) {
        goto block_4;
    }
    fn_8002010C(temp_r3, 2U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
    M2C_FIELD(temp_r3, s32 *, 0xA8) = 0x1616;
    M2C_FIELD(temp_r3, M2C_UNK **, 0xC4) = (int *) (&fn_16_1F1C);
    M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0x4100);
    M2C_FIELD(temp_r3, u32 *, 0xEC) = arg0;
    if (arg0 == 0) {
        goto block_3;
    }
    M2C_FIELD(temp_r3, s32 *, 0xF0) = (s32) M2C_FIELD(arg0, s32 *, 0);
block_3:
    temp_r0_2 = temp_r3 + 0x70;
    M2C_FIELD(temp_r3, f32 *, 0xE0) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
    M2C_FIELD(temp_r3, f32 *, 0xE4) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
    M2C_FIELD(temp_r3, f32 *, 0xE8) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
    M2C_FIELD(temp_r3, s32 *, 0x100) = 0;
    temp_f0 = *((u8 *)&lbl_16_rodata_148 + (M2C_FIELD(temp_r3, s32 *, 0x100) * 4));
    M2C_FIELD(temp_r3, f32 *, 0x84) = temp_f0;
    M2C_FIELD(temp_r3, f32 *, 0xE4) = temp_f0;
    M2C_FIELD(temp_r3, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3, u8 *, 0xB0) | 0x80);
    M2C_FIELD(&lbl_16_bss_260, s32 *, 0) = temp_r0_2;
    M2C_FIELD(&lbl_16_bss_260, s32 *, 0x10) = temp_r0_2;
    M2C_FIELD(&lbl_16_bss_260, s32 *, 0x20) = temp_r0_2;
    M2C_FIELD(&lbl_16_bss_260, s32 *, 0x30) = temp_r0_2;
block_4:
    temp_ret_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x400);
    temp_r3_2 = temp_ret_2;
    if (temp_r3_2 == 0) {
        goto block_8;
    }
    fn_8002010C(temp_r3_2, 2U, (*( f32 *)(void *)&(temp_ret_2)), ((s32)0));
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0x20) = (int *) (&fn_16_20D8);
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0xC4) = (int *) (&fn_16_1F1C);
    M2C_FIELD(temp_r3_2, s32 *, 0xA8) = 0x1619;
    M2C_FIELD(temp_r3_2, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3_2, u16 *, 0xC8) | 0x4100);
    M2C_FIELD(temp_r3_2, u32 *, 0xEC) = arg0;
    if (arg0 == 0) {
        goto block_7;
    }
    M2C_FIELD(temp_r3_2, s32 *, 0xF0) = (s32) M2C_FIELD(arg0, s32 *, 0);
block_7:
    temp_r0_3 = temp_r3_2 + 0x70;
    M2C_FIELD(temp_r3_2, f32 *, 0xE0) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
    M2C_FIELD(temp_r3_2, f32 *, 0xE4) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
    M2C_FIELD(temp_r3_2, f32 *, 0xE8) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
    M2C_FIELD(temp_r3_2, s32 *, 0x100) = 1;
    temp_f0_2 = *((u8 *)&lbl_16_rodata_148 + (M2C_FIELD(temp_r3_2, s32 *, 0x100) * 4));
    M2C_FIELD(temp_r3_2, f32 *, 0x84) = temp_f0_2;
    M2C_FIELD(temp_r3_2, f32 *, 0xE4) = temp_f0_2;
    M2C_FIELD(temp_r3_2, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3_2, u8 *, 0xB0) | 0x80);
    M2C_FIELD(&lbl_16_bss_260, s32 *, 0) = temp_r0_3;
    M2C_FIELD(&lbl_16_bss_260, s32 *, 0x10) = temp_r0_3;
    M2C_FIELD(&lbl_16_bss_260, s32 *, 0x20) = temp_r0_3;
    M2C_FIELD(&lbl_16_bss_260, s32 *, 0x30) = temp_r0_3;
block_8:
    temp_ret_3 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x400);
    temp_r3_3 = temp_ret_3;
    if (temp_r3_3 == 0) {
        goto block_12;
    }
    fn_8002010C(temp_r3_3, 2U, (*( f32 *)(void *)&(temp_ret_3)), ((s32)0));
    M2C_FIELD(temp_r3_3, f32 *, 0x80) = (f32) M2C_FIELD(&lbl_16_rodata_150, f32 *, 0);
    M2C_FIELD(temp_r3_3, f32 *, 0x84) = (f32) M2C_FIELD(&lbl_16_rodata_150, f32 *, 4);
    M2C_FIELD(temp_r3_3, f32 *, 0x88) = (f32) M2C_FIELD(&lbl_16_rodata_150, f32 *, 8);
    M2C_FIELD(temp_r3_3, s32 *, 0xA8) = (s32) M2C_FIELD(&lbl_16_rodata_150, u16 *, 0xC);
    M2C_FIELD(temp_r3_3, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_16_rodata_150, u16 *, 0x10), temp_r3_3, 0U, temp_r3_3 + 0x40, M2C_FIELD(&lbl_16_rodata_150, u16 *, 0x12) | 0x1000);
    M2C_FIELD(temp_r3_3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3_3, u16 *, 0xC8) | 0x2000);
    M2C_FIELD(temp_r3_3, M2C_UNK **, 0xC4) = (int *) (&fn_16_1E70);
    M2C_FIELD(temp_r3_3, u32 *, 0xE0) = arg0;
    if (arg0 == 0) {
        goto block_11;
    }
    M2C_FIELD(temp_r3_3, s32 *, 0xE4) = (s32) M2C_FIELD(arg0, s32 *, 0);
block_11:
    M2C_FIELD(temp_r3_3, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3_3, u8 *, 0xB0) | 0x80);
block_12:
    temp_ret_4 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3_3, -1, 0x400);
    temp_r3_4 = temp_ret_4;
    if (temp_r3_4 == 0) {
        goto block_16;
    }
    fn_8002010C(temp_r3_4, 2U, (*( f32 *)(void *)&(temp_ret_4)), ((s32)0));
    M2C_FIELD(temp_r3_4, f32 *, 0x80) = (f32) M2C_FIELD(&lbl_16_rodata_150, f32 *, 0x14);
    M2C_FIELD(temp_r3_4, f32 *, 0x84) = (f32) M2C_FIELD(&lbl_16_rodata_150, f32 *, 0x18);
    M2C_FIELD(temp_r3_4, f32 *, 0x88) = (f32) M2C_FIELD(&lbl_16_rodata_150, f32 *, 0x1C);
    M2C_FIELD(temp_r3_4, s32 *, 0xA8) = (s32) M2C_FIELD(&lbl_16_rodata_150, u16 *, 0x20);
    M2C_FIELD(temp_r3_4, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_16_rodata_150, u16 *, 0x24), temp_r3_4, 0U, temp_r3_4 + 0x40, M2C_FIELD(&lbl_16_rodata_150, u16 *, 0x26) | 0x1000);
    M2C_FIELD(temp_r3_4, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3_4, u16 *, 0xC8) | 0x2000);
    M2C_FIELD(temp_r3_4, M2C_UNK **, 0xC4) = (int *) (&fn_16_1E70);
    M2C_FIELD(temp_r3_4, u32 *, 0xE0) = arg0;
    if (arg0 == 0) {
        goto block_15;
    }
    M2C_FIELD(temp_r3_4, s32 *, 0xE4) = (s32) M2C_FIELD(arg0, s32 *, 0);
block_15:
    M2C_FIELD(temp_r3_4, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3_4, u8 *, 0xB0) | 0x80);
block_16:
    temp_ret_5 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3_4, -1, 0x400);
    temp_r3_5 = temp_ret_5;
    if (temp_r3_5 == 0) {
        goto block_20;
    }
    fn_8002010C(temp_r3_5, 2U, (*( f32 *)(void *)&(temp_ret_5)), ((s32)0));
    M2C_FIELD(temp_r3_5, f32 *, 0x80) = (f32) M2C_FIELD(&lbl_16_rodata_150, f32 *, 0x28);
    M2C_FIELD(temp_r3_5, f32 *, 0x84) = (f32) M2C_FIELD(&lbl_16_rodata_150, f32 *, 0x2C);
    M2C_FIELD(temp_r3_5, f32 *, 0x88) = (f32) M2C_FIELD(&lbl_16_rodata_150, f32 *, 0x30);
    M2C_FIELD(temp_r3_5, s32 *, 0xA8) = (s32) M2C_FIELD(&lbl_16_rodata_150, u16 *, 0x34);
    M2C_FIELD(temp_r3_5, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_16_rodata_150, u16 *, 0x38), temp_r3_5, 0U, temp_r3_5 + 0x40, M2C_FIELD(&lbl_16_rodata_150, u16 *, 0x3A) | 0x1000);
    M2C_FIELD(temp_r3_5, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3_5, u16 *, 0xC8) | 0x2000);
    M2C_FIELD(temp_r3_5, M2C_UNK **, 0xC4) = (int *) (&fn_16_1E70);
    M2C_FIELD(temp_r3_5, u32 *, 0xE0) = arg0;
    if (arg0 == 0) {
        goto block_19;
    }
    M2C_FIELD(temp_r3_5, s32 *, 0xE4) = (s32) M2C_FIELD(arg0, s32 *, 0);
block_19:
    M2C_FIELD(temp_r3_5, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3_5, u8 *, 0xB0) | 0x80);
    M2C_FIELD(temp_r3_5, M2C_UNK **, 0x20) = (int *) (&fn_16_1E78);
block_20:
    temp_ret_6 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3_4, -1, 0x400);
    temp_r3_6 = temp_ret_6;
    if (temp_r3_6 == 0) {
        goto block_24;
    }
    fn_8002010C(temp_r3_6, 2U, (*( f32 *)(void *)&(temp_ret_6)), ((s32)0));
    M2C_FIELD(temp_r3_6, f32 *, 0x80) = (f32) M2C_FIELD(&lbl_16_rodata_150, f32 *, 0x3C);
    M2C_FIELD(temp_r3_6, f32 *, 0x84) = (f32) M2C_FIELD(&lbl_16_rodata_150, f32 *, 0x40);
    M2C_FIELD(temp_r3_6, f32 *, 0x88) = (f32) M2C_FIELD(&lbl_16_rodata_150, f32 *, 0x44);
    M2C_FIELD(temp_r3_6, s32 *, 0xA8) = (s32) M2C_FIELD(&lbl_16_rodata_150, u16 *, 0x48);
    M2C_FIELD(temp_r3_6, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_16_rodata_150, u16 *, 0x4C), temp_r3_6, 0U, temp_r3_6 + 0x40, M2C_FIELD(&lbl_16_rodata_150, u16 *, 0x4E) | 0x1000);
    M2C_FIELD(temp_r3_6, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3_6, u16 *, 0xC8) | 0x2000);
    M2C_FIELD(temp_r3_6, M2C_UNK **, 0xC4) = (int *) (&fn_16_1E70);
    M2C_FIELD(temp_r3_6, u32 *, 0xE0) = arg0;
    if (arg0 == 0) {
        goto block_23;
    }
    M2C_FIELD(temp_r3_6, s32 *, 0xE4) = (s32) M2C_FIELD(arg0, s32 *, 0);
block_23:
    M2C_FIELD(temp_r3_6, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3_6, u8 *, 0xB0) | 0x80);
block_24:
    temp_ret_7 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3_4, -1, 0x400);
    temp_r3_7 = temp_ret_7;
    if (temp_r3_7 == 0) {
        goto block_28;
    }
    fn_8002010C(temp_r3_7, 2U, (*( f32 *)(void *)&(temp_ret_7)), ((s32)0));
    M2C_FIELD(temp_r3_7, f32 *, 0x80) = (f32) M2C_FIELD(&lbl_16_rodata_150, f32 *, 0x50);
    M2C_FIELD(temp_r3_7, f32 *, 0x84) = (f32) M2C_FIELD(&lbl_16_rodata_150, f32 *, 0x54);
    M2C_FIELD(temp_r3_7, f32 *, 0x88) = (f32) M2C_FIELD(&lbl_16_rodata_150, f32 *, 0x58);
    M2C_FIELD(temp_r3_7, s32 *, 0xA8) = (s32) M2C_FIELD(&lbl_16_rodata_150, u16 *, 0x5C);
    M2C_FIELD(temp_r3_7, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_16_rodata_150, u16 *, 0x60), temp_r3_7, 0U, temp_r3_7 + 0x40, M2C_FIELD(&lbl_16_rodata_150, u16 *, 0x62) | 0x1000);
    M2C_FIELD(temp_r3_7, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3_7, u16 *, 0xC8) | 0x2000);
    M2C_FIELD(temp_r3_7, M2C_UNK **, 0xC4) = (int *) (&fn_16_1E70);
    M2C_FIELD(temp_r3_7, u32 *, 0xE0) = arg0;
    if (arg0 == 0) {
        goto block_27;
    }
    M2C_FIELD(temp_r3_7, s32 *, 0xE4) = (s32) M2C_FIELD(arg0, s32 *, 0);
block_27:
    M2C_FIELD(temp_r3_7, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3_7, u8 *, 0xB0) | 0x80);
block_28:
    temp_ret_8 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3_4, -1, 0x400);
    temp_r3_8 = temp_ret_8;
    if (temp_r3_8 == 0) {
        goto block_32;
    }
    fn_8002010C(temp_r3_8, 2U, (*( f32 *)(void *)&(temp_ret_8)), ((s32)0));
    M2C_FIELD(temp_r3_8, f32 *, 0x80) = (f32) M2C_FIELD(&lbl_16_rodata_150, f32 *, 0x64);
    M2C_FIELD(temp_r3_8, f32 *, 0x84) = (f32) M2C_FIELD(&lbl_16_rodata_150, f32 *, 0x68);
    M2C_FIELD(temp_r3_8, f32 *, 0x88) = (f32) M2C_FIELD(&lbl_16_rodata_150, f32 *, 0x6C);
    M2C_FIELD(temp_r3_8, s32 *, 0xA8) = (s32) M2C_FIELD(&lbl_16_rodata_150, u16 *, 0x70);
    M2C_FIELD(temp_r3_8, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_16_rodata_150, u16 *, 0x74), temp_r3_8, 0U, temp_r3_8 + 0x40, M2C_FIELD(&lbl_16_rodata_150, u16 *, 0x76) | 0x1000);
    M2C_FIELD(temp_r3_8, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3_8, u16 *, 0xC8) | 0x2000);
    M2C_FIELD(temp_r3_8, M2C_UNK **, 0xC4) = (int *) (&fn_16_1E70);
    M2C_FIELD(temp_r3_8, u32 *, 0xE0) = arg0;
    if (arg0 == 0) {
        goto block_31;
    }
    M2C_FIELD(temp_r3_8, s32 *, 0xE4) = (s32) M2C_FIELD(arg0, s32 *, 0);
block_31:
    M2C_FIELD(temp_r3_8, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3_8, u8 *, 0xB0) | 0x80);
block_32:
    temp_ret_9 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3_4, -1, 0x400);
    temp_r3_9 = temp_ret_9;
    if (temp_r3_9 == 0) {
        goto block_36;
    }
    fn_8002010C(temp_r3_9, 2U, (*( f32 *)(void *)&(temp_ret_9)), ((s32)0));
    M2C_FIELD(temp_r3_9, f32 *, 0x80) = (f32) M2C_FIELD(&lbl_16_rodata_150, f32 *, 0x78);
    M2C_FIELD(temp_r3_9, f32 *, 0x84) = (f32) M2C_FIELD(&lbl_16_rodata_150, f32 *, 0x7C);
    M2C_FIELD(temp_r3_9, f32 *, 0x88) = (f32) M2C_FIELD(&lbl_16_rodata_150, f32 *, 0x80);
    M2C_FIELD(temp_r3_9, s32 *, 0xA8) = (s32) M2C_FIELD(&lbl_16_rodata_150, u16 *, 0x84);
    M2C_FIELD(temp_r3_9, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_16_rodata_150, u16 *, 0x88), temp_r3_9, 0U, temp_r3_9 + 0x40, M2C_FIELD(&lbl_16_rodata_150, u16 *, 0x8A) | 0x1000);
    M2C_FIELD(temp_r3_9, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3_9, u16 *, 0xC8) | 0x2000);
    M2C_FIELD(temp_r3_9, M2C_UNK **, 0xC4) = (int *) (&fn_16_1E70);
    M2C_FIELD(temp_r3_9, u32 *, 0xE0) = arg0;
    if (arg0 == 0) {
        goto block_35;
    }
    M2C_FIELD(temp_r3_9, s32 *, 0xE4) = (s32) M2C_FIELD(arg0, s32 *, 0);
block_35:
    M2C_FIELD(temp_r3_9, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3_9, u8 *, 0xB0) | 0x80);
block_36:
    temp_ret_10 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3_4, -1, 0x400);
    temp_r3_10 = temp_ret_10;
    if (temp_r3_10 == 0) {
        goto block_40;
    }
    fn_8002010C(temp_r3_10, 2U, (*( f32 *)(void *)&(temp_ret_10)), ((s32)0));
    M2C_FIELD(temp_r3_10, f32 *, 0x80) = (f32) M2C_FIELD(&lbl_16_rodata_150, f32 *, 0x8C);
    M2C_FIELD(temp_r3_10, f32 *, 0x84) = (f32) M2C_FIELD(&lbl_16_rodata_150, f32 *, 0x90);
    M2C_FIELD(temp_r3_10, f32 *, 0x88) = (f32) M2C_FIELD(&lbl_16_rodata_150, f32 *, 0x94);
    M2C_FIELD(temp_r3_10, s32 *, 0xA8) = (s32) M2C_FIELD(&lbl_16_rodata_150, u16 *, 0x98);
    M2C_FIELD(temp_r3_10, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_16_rodata_150, u16 *, 0x9C), temp_r3_10, 0U, temp_r3_10 + 0x40, M2C_FIELD(&lbl_16_rodata_150, u16 *, 0x9E) | 0x1000);
    M2C_FIELD(temp_r3_10, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3_10, u16 *, 0xC8) | 0x2000);
    M2C_FIELD(temp_r3_10, M2C_UNK **, 0xC4) = (int *) (&fn_16_1E70);
    M2C_FIELD(temp_r3_10, u32 *, 0xE0) = arg0;
    if (arg0 == 0) {
        goto block_39;
    }
    M2C_FIELD(temp_r3_10, s32 *, 0xE4) = (s32) M2C_FIELD(arg0, s32 *, 0);
block_39:
    M2C_FIELD(temp_r3_10, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3_10, u8 *, 0xB0) | 0x80);
block_40:
    temp_ret_11 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3_4, -1, 0x400);
    temp_r3_11 = temp_ret_11;
    if (temp_r3_11 == 0) {
        goto block_44;
    }
    fn_8002010C(temp_r3_11, 2U, (*( f32 *)(void *)&(temp_ret_11)), ((s32)0));
    M2C_FIELD(temp_r3_11, f32 *, 0x80) = (f32) M2C_FIELD(&lbl_16_rodata_150, f32 *, 0xA0);
    M2C_FIELD(temp_r3_11, f32 *, 0x84) = (f32) M2C_FIELD(&lbl_16_rodata_150, f32 *, 0xA4);
    M2C_FIELD(temp_r3_11, f32 *, 0x88) = (f32) M2C_FIELD(&lbl_16_rodata_150, f32 *, 0xA8);
    M2C_FIELD(temp_r3_11, s32 *, 0xA8) = (s32) M2C_FIELD(&lbl_16_rodata_150, u16 *, 0xAC);
    M2C_FIELD(temp_r3_11, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_16_rodata_150, u16 *, 0xB0), temp_r3_11, 0U, temp_r3_11 + 0x40, M2C_FIELD(&lbl_16_rodata_150, u16 *, 0xB2) | 0x1000);
    M2C_FIELD(temp_r3_11, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3_11, u16 *, 0xC8) | 0x2000);
    M2C_FIELD(temp_r3_11, M2C_UNK **, 0xC4) = (int *) (&fn_16_1E70);
    M2C_FIELD(temp_r3_11, u32 *, 0xE0) = arg0;
    if (arg0 == 0) {
        goto block_43;
    }
    M2C_FIELD(temp_r3_11, s32 *, 0xE4) = (s32) M2C_FIELD(arg0, s32 *, 0);
block_43:
    M2C_FIELD(temp_r3_11, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3_11, u8 *, 0xB0) | 0x80);
block_44:
    temp_ret_12 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x400);
    temp_r3_12 = temp_ret_12;
    if (temp_r3_12 == 0) {
        goto block_47;
    }
    M2C_FIELD(temp_r3_12, s32 *, 0xC8) = 0;
    M2C_FIELD(temp_r3_12, f32 *, 0xC0) = (f32) lbl_16_rodata_23C;
    fn_8002010C(temp_r3_12, 1U, (*( f32 *)(void *)&(temp_ret_12)), ((s32)0));
    M2C_FIELD(temp_r3_12, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3_12, u8 *, 0xB0) | 0x80);
    M2C_FIELD(temp_r3_12, M2C_UNK **, 0x20) = (int *) (&fn_16_18A4);
    M2C_FIELD(temp_r3_12, s32 *, 0x2C) = 0;
    M2C_FIELD(temp_r3_12, u32 *, 0xCC) = arg0;
    if (arg0 == 0) {
        goto block_47;
    }
    M2C_FIELD(temp_r3_12, s32 *, 0xD0) = (s32) M2C_FIELD(arg0, s32 *, 0);
block_47:
    temp_r3_13 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x400);
    if (temp_r3_13 == 0) {
        goto block_54;
    }
    var_r29 = (unsigned char *) (temp_r3_13 + 0x38);
    M2C_FIELD(temp_r3_13, M2C_UNK **, 0x20) = (int *) (&fn_16_14B4);
    M2C_FIELD(temp_r3_13, u32 *, 0x21C) = arg0;
    if (arg0 == 0) {
        goto block_50;
    }
    M2C_FIELD(temp_r3_13, s32 *, 0x220) = (s32) M2C_FIELD(arg0, s32 *, 0);
block_50:
    fn_8015D1C4();
    var_r27 = 0;
loop_51:
    var_r28 = 0;
    var_r26 = (u8 *)&lbl_16_data_0 + 0x1D8;
loop_52:
    sp8 = M2C_FIELD(var_r26, f32 *, 0);
    spC = M2C_FIELD(var_r26, f32 *, 4);
    sp10 = M2C_FIELD(var_r26, f32 *, 8);
    fn_8015EAE8(var_r29, &sp8);
    var_r28 += 1;
    var_r26 += 0xC;
    var_r29 += 0xC;
    if (var_r28 < 5) {
        goto loop_52;
    }
    fn_8015D484(0x2000U, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    var_r27 += 1;
    if (var_r27 < 8) {
        goto loop_51;
    }
block_54:
    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3_14 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x400);
    if (temp_r3_14 == 0) {
        goto block_57;
    }
    M2C_FIELD(temp_r3_14, M2C_UNK **, 0x20) = (int *) (&fn_16_1B9C);
    M2C_FIELD(temp_r3_14, u32 *, 0x38) = arg0;
    if (arg0 == 0) {
        goto block_57;
    }
    M2C_FIELD(temp_r3_14, s32 *, 0x3C) = (s32) M2C_FIELD(arg0, s32 *, 0);
block_57:
    fn_16_1040(arg0);
    if ((void *) lbl_80386450 == NULL) {
        goto block_59;
    }
    M2C_FIELD(lbl_80386450, u32 *, 0x6FC) = arg0;
block_59:
    return;
}
