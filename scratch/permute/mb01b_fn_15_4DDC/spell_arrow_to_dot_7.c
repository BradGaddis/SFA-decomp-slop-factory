#include "types.h"

typedef struct S_fn_15_4DDC_0 {
    u8 pad_000[0x10];
    u8 * f_010;
    u8 pad_014[0x5C];
    f32 f_070;
    f32 f_074;
    f32 f_078;
    u8 pad_07C[0x50];
    u8 f_0CC;
    u8 pad_0CD[0x33];
    s32 f_100;
    s32 f_104;
    s32 f_108;
    s32 f_10C;
} S_fn_15_4DDC_0;
extern void fn_8003D75C(u8 *);
extern void fn_8005E564(u32, void *, u32);
extern void fn_800D22B4(void *, f32, f32);
extern M2C_UNK fn_800D2698();
extern void fn_800D2D78(void *, u32);
extern const f32 lbl_15_rodata_1B8;
extern const f32 lbl_15_rodata_EC;
extern const f32 lbl_15_rodata_F4;
extern u8 lbl_15_rodata_130[];
extern u8 lbl_15_rodata_148[];
extern u8 lbl_15_rodata_1B4[];
extern u8 lbl_15_rodata_1C0[];
extern u8 lbl_15_rodata_1DC[];
extern u8 lbl_15_rodata_A8[];
extern u8 lbl_15_rodata_C0[];
extern u8 lbl_15_rodata_D8[];
extern u8 lbl_15_rodata_F8[];
extern u8 lbl_80386170[];

