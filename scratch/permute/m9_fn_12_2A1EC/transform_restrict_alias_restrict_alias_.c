#include "types.h"

extern M2C_UNK fn_80011CCC();                      /* extern */
extern void fn_12_1FFFC();
extern void fn_12_200EC();
extern void fn_12_23208();
extern void fn_12_255EC();
extern void fn_12_255FC();
extern void fn_12_25698();
extern void fn_12_256C4();
extern void fn_12_25A2C();
extern void fn_12_25A74();
extern void fn_12_25C48();
extern void fn_12_25C74();
__declspec(section ".data") extern s16 lbl_12_data_ED8;
__declspec(section ".data") extern M2C_UNK lbl_12_rodata_F08;
__declspec(section ".data") extern M2C_UNK lbl_12_rodata_F18;
__declspec(section ".data") extern M2C_UNK lbl_12_rodata_F20;
extern M2C_UNK lbl_80230734;
extern M2C_UNK lbl_802B2900;

u32 fn_12_2A1EC(s32 arg0, void * __restrict arg1, void * __restrict arg2, s32 arg3) {
    void *self = arg1;
    s16 *var_r26_2;
    s16 temp_r3_6;
    s32 var_r25;
    s32 var_r27;
    s32 var_r31;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r3_5;
    u32 temp_r3_7;
    u32 temp_r3_8;
    u32 temp_r7;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 var_r26;
    u32 var_r29;

    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x400);
    temp_r3 = temp_ret;
    if (temp_r3 == 0) {
        goto block_25;
    }
    M2C_FIELD(temp_r3, s16 *, 0xE) = 0x1E0;
    fn_8002010C(temp_r3, 4U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
    fn_8001F4C0((void *) temp_r3, 0x7D0);
    M2C_FIELD(temp_r3, s16 *, 0xE4) = 0;
    M2C_FIELD(temp_r3, M2C_UNK **, 0x1C) = &lbl_12_rodata_F18;
    M2C_FIELD(temp_r3, s16 *, 0xC8) = 0xC820;
    M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_12_25C74);
    M2C_FIELD(temp_r3, M2C_UNK **, 0x24) = (int *) (&fn_12_25C48);
    M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
    M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *) (&fn_12_25A74);
    M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = (int *) (&fn_12_25A2C);
    M2C_FIELD(temp_r3, M2C_UNK **, 0xC4) = (int *) (&fn_12_200EC);
    M2C_FIELD(temp_r3, s32 *, 0x1B0) = arg3;
    M2C_FIELD(temp_r3, s32 *, 0x1A8) = 0;
    M2C_FIELD(temp_r3, s32 *, 0x1A4) = 0;
    M2C_FIELD(temp_r3, s32 *, 0x1A0) = 0;
    M2C_FIELD(temp_r3, s16 *, 0x19A) = 0;
    M2C_FIELD(temp_r3, s16 *, 0x19C) = 1;
    M2C_FIELD(temp_r3, s16 *, 0x19E) = 0;
    M2C_FIELD(temp_r3, s16 *, 0x1D0) = 0;
    M2C_FIELD(temp_r3, s16 *, 0x1D2) = 0;
    M2C_FIELD(temp_r3, f32 *, 0x100) = (f32) M2C_FIELD(self, f32 *, 0);
    M2C_FIELD(temp_r3, f32 *, 0x104) = (f32) M2C_FIELD(self, f32 *, 4);
    M2C_FIELD(temp_r3, f32 *, 0x108) = (f32) M2C_FIELD(self, f32 *, 8);
    M2C_FIELD(temp_r3, s16 *, 0x10C) = (s16) M2C_FIELD(arg2, s16 *, 0);
    M2C_FIELD(temp_r3, s16 *, 0x10E) = (s16) M2C_FIELD(arg2, s16 *, 2);
    M2C_FIELD(temp_r3, s16 *, 0x110) = (s16) M2C_FIELD(arg2, s16 *, 4);
    fn_800139B8(temp_r3 + 0x114, temp_r3 + 0x10C, 0, temp_r3 + 0x100);
    M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) M2C_FIELD(temp_r3, f32 *, 0x100);
    M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) M2C_FIELD(temp_r3, f32 *, 0x104);
    M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) M2C_FIELD(temp_r3, f32 *, 0x108);
    M2C_FIELD(temp_r3, s32 *, 0x90) = (s32) M2C_FIELD(temp_r3, s16 *, 0x10C);
    M2C_FIELD(temp_r3, s32 *, 0x94) = (s32) M2C_FIELD(temp_r3, s16 *, 0x10E);
    M2C_FIELD(temp_r3, s32 *, 0x98) = (s32) M2C_FIELD(temp_r3, s16 *, 0x110);
    fn_80011CCC(temp_r3 + 0x40, temp_r3 + 0x114);
    temp_r3_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x400);
    if (temp_r3_2 == 0) {
        goto block_3;
    }
    M2C_FIELD(temp_r3_2, s16 *, 0xE) = 0x2DC;
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0x1C) = &lbl_12_rodata_F20;
    M2C_FIELD(temp_r3_2, s32 *, 0x2D8) = (s32) (temp_r3 + 0x168);
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0x28) = (int *) (&fn_12_23208);
block_3:
    M2C_FIELD(temp_r3, u32 *, 0x168) = temp_r3_2;
    temp_r3_3 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x400);
    if (temp_r3_3 == 0) {
        goto block_5;
    }
    M2C_FIELD(temp_r3_3, s16 *, 0xE) = 0x2DC;
    M2C_FIELD(temp_r3_3, M2C_UNK **, 0x1C) = &lbl_12_rodata_F20;
    M2C_FIELD(temp_r3_3, s32 *, 0x2D8) = (s32) (temp_r3 + 0x16C);
    M2C_FIELD(temp_r3_3, M2C_UNK **, 0x28) = (int *) (&fn_12_23208);
