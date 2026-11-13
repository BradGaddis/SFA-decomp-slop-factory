#include "types.h"

/* auto externs */
extern void fn_8017C24C();

extern void fn_8017F030();
__declspec(section ".data") extern M2C_UNK lbl_80295AFC;
__declspec(section ".data") extern M2C_UNK lbl_80295B6C;
__declspec(section ".data") extern M2C_UNK lbl_80295B90;
__declspec(section ".data") extern M2C_UNK lbl_80295BA8;
__declspec(section ".data") extern M2C_UNK lbl_80295BC0;
__declspec(section ".data") extern M2C_UNK lbl_80295C34;
__declspec(section ".sdata") extern s32 lbl_80386AC8;

u32 fn_8017D290(u32 arg0) {
    u32 temp_r30;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 var_r3;
    u32 c0;
    u32 a6c;
    u32 a34;

    temp_r3 = fn_80177750(0x4CU);
    if (temp_r3 != 0) {
        c0 = (u32) &lbl_80295B90;
        M2C_FIELD(temp_r3, u32 *, 0x48) = c0;
    }
    M2C_FIELD(arg0, u32 *, 4) = temp_r3;
    temp_r3_2 = fn_80177750(0x244U);
    if (temp_r3_2 != 0) {
        a6c = (u32) &lbl_80295B6C;
        a34 = (u32) &lbl_80295C34;
        M2C_FIELD(temp_r3_2, s32 *, 0) = 0;
        M2C_FIELD(temp_r3_2, M2C_UNK **, 0xC) = (M2C_UNK *) &lbl_80295B6C;
        M2C_FIELD(temp_r3_2, s32 *, 0x10) = -1;
        M2C_FIELD(temp_r3_2, s16 *, 0x18) = 0;
        M2C_FIELD(temp_r3_2, s16 *, 0x1A) = 0;
        M2C_FIELD(temp_r3_2, s32 *, 0x24) = -1;
        M2C_FIELD(temp_r3_2, s32 *, 0x28) = 0;
        M2C_FIELD(temp_r3_2, s16 *, 0x2C) = 0;
        c0 = a34;
        M2C_FIELD(temp_r3_2, u32 *, 0xC) = c0;
        M2C_FIELD(temp_r3_2, s32 *, 0x30) = 0;
        M2C_FIELD(temp_r3_2, s32 *, 0x34) = 0;
        M2C_FIELD(temp_r3_2, s32 *, 0x38) = 0;
        M2C_FIELD(temp_r3_2, M2C_UNK **, 0x4C) = (M2C_UNK *) &lbl_80295B6C;
        M2C_FIELD(temp_r3_2, s32 *, 0x50) = -1;
        M2C_FIELD(temp_r3_2, s16 *, 0x58) = 0;
        M2C_FIELD(temp_r3_2, s16 *, 0x5A) = 0;
        M2C_FIELD(temp_r3_2, s32 *, 0x64) = -1;
        M2C_FIELD(temp_r3_2, s32 *, 0x68) = 0;
        M2C_FIELD(temp_r3_2, s16 *, 0x6C) = 0;
        M2C_FIELD(temp_r3_2, M2C_UNK **, 0x4C) = (M2C_UNK *) &lbl_80295C34;
        M2C_FIELD(temp_r3_2, s32 *, 0x70) = 0;
        M2C_FIELD(temp_r3_2, s32 *, 0x74) = 0;
        M2C_FIELD(temp_r3_2, s32 *, 0x78) = 0;
        M2C_FIELD(temp_r3_2, s32 *, 0x84) = 0;
        M2C_FIELD(temp_r3_2, s32 *, 0x88) = 0;
        M2C_FIELD(temp_r3_2, s32 *, 0x84) = 0;
        fn_8017F164(temp_r3_2);
        M2C_FIELD(temp_r3_2, M2C_UNK **, 0x8C) = (M2C_UNK *) &lbl_80295BA8;
        M2C_FIELD(temp_r3_2, s32 *, 0x90) = 0;
        M2C_FIELD(temp_r3_2, s32 *, 0x94) = 0;
        M2C_FIELD(temp_r3_2, s32 *, 0x98) = 0;
        M2C_FIELD(temp_r3_2, s32 *, 0x9C) = 0;
        fn_8017ED44(temp_r3_2 + 0x90, 0);
    }
    M2C_FIELD(arg0, u32 *, 8) = temp_r3_2;
    temp_r3_3 = fn_80177750(0x224U);
    if (temp_r3_3 != 0) {
        a6c = (u32) &lbl_80295B6C;
        a34 = (u32) &lbl_80295C34;
        M2C_FIELD(temp_r3_3, s32 *, 0) = 0;
        M2C_FIELD(temp_r3_3, M2C_UNK **, 0xC) = (M2C_UNK *) &lbl_80295B6C;
        M2C_FIELD(temp_r3_3, s32 *, 0x10) = -1;
        M2C_FIELD(temp_r3_3, s16 *, 0x18) = 0;
        M2C_FIELD(temp_r3_3, s16 *, 0x1A) = 0;
        M2C_FIELD(temp_r3_3, s32 *, 0x24) = -1;
        M2C_FIELD(temp_r3_3, s32 *, 0x28) = 0;
        M2C_FIELD(temp_r3_3, s16 *, 0x2C) = 0;
        M2C_FIELD(temp_r3_3, M2C_UNK **, 0xC) = (M2C_UNK *) &lbl_80295AFC;
        M2C_FIELD(temp_r3_3, s16 *, 0x30) = 0;
        M2C_FIELD(temp_r3_3, M2C_UNK **, 0x3C) = (M2C_UNK *) &lbl_80295B6C;
        M2C_FIELD(temp_r3_3, s32 *, 0x40) = -1;
        M2C_FIELD(temp_r3_3, s16 *, 0x48) = 0;
        M2C_FIELD(temp_r3_3, s16 *, 0x4A) = 0;
        M2C_FIELD(temp_r3_3, s32 *, 0x54) = -1;
        M2C_FIELD(temp_r3_3, s32 *, 0x58) = 0;
        M2C_FIELD(temp_r3_3, s16 *, 0x5C) = 0;
        M2C_FIELD(temp_r3_3, M2C_UNK **, 0x3C) = (M2C_UNK *) &lbl_80295AFC;
        M2C_FIELD(temp_r3_3, s16 *, 0x60) = 0;
        M2C_FIELD(temp_r3_3, s32 *, 0x64) = 0;
        M2C_FIELD(temp_r3_3, s32 *, 0x68) = 0;
        M2C_FIELD(temp_r3_3, s32 *, 0x64) = 0;
        fn_8017F078(temp_r3_3);
        M2C_FIELD(temp_r3_3, M2C_UNK **, 0x6C) = (M2C_UNK *) &lbl_80295BC0;
        M2C_FIELD(temp_r3_3, s32 *, 0x70) = 0;
        M2C_FIELD(temp_r3_3, s32 *, 0x74) = 0;
        M2C_FIELD(temp_r3_3, s32 *, 0x78) = 0;
        M2C_FIELD(temp_r3_3, s32 *, 0x7C) = 0;
        fn_8017EA98(temp_r3_3 + 0x70, 0);
    }
    M2C_FIELD(arg0, u32 *, 0xC) = temp_r3_3;
    temp_r3_4 = fn_80177750(0x244U);
    if (temp_r3_4 != 0) {
        a6c = (u32) &lbl_80295B6C;
        a34 = (u32) &lbl_80295C34;
        M2C_FIELD(temp_r3_4, s32 *, 0) = 0;
        M2C_FIELD(temp_r3_4, M2C_UNK **, 0xC) = (M2C_UNK *) &lbl_80295B6C;
        M2C_FIELD(temp_r3_4, s32 *, 0x10) = -1;
        M2C_FIELD(temp_r3_4, s16 *, 0x18) = 0;
        M2C_FIELD(temp_r3_4, s16 *, 0x1A) = 0;
        M2C_FIELD(temp_r3_4, s32 *, 0x24) = -1;
        M2C_FIELD(temp_r3_4, s32 *, 0x28) = 0;
        M2C_FIELD(temp_r3_4, s16 *, 0x2C) = 0;
        M2C_FIELD(temp_r3_4, M2C_UNK **, 0xC) = (M2C_UNK *) &lbl_80295C34;
        M2C_FIELD(temp_r3_4, s32 *, 0x30) = 0;
        M2C_FIELD(temp_r3_4, s32 *, 0x34) = 0;
        M2C_FIELD(temp_r3_4, s32 *, 0x38) = 0;
        M2C_FIELD(temp_r3_4, M2C_UNK **, 0x4C) = (M2C_UNK *) &lbl_80295B6C;
        M2C_FIELD(temp_r3_4, s32 *, 0x50) = -1;
        M2C_FIELD(temp_r3_4, s16 *, 0x58) = 0;
        M2C_FIELD(temp_r3_4, s16 *, 0x5A) = 0;
        M2C_FIELD(temp_r3_4, s32 *, 0x64) = -1;
        M2C_FIELD(temp_r3_4, s32 *, 0x68) = 0;
        M2C_FIELD(temp_r3_4, s16 *, 0x6C) = 0;
        M2C_FIELD(temp_r3_4, M2C_UNK **, 0x4C) = (M2C_UNK *) &lbl_80295C34;
        M2C_FIELD(temp_r3_4, s32 *, 0x70) = 0;
        M2C_FIELD(temp_r3_4, s32 *, 0x74) = 0;
        M2C_FIELD(temp_r3_4, s32 *, 0x78) = 0;
        M2C_FIELD(temp_r3_4, s32 *, 0x84) = 0;
        M2C_FIELD(temp_r3_4, s32 *, 0x88) = 0;
        M2C_FIELD(temp_r3_4, s32 *, 0x84) = 0;
        fn_8017F164(temp_r3_4);
        M2C_FIELD(temp_r3_4, M2C_UNK **, 0x8C) = (M2C_UNK *) &lbl_80295BA8;
        M2C_FIELD(temp_r3_4, s32 *, 0x90) = 0;
        M2C_FIELD(temp_r3_4, s32 *, 0x94) = 0;
        M2C_FIELD(temp_r3_4, s32 *, 0x98) = 0;
        M2C_FIELD(temp_r3_4, s32 *, 0x9C) = 0;
        fn_8017ED44(temp_r3_4 + 0x90, 0);
    }
    M2C_FIELD(arg0, u32 *, 0x10) = temp_r3_4;
    temp_r30 = M2C_FIELD(arg0, u32 *, 0x10);
    var_r3 = fn_8017ED44(temp_r30 + 0x90, 0x10);
    if (var_r3 != 0) {
        M2C_FIELD(temp_r30, u32 *, 0) = fn_801EF408(fn_801777F8(0x410U), (u32) &fn_8017F030, (u32) fn_8017C24C, 0x40U, 0x10U);
        M2C_FIELD(temp_r30, s32 *, 0x84) = 0x10;
        var_r3 = fn_8017F164(temp_r30);
    }
    lbl_80386AC8 = arg0 + 0x4C;
    return var_r3;
}