void fn_15_4DDC(S_fn_15_4DDC_0 *arg0) {
    f32 sp8C;
    f32 sp88;
    f32 sp84;
    f32 sp80;
    f32 sp7C;
    f32 sp78;
    f32 sp74;
    f32 sp70;
    f32 sp6C;
    f32 sp68;
    f32 sp64;
    f32 sp60;
    s32 sp5C;
    s32 sp58;
    s32 sp54;
    s32 sp50;
    M2C_UNK sp48;
    M2C_UNK sp40;
    s32 sp3C;
    s32 sp38;
    M2C_UNK sp30;
    s32 sp2C;
    s32 sp28;
    M2C_UNK sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f1;
    f32 var_f1;
    u8 *temp_r31;
    void *temp_r30;

    temp_r31 = arg0->f_010;
    temp_r30 = M2C_FIELD(M2C_FIELD(temp_r31, void **, 0x10), void **, 0x10);
    if (((u8) M2C_FIELD(temp_r30, u8 *, 0x12D) != 0) && ((s16) M2C_FIELD(temp_r31, s16 *, 0xDE) > 0)) {
        arg0->f_0CC = 0x1E;
    } else {
        arg0->f_0CC = 0x10;
    }
    fn_8003D75C(arg0->pad_000);
    if ((u8) M2C_FIELD(temp_r31, u8 *, 0x109) == 1) {
        sp58 = arg0->f_100;
        sp5C = arg0->f_104;
        fn_800D22B4(&sp58, *lbl_15_rodata_1B4, *lbl_15_rodata_1C0);
        fn_800D31D8((u32) &arg0->f_100, 0U, *lbl_15_rodata_130);
        sp50 = (*arg0).f_108;
        sp54 = arg0->f_10C;
        fn_800D22B4(&sp50, *lbl_15_rodata_1B4, *lbl_15_rodata_1C0);
        fn_800D31D8((u32) &arg0->f_108, 0U, *lbl_15_rodata_130);
        sp84 = arg0->f_070;
        sp88 = arg0->f_074;
        sp8C = arg0->f_078 - *lbl_15_rodata_148;
        fn_800D335C((u32) &sp48, 0U, 0U, 0xC0U, (u32) &sp84, 0U, 0U, 1U, *lbl_15_rodata_F8);
        sp78 = M2C_FIELD(lbl_15_rodata_A8, f32 *, 0);
        sp7C = M2C_FIELD(lbl_15_rodata_A8, f32 *, 4);
        sp80 = M2C_FIELD(lbl_15_rodata_A8, f32 *, 8);
        sp78 = M2C_FIELD(temp_r31, f32 *, 0x40) * *lbl_15_rodata_D8;
        sp7C = M2C_FIELD(temp_r31, f32 *, 0x44) * *lbl_15_rodata_D8;
        sp80 = M2C_FIELD(temp_r31, f32 *, 0x48) * *lbl_15_rodata_D8;
        temp_f1 = M2C_BITWISE(f32, fn_800D335C((u32) &sp40, (u32) lbl_80386170, 0U, 0xD2U, (u32) (temp_r31 + 0x70), 0U, 0U, 1U, lbl_15_rodata_EC));
        sp38 = M2C_FIELD(lbl_80386170, s32 *, 0);
        sp3C = M2C_FIELD(lbl_80386170, s32 *, 4);
        fn_800D2698(&sp38, (u32) &sp78, 0U, 0U, temp_f1);
        M2C_FIELD(temp_r31, u8 *, 0x109) = 0U;
    }
    if ((u8) M2C_FIELD(temp_r31, u8 *, 0x10A) == 1) {
        fn_8005E564(M2C_FIELD(M2C_FIELD(arg0->f_010, void **, 0x10), u32 *, 0x10), &arg0->f_070, 0x14U);
        M2C_FIELD(temp_r31, u8 *, 0x10A) = 0U;
    }
    if ((u8) M2C_FIELD(temp_r31, u8 *, 0x107) == 1) {
        if ((u8) M2C_FIELD(temp_r31, u8 *, 0x104) < 4U) {
            var_f1 = M2C_FIELD(temp_r30, f32 *, 0xDC) - lbl_15_rodata_F4;
        } else {
            var_f1 = lbl_15_rodata_F4 + M2C_FIELD(temp_r30, f32 *, 0xDC);
        }
        sp6C = var_f1 - arg0->f_070;
        sp70 = M2C_FIELD(temp_r30, f32 *, 0xE0) - arg0->f_074;
        sp74 = M2C_FIELD(temp_r30, f32 *, 0xE4) - arg0->f_078;
        fn_800284DC((u32) arg0, (u32) &arg0->f_070, (u32) &sp6C, 0x79U);
        M2C_FIELD(temp_r31, u8 *, 0x107) = 0U;
    }
    if ((u8) M2C_FIELD(temp_r31, u8 *, 0x108) == 1) {
        sp60 = *lbl_15_rodata_C0;
        sp64 = *lbl_15_rodata_C0;
        sp68 = lbl_15_rodata_1B8;
        fn_800D335C((u32) &sp30, (u32) &arg0->f_100, (u32) arg0, 0xCFU, (u32) &sp60, 0U, 0U, 1U, lbl_15_rodata_EC);
        sp28 = arg0->f_100;
        sp2C = arg0->f_104;
        fn_800D2D78(&sp28, (u32) &arg0->f_070);
        fn_800D335C((u32) &sp20, (u32) &arg0->f_108, (u32) arg0, 0x91U, (u32) &sp60, 0U, 0U, 1U, *lbl_15_rodata_1DC);
        sp18 = arg0->f_108;
        sp1C = arg0->f_10C;
        fn_800D2D78(&sp18, (u32) &arg0->f_070);
        M2C_FIELD(temp_r31, u8 *, 0x108) = 0U;
    }
    if ((u8) M2C_FIELD(temp_r31, u8 *, 0x108) == 2) {
        sp10 = arg0->f_100;
        sp14 = arg0->f_104;
        fn_800D22B4(&sp10, *lbl_15_rodata_1B4, *lbl_15_rodata_1C0);
        fn_800D31D8((u32) &arg0->f_100, 0U, *lbl_15_rodata_130);
        sp8 = arg0->f_108;
        spC = arg0->f_10C;
        fn_800D22B4(&sp8, *lbl_15_rodata_1B4, *lbl_15_rodata_1C0);
        fn_800D31D8((u32) &arg0->f_108, 0U, *lbl_15_rodata_130);
        M2C_FIELD(temp_r31, u8 *, 0x108) = 0U;
    }
}