block_5:
    M2C_FIELD(temp_r3, u32 *, 0x16C) = temp_r3_3;
    temp_r3_4 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x400);
    if (temp_r3_4 == 0) {
        goto block_7;
    }
    M2C_FIELD(temp_r3_4, s16 *, 0xE) = 0x2DC;
    M2C_FIELD(temp_r3_4, M2C_UNK **, 0x1C) = &lbl_12_rodata_F20;
    M2C_FIELD(temp_r3_4, s32 *, 0x2D8) = (s32) (temp_r3 + 0x170);
    M2C_FIELD(temp_r3_4, M2C_UNK **, 0x28) = (int *) (&fn_12_23208);
block_7:
    M2C_FIELD(temp_r3, u32 *, 0x170) = temp_r3_4;
    var_r26 = temp_r3;
    var_r25 = 0;
loop_8:
    temp_r3_5 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x400);
    if (temp_r3_5 == 0) {
        goto block_10;
    }
    M2C_FIELD(temp_r3_5, s16 *, 0xE) = 0x2DC;
    M2C_FIELD(temp_r3_5, M2C_UNK **, 0x1C) = &lbl_12_rodata_F20;
    M2C_FIELD(temp_r3_5, s32 *, 0x2D8) = (s32) (var_r26 + 0x174);
    M2C_FIELD(temp_r3_5, M2C_UNK **, 0x28) = (int *) (&fn_12_23208);
