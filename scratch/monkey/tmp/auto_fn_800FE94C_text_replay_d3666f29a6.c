#include "types.h"
extern u32 fn_800FED14();
extern u32 fn_8010127C();
extern u32 fn_80101844();

extern void fn_801018F4();
__declspec(section ".data") extern M2C_UNK lbl_8025B960;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern M2C_UNK lbl_802D94D0;
__declspec(section ".data") extern M2C_UNK lbl_802D95B0;
extern s16 lbl_80386318;
extern s16 lbl_8038631A;
extern f32 lbl_80386320;
extern u32 lbl_80386328;
extern u32 lbl_80386338;
extern const f32 lbl_80389D50;
extern const f32 lbl_80389D54;
extern const f32 lbl_80389D58;
extern const f32 lbl_80389D5C;
extern const f32 lbl_80389D74;
extern const f32 lbl_80389D78;
extern const f32 lbl_80389DA8;
extern const f32 lbl_80389DB0;
extern f32 lbl_80389DB4;
extern f32 lbl_80389DB8;
extern f32 lbl_80389DBC;

extern M2C_UNK fn_800FE364;
extern M2C_UNK fn_800FE30C;
extern M2C_UNK fn_800FCEA4;
u32 fn_800FE94C(u32 arg0, u32 arg1) {
    M2C_UNK *var_r28;
    M2C_UNK *var_r7;
    f32 var_f0;
    f32 var_f1;
    s32 var_ctr;
    s32 var_ctr_2;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 var_r29;
    u32 var_r5;

    temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x170U);
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, u32 *, 0x38) = arg1;
        M2C_FIELD(temp_r3, f32 *, 0x48) = (f32) lbl_80389DA8;
        var_r5 = temp_r3;
        M2C_FIELD(temp_r3, f32 *, 0x50) = (f32) lbl_80389D50;
        M2C_FIELD(temp_r3, f32 *, 0x54) = (f32) lbl_80389D50;
        M2C_FIELD(temp_r3, f32 *, 0x60) = (f32) lbl_80389D5C;
        M2C_FIELD(temp_r3, f32 *, 0x64) = (f32) lbl_80389D5C;
        M2C_FIELD(temp_r3, s32 *, 0x68) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x6C) = 0;
        M2C_FIELD(temp_r3, f32 *, 0x70) = (f32) lbl_80389D50;
        M2C_FIELD(temp_r3, f32 *, 0x74) = (f32) lbl_80389D50;
        M2C_FIELD(temp_r3, f32 *, 0x78) = (f32) lbl_80389D5C;
        M2C_FIELD(temp_r3, f32 *, 0x7C) = (f32) lbl_80389D5C;
        M2C_FIELD(temp_r3, s32 *, 0x80) = 0x01000014;
        M2C_FIELD(temp_r3, f32 *, 0xA0) = (f32) lbl_80389D50;
        M2C_FIELD(temp_r3, f32 *, 0xA4) = (f32) lbl_80389DB0;
        M2C_FIELD(temp_r3, f32 *, 0xA8) = (f32) lbl_80389DB4;
        M2C_FIELD(temp_r3, f32 *, 0xAC) = (f32) lbl_80389D5C;
        M2C_FIELD(temp_r3, f32 *, 0xB0) = (f32) lbl_80389D50;
        M2C_FIELD(temp_r3, f32 *, 0xB4) = (f32) lbl_80389DB8;
        M2C_FIELD(temp_r3, f32 *, 0xB8) = (f32) lbl_80389DBC;
        M2C_FIELD(temp_r3, f32 *, 0xBC) = (f32) lbl_80389D74;
        var_ctr = 2;
        do {
            M2C_FIELD(var_r5, f32 *, 0xC0) = (f32) M2C_FIELD(temp_r3, f32 *, 0xA0);
            M2C_FIELD(var_r5, f32 *, 0xC4) = (f32) M2C_FIELD(temp_r3, f32 *, 0xA4);
            M2C_FIELD(var_r5, f32 *, 0xC8) = (f32) M2C_FIELD(temp_r3, f32 *, 0xA8);
            M2C_FIELD(var_r5, f32 *, 0xCC) = (f32) M2C_FIELD(temp_r3, f32 *, 0xAC);
            M2C_FIELD(var_r5, f32 *, 0x100) = (f32) M2C_FIELD(temp_r3, f32 *, 0xB0);
            M2C_FIELD(var_r5, f32 *, 0x104) = (f32) M2C_FIELD(temp_r3, f32 *, 0xB4);
            M2C_FIELD(var_r5, f32 *, 0x108) = (f32) M2C_FIELD(temp_r3, f32 *, 0xB8);
            M2C_FIELD(var_r5, f32 *, 0x10C) = (f32) M2C_FIELD(temp_r3, f32 *, 0xBC);
            M2C_FIELD(var_r5, f32 *, 0xD0) = (f32) M2C_FIELD(temp_r3, f32 *, 0xA0);
            M2C_FIELD(var_r5, f32 *, 0xD4) = (f32) M2C_FIELD(temp_r3, f32 *, 0xA4);
            M2C_FIELD(var_r5, f32 *, 0xD8) = (f32) M2C_FIELD(temp_r3, f32 *, 0xA8);
            M2C_FIELD(var_r5, f32 *, 0xDC) = (f32) M2C_FIELD(temp_r3, f32 *, 0xAC);
            M2C_FIELD(var_r5, f32 *, 0x110) = (f32) M2C_FIELD(temp_r3, f32 *, 0xB0);
            M2C_FIELD(var_r5, f32 *, 0x114) = (f32) M2C_FIELD(temp_r3, f32 *, 0xB4);
            M2C_FIELD(var_r5, f32 *, 0x118) = (f32) M2C_FIELD(temp_r3, f32 *, 0xB8);
            M2C_FIELD(var_r5, f32 *, 0x11C) = (f32) M2C_FIELD(temp_r3, f32 *, 0xBC);
            var_r5 += 0x20;
            var_ctr -= 1;
        } while (var_ctr != 0);
        fn_80020288(temp_r3, 0U);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) ((void (*)(...)) ((int *)(&fn_801018F4)));
        M2C_FIELD(temp_r3, void (**)(void *), 0x24) = (void (*)(void *))(fn_80101844);
        M2C_FIELD(temp_r3, void (**)(void *), 0x2C) = (void (*)(void *))(fn_8010127C);
        M2C_FIELD(temp_r3, void (**)(), 0x28) = (void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))(fn_800FED14)))))))))))))))))))))))))))))))));
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
        lbl_8038631A = 0;
        lbl_80386328 = temp_r3;
        temp_r3_2 = fn_8003D1D4((u32) &lbl_802B2900, temp_r3, -1U, 0x38U);
        if (temp_r3_2 != 0) {
            fn_80020288(temp_r3_2, 0U);
            M2C_FIELD(temp_r3_2, void (**)(), 0x20) = (void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) (fn_800FE364)))))))))))))));
            M2C_FIELD(temp_r3_2, void (**)(s32), 0x2C) = (void (*)(int)) (fn_800FE30C);
            var_r7 = &lbl_802D95B0;
            M2C_FIELD(temp_r3_2, void (**)(), 0x28) = (void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) (fn_800FCEA4)))))))))))))));
            M2C_FIELD(temp_r3_2, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_2, u16 *, 6) | 1);
            var_ctr_2 = 0x20;
            do {
                M2C_FIELD(var_r7, f32 *, 0x10) = (f32) lbl_80389D50;
                M2C_FIELD(var_r7, f32 *, 0x14) = (f32) lbl_80389D50;
                M2C_FIELD(var_r7, f32 *, 0x18) = (f32) lbl_80389D54;
                M2C_FIELD(var_r7, f32 *, 0x1C) = (f32) lbl_80389D54;
                M2C_FIELD(var_r7, f32 *, 0x20) = (f32) lbl_80389D58;
                M2C_FIELD(var_r7, f32 *, 0x24) = (f32) lbl_80389D58;
                M2C_FIELD(var_r7, s32 *, 0x28) = 0;
                M2C_FIELD(var_r7, s32 *, 0x2C) = 4;
                M2C_FIELD(var_r7, f32 *, 0x30) = (f32) lbl_80389D5C;
                M2C_FIELD(var_r7, f32 *, 0x34) = (f32) lbl_80389D5C;
                M2C_FIELD(var_r7, f32 *, 0x38) = (f32) lbl_80389D5C;
                M2C_FIELD(var_r7, f32 *, 0x3C) = (f32) lbl_80389D5C;
                M2C_FIELD(var_r7, s32 *, 0x40) = 0x01020014;
                M2C_FIELD(var_r7, s32 *, 0x44) = (s32) M2C_FIELD(&lbl_8025B960, s32 *, 0x1C);
                M2C_FIELD(var_r7, f32 *, 0x70) = (f32) lbl_80389D50;
                M2C_FIELD(var_r7, f32 *, 0x74) = (f32) lbl_80389D50;
                M2C_FIELD(var_r7, f32 *, 0x78) = (f32) lbl_80389D54;
                M2C_FIELD(var_r7, f32 *, 0x7C) = (f32) lbl_80389D54;
                M2C_FIELD(var_r7, f32 *, 0x80) = (f32) lbl_80389D58;
                M2C_FIELD(var_r7, f32 *, 0x84) = (f32) lbl_80389D58;
                M2C_FIELD(var_r7, s32 *, 0x88) = 0;
                M2C_FIELD(var_r7, s32 *, 0x8C) = 4;
                M2C_FIELD(var_r7, f32 *, 0x90) = (f32) lbl_80389D5C;
                M2C_FIELD(var_r7, f32 *, 0x94) = (f32) lbl_80389D5C;
                M2C_FIELD(var_r7, f32 *, 0x98) = (f32) lbl_80389D5C;
                M2C_FIELD(var_r7, f32 *, 0x9C) = (f32) lbl_80389D5C;
                M2C_FIELD(var_r7, s32 *, 0xA0) = 0x01020014;
                M2C_FIELD(var_r7, s32 *, 0xA4) = (s32) M2C_FIELD(&lbl_8025B960, s32 *, 0x1C);
                M2C_FIELD(var_r7, f32 *, 0xD0) = (f32) lbl_80389D50;
                M2C_FIELD(var_r7, f32 *, 0xD4) = (f32) lbl_80389D50;
                M2C_FIELD(var_r7, f32 *, 0xD8) = (f32) lbl_80389D54;
                M2C_FIELD(var_r7, f32 *, 0xDC) = (f32) lbl_80389D54;
                M2C_FIELD(var_r7, f32 *, 0xE0) = (f32) lbl_80389D58;
                M2C_FIELD(var_r7, f32 *, 0xE4) = (f32) lbl_80389D58;
                M2C_FIELD(var_r7, s32 *, 0xE8) = 0;
                M2C_FIELD(var_r7, s32 *, 0xEC) = 4;
                M2C_FIELD(var_r7, f32 *, 0xF0) = (f32) lbl_80389D5C;
                M2C_FIELD(var_r7, f32 *, 0xF4) = (f32) lbl_80389D5C;
                M2C_FIELD(var_r7, f32 *, 0xF8) = (f32) lbl_80389D5C;
                M2C_FIELD(var_r7, f32 *, 0xFC) = (f32) lbl_80389D5C;
                M2C_FIELD(var_r7, s32 *, 0x100) = 0x01020014;
                M2C_FIELD(var_r7, s32 *, 0x104) = (s32) M2C_FIELD(&lbl_8025B960, s32 *, 0x1C);
                M2C_FIELD(var_r7, f32 *, 0x130) = (f32) lbl_80389D50;
                M2C_FIELD(var_r7, f32 *, 0x134) = (f32) lbl_80389D50;
                M2C_FIELD(var_r7, f32 *, 0x138) = (f32) lbl_80389D54;
                M2C_FIELD(var_r7, f32 *, 0x13C) = (f32) lbl_80389D54;
                M2C_FIELD(var_r7, f32 *, 0x140) = (f32) lbl_80389D58;
                M2C_FIELD(var_r7, f32 *, 0x144) = (f32) lbl_80389D58;
                M2C_FIELD(var_r7, s32 *, 0x148) = 0;
                M2C_FIELD(var_r7, s32 *, 0x14C) = 4;
                M2C_FIELD(var_r7, f32 *, 0x150) = (f32) lbl_80389D5C;
                M2C_FIELD(var_r7, f32 *, 0x154) = (f32) lbl_80389D5C;
                M2C_FIELD(var_r7, f32 *, 0x158) = (f32) lbl_80389D5C;
                M2C_FIELD(var_r7, f32 *, 0x15C) = (f32) lbl_80389D5C;
                M2C_FIELD(var_r7, s32 *, 0x160) = 0x01020014;
                M2C_FIELD(var_r7, s32 *, 0x164) = (s32) M2C_FIELD(&lbl_8025B960, s32 *, 0x1C);
                var_r7 += 0x180;
                var_ctr_2 -= 1;
            } while (var_ctr_2 != 0);
            lbl_80386338 = temp_r3_2;
        }
    }
    var_f1 = M2C_BITWISE(f32, fn_80101A0C(arg1, 1U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */)));
    var_r28 = &lbl_802D94D0;
    var_r29 = 0;
    do {
        M2C_FIELD(var_r28, s8 *, 0x28) = 1;
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) != 1) {
            var_f1 = M2C_BITWISE(f32, fn_800FE4A0(var_r29, 3U, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
        }
        var_r29 += 1;
        var_r28 += 0x38;
    } while ((s32) var_r29 < 4);
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
        var_f0 = lbl_80389D5C;
    } else {
        var_f0 = lbl_80389D78;
    }
    lbl_80386320 = var_f0;
    lbl_80386318 = 0;
    return (u32) &lbl_802A2B60;
}
