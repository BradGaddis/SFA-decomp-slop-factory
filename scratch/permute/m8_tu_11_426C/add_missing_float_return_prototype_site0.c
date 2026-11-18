#include "types.h"

M2C_UNK fn_11_3B74C(void *, s32);                   /* extern */
extern void fn_11_41E4();
extern void fn_11_4210();
__declspec(section ".data") extern M2C_UNK lbl_11_rodata_528;
__declspec(section ".data") extern M2C_UNK lbl_11_rodata_5F8;
__declspec(section ".data") extern M2C_UNK lbl_11_rodata_604;
__declspec(section ".data") extern f32 lbl_11_rodata_610;
__declspec(section ".data") extern f32 lbl_11_rodata_614;
__declspec(section ".data") extern f32 lbl_11_rodata_618;
__declspec(section ".data") extern f32 lbl_11_rodata_61C;
__declspec(section ".data") extern f32 lbl_11_rodata_620;
__declspec(section ".data") extern f32 lbl_11_rodata_624;
__declspec(section ".data") extern f32 lbl_11_rodata_628;
__declspec(section ".data") extern f32 lbl_11_rodata_62C;
__declspec(section ".data") extern f32 lbl_11_rodata_630;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802B2900;
extern M2C_UNK lbl_80386170;

void fn_11_426C(u8 *arg0) {
    s32 sp24;
    s32 sp20;
    u32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f30;
    f32 temp_f25;
    f32 temp_f26;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f24;
    f32 temp_f31;
    s32 var_r29;
    u32 *var_r30;

    if ((s16) M2C_FIELD(arg0, s16 *, 0xE4) > 0) {
        sp20 = M2C_FIELD(&lbl_11_rodata_5F8, s32 *, 4);
        sp1C = M2C_FIELD(&lbl_11_rodata_5F8, u32 *, 0);
        temp_f28 = lbl_11_rodata_610;
        var_r30 = &sp1C;
        sp24 = M2C_FIELD(&lbl_11_rodata_5F8, s32 *, 8);
        temp_f29 = lbl_11_rodata_614;
        temp_f30 = lbl_11_rodata_618;
        var_r29 = 0;
        temp_f31 = lbl_11_rodata_61C;
        temp_f24 = lbl_11_rodata_624;
        temp_f25 = lbl_11_rodata_620;
        temp_f26 = lbl_11_rodata_628;
        do {
            sp10 = M2C_FIELD(&lbl_11_rodata_604, f32 *, 0);
            sp14 = M2C_FIELD(&lbl_11_rodata_604, f32 *, 4);
            sp18 = M2C_FIELD(&lbl_11_rodata_604, f32 *, 8);
            sp10 = (M2C_FIELD(arg0, f32 *, 0x80) + ((temp_f28 * (f32) fn_801F9500()) / temp_f29)) - temp_f30;
            sp14 = temp_f31 + ((M2C_FIELD(arg0, f32 *, 0x84) + ((temp_f28 * (f32) fn_801F9500()) / temp_f29)) - temp_f30);
            sp18 = (M2C_FIELD(arg0, f32 *, 0x88) + ((temp_f28 * (f32) fn_801F9500()) / temp_f29)) - temp_f30;
            fn_800CA340((u32) &lbl_80386170, 0U, *var_r30, (u32) &sp10, 0U, 0U, 1U, temp_f25 + ((temp_f24 * (f32) fn_801F9500()) / temp_f29));
            sp8 = M2C_FIELD(&lbl_80386170, s32 *, 0);
            spC = M2C_FIELD(&lbl_80386170, s32 *, 4);
            fn_800D2718(&sp8, M2C_FIELD(&lbl_80386170, s32 *, 0));
            var_r29 += 1;
            var_r30 += 4;
        } while (var_r29 < 3);
        fn_800969D0((u32) M2C_FIELD(arg0, s16 *, 0x100), (u32) (arg0 + 0x80));
        fn_8009145C(0x82U, (u32) (arg0 + 0x80), 0U, 0U, lbl_11_rodata_62C, lbl_11_rodata_630);
        fn_11_3B74C(arg0, M2C_FIELD(arg0, s32 *, 0xFC));
        fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
    }
}