block_10:
    var_r25 += 1;
    M2C_FIELD(var_r26, u32 *, 0x174) = temp_r3_5;
    var_r26 += 4;
    if (var_r25 < 9) {
        goto loop_8;
    }
    M2C_FIELD(temp_r3, s16 *, 0x198) = 0;
    temp_r7 = M2C_FIELD(temp_r3, u32 *, 0x168);
    if (temp_r7 == 0) {
        goto block_14;
    }
    if ((u32) M2C_FIELD(temp_r3, u32 *, 0x16C) == 0) {
        goto block_14;
    }
    fn_800950A4(temp_r3 + 0x144, temp_r7 + 0x38, (u32) (&lbl_80230734 + 0x174));
    fn_80094D18(temp_r3 + 0x144, 1, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    goto block_15;
block_14:
    fn_8003CFD0((u32) &lbl_802B2900, temp_r3);
    return 0U;
block_15:
    var_r31 = 0;
    var_r26_2 = &lbl_12_data_ED8;
    var_r29 = temp_r3;
    var_r27 = 0;
loop_16:
    temp_r3_6 = *var_r26_2;
    if ((temp_r3_6 < 0) != 0) {
        goto block_18;
    }
    M2C_FIELD(var_r29, s16 *, 0x1B4) = fn_80067D2C((u32) temp_r3_6, M2C_FIELD(temp_r3, u32 *, 0x10), M2C_FIELD(temp_r3, u32 *, 0x170) + (var_r27 + 0x38), 0U, 0x1830U);
    goto block_19;
block_18:
    M2C_FIELD(var_r29, s16 *, 0x1B4) = -1;
block_19:
    var_r31 += 1;
    var_r27 += 0x30;
    var_r29 += 2;
    var_r26_2 += 2;
    if (var_r31 < 0xE) {
        goto loop_16;
    }
    temp_ret_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x400);
    temp_r3_7 = temp_ret_2;
    if (temp_r3_7 == 0) {
        goto block_24;
    }
    M2C_FIELD(temp_r3_7, s16 *, 0xE) = 0x110;
    fn_8002010C(temp_r3_7, 4U, (*( f32 *)(void *)&(temp_ret_2)), ((s32)0));
    fn_8001F4C0((void *) temp_r3_7, 0xFA0);
    M2C_FIELD(temp_r3_7, s16 *, 0xE4) = 0;
    M2C_FIELD(temp_r3_7, M2C_UNK **, 0x1C) = &lbl_12_rodata_F08;
    M2C_FIELD(temp_r3_7, s16 *, 0xC8) = 0xC820;
    M2C_FIELD(temp_r3_7, M2C_UNK **, 0x20) = (int *) (&fn_12_256C4);
    M2C_FIELD(temp_r3_7, M2C_UNK **, 0x24) = (int *) (&fn_12_25698);
    M2C_FIELD(temp_r3_7, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_7, u16 *, 6) | 1);
    M2C_FIELD(temp_r3_7, M2C_UNK **, 0x2C) = (int *) (&fn_12_255FC);
    M2C_FIELD(temp_r3_7, M2C_UNK **, 0x28) = (int *) (&fn_12_255EC);
    M2C_FIELD(temp_r3_7, M2C_UNK **, 0xC4) = (int *) (&fn_12_1FFFC);
    M2C_FIELD(temp_r3_7, s32 *, 0x100) = (s32) (temp_r3 + 0x1AC);
    temp_r3_8 = M2C_FIELD(temp_r3, u32 *, 0x170);
    if (!temp_r3_8) {
        goto block_23;
    }
    M2C_FIELD(temp_r3_7, s16 *, 0x104) = fn_80067D2C(0x215U, temp_r3_7, temp_r3_8 + 0x278, 0U, 0x1830U);
    M2C_FIELD(temp_r3_7, s16 *, 0x106) = 1;
block_23:
    M2C_FIELD(temp_r3_7, f32 *, 0x80) = (f32) M2C_FIELD(temp_r3, f32 *, 0x80);
    M2C_FIELD(temp_r3_7, f32 *, 0x84) = (f32) M2C_FIELD(temp_r3, f32 *, 0x84);
    M2C_FIELD(temp_r3_7, f32 *, 0x88) = (f32) M2C_FIELD(temp_r3, f32 *, 0x88);
    M2C_FIELD(temp_r3_7, s32 *, 0x90) = (s32) M2C_FIELD(temp_r3, s32 *, 0x90);
    M2C_FIELD(temp_r3_7, s32 *, 0x94) = (s32) M2C_FIELD(temp_r3, s32 *, 0x94);
    M2C_FIELD(temp_r3_7, s32 *, 0x98) = (s32) M2C_FIELD(temp_r3, s32 *, 0x98);
    fn_800159AC(temp_r3_7 + 0x40, temp_r3 + 0x40);
block_24:
    M2C_FIELD(temp_r3, u32 *, 0x1AC) = temp_r3_7;
    M2C_FIELD(temp_r3, s16 *, 0x1D4) = -1;
block_25:
    return temp_r3;
}
