#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8020A500;
extern M2C_UNK lbl_803851E8;
extern const f32 lbl_803876A8;
extern const f32 lbl_803876AC;
extern f32 lbl_803876D0;

u32 fn_80045AA8(u32 arg0, u32 arg1) {
    s32 sp7C;
    s32 sp78;
    s32 sp74;
    s32 sp70;
    s32 sp6C;
    s32 sp68;
    s32 sp64;
    s32 sp60;
    s32 sp5C;
    s32 sp58;
    M2C_UNK sp50;
    s32 sp4C;
    s32 sp48;
    s32 sp44;
    s32 sp40;
    s32 sp3C;
    s32 sp38;
    M2C_UNK sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    M2C_UNK sp10;
    s32 spC;
    s32 sp8;
    u8 temp_r29;
    u8 temp_r3;
    u8 temp_r5;
    u32 phi_r26;
    u32 phi_r30;
    u32 phi_r3;

    phi_r3 = arg0;
    if ((u8) M2C_FIELD(arg0, u8 *, 0x1F7) == 0) {
        sp8 = 0;
        spC = -1;
        sp68 = M2C_FIELD(&lbl_8020A500, s32 *, 0);
        sp6C = M2C_FIELD(&lbl_8020A500, s32 *, 4);
        sp70 = M2C_FIELD(&lbl_8020A500, s32 *, 8);
        sp74 = M2C_FIELD(&lbl_8020A500, s32 *, 0xC);
        sp78 = M2C_FIELD(&lbl_8020A500, s32 *, 0x10);
        sp7C = M2C_FIELD(&lbl_8020A500, s32 *, 0x14);
        temp_r5 = M2C_FIELD(arg0, u8 *, 0x10D);
        if (temp_r5 & 1) {
            M2C_FIELD(arg0, u8 *, 0x10D) = (u8) (temp_r5 | 8);
            temp_r29 = *((u8 *)&lbl_803851E8 + M2C_FIELD(arg0, u8 *, 0xAC));
            if ((u8) M2C_FIELD(arg0, u8 *, 0x155) == 0) {
                phi_r26 = 0x2EU;
                phi_r30 = 0x2FU;
            } else {
                phi_r26 = 0x5FU;
                phi_r30 = 0x60U;
            }
            fn_800D335C((u32) &sp10, (u32) &sp8, arg0, phi_r26, (u32) &sp68, 0U, (u32) temp_r29, 1U, lbl_803876AC);
            sp18 = sp8;
            sp1C = spC;
            fn_800D2EF8(&sp18, arg0 + 0x40);
            sp20 = sp8;
            sp24 = spC;
            fn_800D32DC(&sp20, 0, sp8, M2C_ERROR(/* Read from unset register $r6 */));
            sp28 = sp8;
            sp2C = spC;
            fn_800D245C(&sp28);
            fn_800D335C((u32) &sp30, (u32) &sp8, arg0, phi_r26, (u32) &sp74, 0U, (u32) temp_r29, 1U, lbl_803876AC);
            sp38 = sp8;
            sp3C = spC;
            fn_800D2EF8(&sp38, arg0 + 0x40);
            sp40 = sp8;
            sp44 = spC;
            fn_800D32DC(&sp40, 0, sp8, M2C_ERROR(/* Read from unset register $r6 */));
            sp48 = sp8;
            sp4C = spC;
            fn_800D245C(&sp48);
            fn_800D335C((u32) &sp50, (u32) &sp8, arg0, phi_r30, 0U, 0U, (u32) temp_r29, 1U, lbl_803876AC);
            sp58 = sp8;
            sp5C = spC;
            fn_800D2EF8(&sp58, arg0 + 0x40);
            sp60 = sp8;
            sp64 = spC;
            fn_800D32DC(&sp60, 0, sp8, M2C_ERROR(/* Read from unset register $r6 */));
            temp_r3 = M2C_FIELD(arg0, u8 *, 0xE6);
            if (temp_r3 < 4U) {
                fn_80091A44((u32) temp_r3, 0x10DU, 0U, 0U, 0U, lbl_803876AC, lbl_803876A8, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
            }
            fn_80020DB4(arg0 + 0x104, arg0, lbl_803876D0);
        }
        if ((s32) arg1 > 0) {
            M2C_FIELD(arg0, s16 *, 0x1F8) = 0x7AE;
        } else {
            M2C_FIELD(arg0, s16 *, 0x1F8) = -0x7AE;
        }
        M2C_FIELD(arg0, u8 *, 0x1F7) = 1U;
        phi_r3 = fn_80020DB4(arg0 + 0x104, arg0, lbl_803876D0);
    }
    return phi_r3;
}