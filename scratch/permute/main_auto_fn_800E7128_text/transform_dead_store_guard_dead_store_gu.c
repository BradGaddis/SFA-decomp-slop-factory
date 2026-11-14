#include "types.h"

M2C_UNK fn_800D1834(s32 *, s32 *, M2C_UNK, s32);    /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80213D60;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern s32 lbl_80385588;
extern s32 lbl_8038558C;
extern const s32 lbl_80389570;
extern f32 lbl_803895A8;
extern const f32 lbl_80389610;
extern const f32 lbl_80389650;
extern f32 lbl_803896E4;
extern f32 lbl_803896E8;
extern const f32 lbl_803896EC;

u32 fn_800E7128(u32 arg0) {
extern void fn_800E7490(void);
    f32 sp9C;
    f32 sp98;
    f32 sp94;
    s32 sp90;
    s32 sp8C;
    M2C_UNK sp84;
    M2C_UNK sp7C;
    s32 sp78;
    s32 sp44;
    s32 sp70;
    s32 sp6C;
    s32 sp68;
    s32 sp64;
    M2C_UNK sp5C;
    s32 sp58;
    s32 sp54;
    s32 sp50;
    s32 sp4C;
    s32 sp48;
    s32 sp74;
    M2C_UNK sp3C;
    s32 sp38;
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    M2C_UNK sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 var_r26;
    s32 var_r26_2;
    u32 var_r27_2;
    u32 var_r29;
    u8 *var_r27;
    u8 *var_r28;
    u8 *var_r28_2;
    u8 *var_r29_2;

    sp8C = 0;
    sp90 = -1;
    M2C_FIELD(arg0, void (**)(), 0x20) = fn_800E7490;
    M2C_FIELD(arg0, f32 *, 0x3C) = (f32) lbl_803895A8;
    M2C_FIELD(arg0, f32 *, 0x40) = (f32) lbl_803895A8;
    M2C_FIELD(arg0, f32 *, 0x44) = (f32) lbl_803895A8;
    if (M2C_FIELD(arg0, f32 *, 0x44)) M2C_FIELD(arg0, s32 *, 0x48) = 0;
    M2C_FIELD(arg0, s32 *, 0x4C) = 0;
    M2C_FIELD(arg0, f32 *, 0x50) = (f32) lbl_803895A8;
    M2C_FIELD(arg0, f32 *, 0x54) = (f32) lbl_803895A8;
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) != 0x2D) {
        sp94 = lbl_803895A8;
        sp98 = lbl_803896E8;
        sp9C = lbl_803895A8;
        fn_800D335C((u32) &sp84, (u32) &sp8C, 0U, 0x153U, (u32) &sp94, 0U, 0U, 1U, lbl_80389650);
    }
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) != 0x2D) {
        fn_800D335C((u32) &sp7C, (u32) &sp8C, 0U, 0x178U, 0U, 0U, 0U, 1U, lbl_803896EC);
        sp74 = sp8C;
        sp78 = sp90;
        fn_800D1780((u32) &sp74, 0xDCU, 0xEFU, 0xD4U, 0x55U, -1U);
        sp6C = sp8C;
        sp70 = sp90;
        fn_800D1B50(&sp6C, 0x13, (s32) ((u8 *)&lbl_80213D60 + 0xA8), 0, 0);
        sp64 = sp8C;
        sp68 = sp90;
        fn_800D1680(&sp64, -1, sp8C);
    }
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) != 0x2D) {
        fn_800D335C((u32) &sp5C, (u32) &sp8C, 0U, 0x178U, 0U, 0U, 0U, 1U, lbl_803896EC);
        sp54 = sp8C;
        sp58 = sp90;
        fn_800D1780((u32) &sp54, 0xDCU, 0xEFU, 0xD4U, 0x55U, -1U);
        sp4C = sp8C;
        sp50 = sp90;
        fn_800D1B50(&sp4C, 3, (s32) ((u8 *)&lbl_80213D60 + 0x18C), (s32) ((u8 *)&lbl_80213D60 + 0x1B0), 0);
        sp44 = sp8C;
        sp48 = sp90;
        fn_800D1680(&sp44, -1, sp8C);
    }
    var_r29 = arg0;
    var_r28 = (u8 *)&lbl_80213D60 + 0x48;
    var_r27 = (u8 *)&lbl_80213D60 + 0x18;
    var_r26 = 0;
    do {
        fn_800D335C((u32) &sp3C, var_r29 + 0x58, 0U, 0x15EU, 0U, 0U, 0U, 1U, lbl_803896E4);
        sp10 = lbl_80385588;
        temp_r6 = M2C_FIELD(var_r29, s32 *, 0x58);
        sp34 = temp_r6;
        sp38 = M2C_FIELD(var_r29, s32 *, 0x5C);
        fn_800D1834(&sp34, &sp10, -1, temp_r6);
        sp2C = M2C_FIELD(var_r29, s32 *, 0x58);
        sp30 = M2C_FIELD(var_r29, s32 *, 0x5C);
        fn_800D1B50(&sp2C, 2, (s32) var_r27, (s32) var_r28, 0);
        var_r26 += 1;
        var_r28 += 0xC;
        var_r27 += 0x18;
        var_r29 += 8;
    } while (var_r26 < 2);
    var_r27_2 = arg0;
    var_r28_2 = (u8 *)&lbl_80213D60 + 0x90;
    var_r29_2 = (u8 *)&lbl_80213D60 + 0x60;
    var_r26_2 = 0;
    do {
        fn_800D335C((u32) &sp24, var_r27_2 + 0x68, 0U, 0x15EU, 0U, 0U, 0U, 1U, lbl_80389610);
        spC = lbl_8038558C;
        temp_r6_2 = M2C_FIELD(var_r27_2, s32 *, 0x68);
        sp1C = temp_r6_2;
        sp20 = M2C_FIELD(var_r27_2, s32 *, 0x6C);
        fn_800D1834(&sp1C, &spC, -1, temp_r6_2);
        sp14 = M2C_FIELD(var_r27_2, s32 *, 0x68);
        sp18 = M2C_FIELD(var_r27_2, s32 *, 0x6C);
        fn_800D1B50(&sp14, 2, (s32) var_r29_2, (s32) var_r28_2, 0);
        var_r26_2 += 1;
        var_r28_2 += 0xC;
        var_r29_2 += 0x18;
        var_r27_2 += 8;
    } while (var_r26_2 < 2);
    sp8 = lbl_80389570;
    return fn_800F287C((u32) &sp8);
}