u32 fn_11_4534(s32 arg0, void *arg1, s32 arg2) {
    M2C_UNK sp8;
    f32 temp_f1;
    f32 var_f1;
    s32 temp_r31;
    s32 var_r31;
    u32 temp_r3;
    u32 temp_ret;
    void *temp_r4;
    void *temp_r5;

    var_r31 = arg2;
    if ((var_r31 < 0) || ((u32) var_r31 >= 0x1AU)) {
        return 0U;
    }
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E) == 1) {
        var_r31 += 0xE;
    }
    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x110);
    temp_r3 = temp_ret;
    if (temp_r3 != 0) {
        fn_8002010C(temp_r3, 2U, M2C_BITWISE(f32, temp_ret));
        M2C_FIELD(temp_r3, void (**)(void *), 0x20) = (void (*)(void *)) (fn_11_426C);
        temp_r31 = var_r31 * 8;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = (int *) (&fn_11_41E4);
        M2C_FIELD(temp_r3, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(((u8 *)&lbl_11_rodata_528 + temp_r31), u16 *, 2), temp_r3, 0U, temp_r3 + 0x40, 0x21FFU);
        temp_r5 = (u8 *)&lbl_11_rodata_528 + temp_r31;
        M2C_FIELD(temp_r3, s32 *, 0xA8) = (s32) *((u8 *)&temp_r31 + lbl_11_rodata_528);
        M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0xA00);
        if (M2C_FIELD(temp_r5, u16 *, 4) & 1) {
            M2C_FIELD(temp_r3, M2C_UNK **, 0xC4) = (int *) (&fn_11_4210);
        }
        temp_r4 = M2C_FIELD(arg1, void **, 0);
        M2C_FIELD(temp_r3, s32 *, 0x94) = (s32) M2C_FIELD(M2C_FIELD(arg1, void **, 4), s32 *, 4);
        if (temp_r4 != NULL) {
            M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) M2C_FIELD(temp_r4, f32 *, 0);
            M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) M2C_FIELD(temp_r4, f32 *, 4);
            M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) M2C_FIELD(temp_r4, f32 *, 8);
        }
        M2C_FIELD(temp_r3, s32 *, 0xFC) = (s32) M2C_FIELD(arg1, s32 *, 8);
        M2C_FIELD(temp_r3, f32 *, 0xE0) = (f32) lbl_11_rodata_630;
        var_f1 = M2C_FIELD(temp_r3, f32 *, 0x84);
        M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) (var_f1 + M2C_FIELD(temp_r3, f32 *, 0xE0));
        if (M2C_FIELD(temp_r5, u16 *, 4) & 8) {
            M2C_FIELD(temp_r3, s32 *, 0x94) = (s32) (u16) (M2C_FIELD(temp_r3, s32 *, 0x94) - 0x4000);
            extern f32 fn_8015F068(s32);  /* declare once at file scope; the implicit int return forces an int->float conversion */

            M2C_FIELD(...) = (f32) ((lbl_11_rodata_61C * fn_8015F068(M2C_FIELD(temp_r3, s32 *, 0x94))) + M2C_FIELD(temp_r3, f32 *, 0x80));
            var_f1 = fn_8015EFD0(M2C_FIELD(temp_r3, s32 *, 0x94));
            M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) ((lbl_11_rodata_61C * var_f1) + M2C_FIELD(temp_r3, f32 *, 0x88));
        }
        M2C_FIELD(temp_r3, s16 *, 0x100) = (s16) M2C_FIELD(((u8 *)&lbl_11_rodata_528 + temp_r31), s16 *, 6);
        temp_f1 = M2C_BITWISE(f32, fn_80066520(temp_r3 + 0x80, (u32) &sp8, temp_r3, 0xCU, var_f1)) + M2C_FIELD(temp_r3, f32 *, 0xE0);
        if (temp_f1 > M2C_FIELD(temp_r3, f32 *, 0x84)) {
            M2C_FIELD(temp_r3, f32 *, 0x84) = temp_f1;
        }
    }
    return temp_r3;
}
