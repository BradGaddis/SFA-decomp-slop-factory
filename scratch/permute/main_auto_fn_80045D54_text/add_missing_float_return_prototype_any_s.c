#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8020A500;
extern M2C_UNK lbl_803851E8;
extern const f32 lbl_803876A8;
extern const f32 lbl_803876AC;
extern f32 lbl_803876D0;

u32 fn_80045D54(u32 arg0) {
    s32 sp7C;
    s32 sp78;
    s32 sp74;
    s32 sp70;
    s32 sp6C;
    s32 sp68;
    s32 sp64;
    s32 sp60;
    M2C_UNK sp58;
    u32 phi_r29;
    s32 sp50;
    s32 sp4C;
    s32 sp48;
    s32 sp44;
    s32 sp40;
    M2C_UNK sp38;
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    M2C_UNK sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    u8 temp_r30;
    u8 temp_r3;
    u8 temp_r5;
    u32 phi_r28;
    s32 sp54;
    u32 phi_r3;
    u32 b0;

    sp60 = 0;
    *((s32 *) &phi_r3) = arg0;
    sp64 = -1;
    sp68 = M2C_FIELD(&lbl_8020A500, s32 *, 0);
    sp6C = M2C_FIELD(&lbl_8020A500, s32 *, 4);
    sp70 = M2C_FIELD(&lbl_8020A500, s32 *, 8);
    sp74 = M2C_FIELD(&lbl_8020A500, s32 *, 0xC);
    sp78 = M2C_FIELD(&lbl_8020A500, s32 *, 0x10);
    sp7C = M2C_FIELD(&lbl_8020A500, s32 *, 0x14);
    temp_r5 = M2C_FIELD(arg0, u8 *, 0x10D);
    if (temp_r5 & 1) {
        M2C_FIELD(arg0, u8 *, 0x10D) = (u8) (temp_r5 | 8);
        temp_r30 = *((u8 *)&lbl_803851E8 + M2C_FIELD(arg0, u8 *, 0xAC));
        if ((u8) M2C_FIELD(arg0, u8 *, 0x155) == 0) {
            phi_r28 = 0x2EU;
            phi_r29 = 0x2FU;
        } else {
            phi_r28 = 0x5FU;
            phi_r29 = 0x60U;
        }
        fn_800D335C((u32) &sp58, (u32) &sp60, arg0, phi_r28, (u32) &sp68, 0U, (u32) temp_r30, 1U, lbl_803876AC);
        *((s32 *) &sp50) = sp60;
        *((s32 *) &sp54) = sp64;
        fn_800D2EF8(&sp50, arg0 + 0x40);
        *((s32 *) &sp48) = sp60;
        sp4C = sp64;
        fn_800D32DC(&sp48, 0, sp60, M2C_ERROR(/* Read from unset register $r6 */));
        sp40 = sp60;
        sp44 = sp64;
        fn_800D245C(&sp40);
        fn_800D335C((u32) &sp38, (u32) &sp60, arg0, phi_r28, (u32) &sp74, 0U, (u32) temp_r30, 1U, lbl_803876AC);
        sp30 = sp60;
        sp34 = sp64;
        fn_800D2EF8(&sp30, arg0 + 0x40);
        sp28 = sp60;
        sp2C = sp64;
        fn_800D32DC(&sp28, 0, sp60, M2C_ERROR(/* Read from unset register $r6 */));
        sp20 = sp60;
        sp24 = sp64;
        fn_800D245C(&sp20);
        fn_800D335C((u32) &sp18, (u32) &sp60, arg0, phi_r29, 0U, 0U, (u32) temp_r30, 1U, lbl_803876AC);
        sp10 = sp60;
        sp14 = sp64;
        fn_800D2EF8(&sp10, arg0 + 0x40);
        sp8 = sp60;
        spC = sp64;
        fn_800D32DC(&sp8, 0, sp60, M2C_ERROR(/* Read from unset register $r6 */));
        temp_r3 = M2C_FIELD(arg0, u8 *, 0xE6);
        if (temp_r3 < 4U) {
            fn_80091A44((u32) temp_r3, 0x10DU, 0U, 0U, 0U, lbl_803876AC, lbl_803876A8, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
        }
        /* add `extern f32 fn_80020DB4(s32);` at file scope if retail shows a bare `bl` with no conversion */
        phi_r3 = fn_80020DB4(arg0 + 0x104, arg0, lbl_803876D0);
    }
    return phi_r3;
}
