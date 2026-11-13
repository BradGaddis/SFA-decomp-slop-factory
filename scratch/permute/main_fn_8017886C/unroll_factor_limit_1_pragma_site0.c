#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern const f32 lbl_8038AE28;
extern const f32 lbl_8038AE2C;

u32 fn_8017886C(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    u8 sp67;
    u8 sp66;
    u8 sp65;
    u8 sp64;
    u8 sp63;
    u8 sp62;
    u8 sp61;
    u8 sp60;
    u8 sp5F;
    u8 sp5E;
    u8 sp5D;
    u8 sp5C;
    u8 sp5B;
    u8 sp5A;
    u8 sp59;
    u8 sp58;
    u8 sp57;
    u8 sp56;
    u8 sp55;
    u8 sp54;
    u8 sp53;
    u8 sp52;
    u8 sp51;
    u8 sp50;
    u8 sp4F;
    u8 sp4E;
    u8 sp4D;
    u8 sp4C;
    u8 sp4B;
    u8 sp4A;
    u8 sp49;
    u8 sp48;
    u8 sp47;
    u8 sp46;
    u8 sp45;
    u8 sp44;
    u8 sp43;
    u8 sp42;
    u8 sp41;
    u8 sp40;
    u8 sp3F;
    u8 sp3E;
    u8 sp3D;
    u8 sp3C;
    u8 sp3B;
    u8 sp3A;
    u8 sp39;
    u8 sp38;
    u8 sp37;
    u8 sp36;
    u8 sp35;
    u8 sp34;
    u8 sp33;
    u8 sp32;
    u8 sp31;
    u8 sp30;
    u8 sp2F;
    u8 sp2E;
    u8 sp2D;
    u8 sp2C;
    u8 sp2B;
    u8 sp2A;
    u8 sp29;
    u8 sp28;
    u8 sp27;
    u8 sp26;
    u8 sp25;
    u8 sp24;
    u8 sp23;
    u8 sp22;
    u8 sp21;
    u8 sp20;
    u8 sp1D;
    u8 sp1C;
    u8 sp19;
    u8 sp18;
    u8 sp15;
    u8 sp14;
    u8 sp11;
    u8 sp10;
    u8 spD;
    u8 spC;
    u8 sp9;
    u8 sp8;
    s32 temp_r0_2;
    s32 var_r10;
    s32 var_r11;
    u16 temp_r8;
    u16 temp_r9_2;
    u8 temp_r0;
    u8 temp_r5;
    u8 temp_r8_2;
    void *temp_r10;
    void *temp_r11;
    void *temp_r12;
    void *temp_r6;
    void *temp_r9;
    void *var_r10_2;
    void *var_r5;
    void *var_r7;

    temp_r11 = M2C_FIELD(arg1, void **, 0);
    var_r10 = M2C_FIELD(arg1, s32 *, 0x18);
    temp_r8 = M2C_FIELD(temp_r11, u16 *, 0);
    if ((temp_r8 & 2) && (M2C_FIELD((M2C_FIELD(arg1, s32 *, 8) + (arg3 * 0x10)), u8 *, 7) & 2)) {
        var_r7 = NULL;
    } else if ((temp_r8 & 4) && (var_r10 != 0)) {
        temp_r9 = (void *) (M2C_FIELD(arg1, s32 *, 8) + (arg3 * 0x10));
        if (M2C_FIELD(temp_r9, u8 *, 7) & 4) {
            var_r10 = 0;
            goto block_8;
        }
        var_r7 = (void *) (M2C_FIELD(M2C_FIELD(arg1, void **, 4), s32 *, 0xC) + (((var_r10 - 1) * M2C_FIELD(temp_r11, u16 *, 6)) + M2C_FIELD(temp_r9, s32 *, 8) + M2C_FIELD(arg1, s32 *, 0x10)));
    } else {
block_8:
        var_r7 = (void *) (M2C_FIELD((M2C_FIELD(arg1, s32 *, 8) + (arg3 * 0x10)), s32 *, 0xC) + ((var_r10 * M2C_FIELD(M2C_FIELD(arg1, void **, 4), s32 *, 0xC)) + M2C_FIELD(arg1, s32 *, 0x10)));
    }
    if (!arg2) {
        var_r5 = NULL;
    } else {
        temp_r12 = M2C_FIELD(arg2, void **, 0);
        var_r11 = M2C_FIELD(arg2, s32 *, 0x18);
        temp_r9_2 = M2C_FIELD(temp_r12, u16 *, 0);
        if ((temp_r9_2 & 2) && (M2C_FIELD((M2C_FIELD(arg2, s32 *, 8) + (arg3 * 0x10)), u8 *, 7) & 2)) {
            var_r10_2 = NULL;
        } else if ((temp_r9_2 & 4) && (var_r11 != 0)) {
            temp_r10 = (void *) (M2C_FIELD(arg2, s32 *, 8) + (arg3 * 0x10));
            if (M2C_FIELD(temp_r10, u8 *, 7) & 4) {
                var_r11 = 0;
                goto block_19;
            }
            var_r10_2 = (void *) (M2C_FIELD(M2C_FIELD(arg2, void **, 4), s32 *, 0xC) + (((var_r11 - 1) * M2C_FIELD(temp_r12, u16 *, 6)) + M2C_FIELD(temp_r10, s32 *, 8) + M2C_FIELD(arg2, s32 *, 0x10)));
        } else {
block_19:
            var_r10_2 = (void *) (M2C_FIELD((M2C_FIELD(arg2, s32 *, 8) + (arg3 * 0x10)), s32 *, 0xC) + ((var_r11 * M2C_FIELD(M2C_FIELD(arg2, void **, 4), s32 *, 0xC)) + M2C_FIELD(arg2, s32 *, 0x10)));
        }
        var_r5 = var_r10_2;
    }
    temp_r6 = (void *) (M2C_FIELD(arg1, s32 *, 8) + (arg3 * 0x10));
    if (var_r7 == NULL) {
        M2C_FIELD(arg0, f32 *, 8) = (f32) lbl_8038AE2C;
        M2C_FIELD(arg0, f32 *, 4) = (f32) lbl_8038AE2C;
        M2C_FIELD(arg0, f32 *, 0) = (f32) lbl_8038AE2C;
        M2C_FIELD(arg0, f32 *, 0x14) = (f32) lbl_8038AE28;
        M2C_FIELD(arg0, f32 *, 0x10) = (f32) lbl_8038AE28;
        M2C_FIELD(arg0, f32 *, 0xC) = (f32) lbl_8038AE28;
        M2C_FIELD(arg0, u16 *, 0x1C) = 0U;
        M2C_FIELD(arg0, u16 *, 0x1A) = 0U;
        M2C_FIELD(arg0, u16 *, 0x18) = 0U;
        if ((var_r5 != NULL) && ((u8) M2C_FIELD(temp_r6, u8 *, 4) == 7)) {
            sp67 = M2C_FIELD(var_r5, u8 *, 0);
            sp66 = M2C_FIELD(var_r5, u8 *, 1);
            sp65 = M2C_FIELD(var_r5, u8 *, 2);
            sp64 = M2C_FIELD(var_r5, u8 *, 3);
            M2C_FIELD(arg0, f32 *, 0) = M2C_BITWISE(f32, sp64);
            sp63 = M2C_FIELD(var_r5, u8 *, 4);
            sp62 = M2C_FIELD(var_r5, u8 *, 5);
            sp61 = M2C_FIELD(var_r5, u8 *, 6);
            sp60 = M2C_FIELD(var_r5, u8 *, 7);
            M2C_FIELD(arg0, f32 *, 4) = M2C_BITWISE(f32, sp60);
            sp5F = M2C_FIELD(var_r5, u8 *, 8);
            sp5E = M2C_FIELD(var_r5, u8 *, 9);
            sp5D = M2C_FIELD(var_r5, u8 *, 0xA);
            sp5C = M2C_FIELD(var_r5, u8 *, 0xB);
            M2C_FIELD(arg0, f32 *, 8) = M2C_BITWISE(f32, sp5C);
            return arg0;
        }
        /* Duplicate return node #45. Try simplifying control flow for better match */
        return arg0;
    }
    M2C_FIELD(arg0, f32 *, 8) = (f32) lbl_8038AE2C;
    M2C_FIELD(arg0, f32 *, 4) = (f32) lbl_8038AE2C;
    M2C_FIELD(arg0, f32 *, 0) = (f32) lbl_8038AE2C;
    M2C_FIELD(arg0, u16 *, 0x1C) = 0U;
    M2C_FIELD(arg0, u16 *, 0x1A) = 0U;
    M2C_FIELD(arg0, u16 *, 0x18) = 0U;
    M2C_FIELD(arg0, f32 *, 0x14) = (f32) lbl_8038AE28;
    M2C_FIELD(arg0, f32 *, 0x10) = (f32) lbl_8038AE28;
    M2C_FIELD(arg0, f32 *, 0xC) = (f32) lbl_8038AE28;
    temp_r0 = M2C_FIELD(temp_r6, u8 *, 4);
    switch (temp_r0) {
    case 0:
        sp5B = M2C_FIELD(var_r7, u8 *, 0);
        sp5A = M2C_FIELD(var_r7, u8 *, 1);
        sp59 = M2C_FIELD(var_r7, u8 *, 2);
        sp58 = M2C_FIELD(var_r7, u8 *, 3);
        M2C_FIELD(arg0, f32 *, 0xC) = M2C_BITWISE(f32, sp58);
        return arg0;
    case 1:
        sp57 = M2C_FIELD(var_r7, u8 *, 0);
        sp56 = M2C_FIELD(var_r7, u8 *, 1);
        sp55 = M2C_FIELD(var_r7, u8 *, 2);
        sp54 = M2C_FIELD(var_r7, u8 *, 3);
        M2C_FIELD(arg0, f32 *, 0x10) = M2C_BITWISE(f32, sp54);
        return arg0;
    case 2:
        sp53 = M2C_FIELD(var_r7, u8 *, 0);
        sp52 = M2C_FIELD(var_r7, u8 *, 1);
        sp51 = M2C_FIELD(var_r7, u8 *, 2);
        sp50 = M2C_FIELD(var_r7, u8 *, 3);
        M2C_FIELD(arg0, f32 *, 0x14) = M2C_BITWISE(f32, sp50);
        return arg0;
    case 3:
        sp4F = M2C_FIELD(var_r7, u8 *, 0);
        sp4E = M2C_FIELD(var_r7, u8 *, 1);
        sp4D = M2C_FIELD(var_r7, u8 *, 2);
        sp4C = M2C_FIELD(var_r7, u8 *, 3);
        M2C_FIELD(arg0, f32 *, 0xC) = M2C_BITWISE(f32, sp4C);
        sp4B = M2C_FIELD(var_r7, u8 *, 4);
        sp4A = M2C_FIELD(var_r7, u8 *, 5);
        sp49 = M2C_FIELD(var_r7, u8 *, 6);
        sp48 = M2C_FIELD(var_r7, u8 *, 7);
        M2C_FIELD(arg0, f32 *, 0x10) = M2C_BITWISE(f32, sp48);
        sp47 = M2C_FIELD(var_r7, u8 *, 8);
        sp46 = M2C_FIELD(var_r7, u8 *, 9);
        sp45 = M2C_FIELD(var_r7, u8 *, 0xA);
        sp44 = M2C_FIELD(var_r7, u8 *, 0xB);
        M2C_FIELD(arg0, f32 *, 0x14) = M2C_BITWISE(f32, sp44);
        return arg0;
    case 4:
        sp1C = M2C_FIELD(var_r7, u8 *, 1);
        sp1D = M2C_FIELD(var_r7, u8 *, 0);
        M2C_FIELD(arg0, u16 *, 0x18) = (u16) sp1C;
        return arg0;
    case 5:
        sp18 = M2C_FIELD(var_r7, u8 *, 1);
        sp19 = M2C_FIELD(var_r7, u8 *, 0);
        M2C_FIELD(arg0, u16 *, 0x1A) = (u16) sp18;
        return arg0;
    case 6:
        sp14 = M2C_FIELD(var_r7, u8 *, 1);
        sp15 = M2C_FIELD(var_r7, u8 *, 0);
        M2C_FIELD(arg0, u16 *, 0x1C) = (u16) sp14;
        return arg0;
    case 7:
        if (var_r5 != NULL) {
            sp43 = M2C_FIELD(var_r5, u8 *, 0);
            sp42 = M2C_FIELD(var_r5, u8 *, 1);
            sp41 = M2C_FIELD(var_r5, u8 *, 2);
            sp40 = M2C_FIELD(var_r5, u8 *, 3);
            M2C_FIELD(arg0, f32 *, 0) = M2C_BITWISE(f32, sp40);
            sp3F = M2C_FIELD(var_r5, u8 *, 4);
            sp3E = M2C_FIELD(var_r5, u8 *, 5);
            sp3D = M2C_FIELD(var_r5, u8 *, 6);
            sp3C = M2C_FIELD(var_r5, u8 *, 7);
            M2C_FIELD(arg0, f32 *, 4) = M2C_BITWISE(f32, sp3C);
            sp3B = M2C_FIELD(var_r5, u8 *, 8);
            sp3A = M2C_FIELD(var_r5, u8 *, 9);
            sp39 = M2C_FIELD(var_r5, u8 *, 0xA);
            sp38 = M2C_FIELD(var_r5, u8 *, 0xB);
            M2C_FIELD(arg0, f32 *, 8) = M2C_BITWISE(f32, sp38);
        }
        temp_r0_2 = M2C_FIELD(M2C_FIELD(arg1, void **, 0), u8 *, 0xF) & 0xF;
        if (temp_r0_2 < 6) {
            if (temp_r0_2 < 0) {
                goto block_40;
            }
            sp10 = M2C_FIELD(var_r7, u8 *, 1);
            sp11 = M2C_FIELD(var_r7, u8 *, 0);
            M2C_FIELD(arg0, u16 *, 0x18) = (u16) sp10;
            spC = M2C_FIELD(var_r7, u8 *, 3);
            spD = M2C_FIELD(var_r7, u8 *, 2);
            M2C_FIELD(arg0, u16 *, 0x1A) = (u16) spC;
            sp8 = M2C_FIELD(var_r7, u8 *, 5);
            sp9 = M2C_FIELD(var_r7, u8 *, 4);
            M2C_FIELD(arg0, u16 *, 0x1C) = (u16) sp8;
            return arg0;
        }
block_40:
        temp_r5 = M2C_FIELD(var_r7, u8 *, 2);
        temp_r8_2 = M2C_FIELD(var_r7, u8 *, 1);
        M2C_FIELD(arg0, u16 *, 0x18) = (u16) ((temp_r5 & 0xFFE0 & ~0xFF00) | ((M2C_FIELD(var_r7, u8 *, 3) << 8) & 0xFF00));
        M2C_FIELD(arg0, u16 *, 0x1A) = (u16) (((temp_r8_2 * 8) & 0x7FFE0 & ~0xF800) | ((temp_r5 << 0xB) & 0xF800));
        M2C_FIELD(arg0, u16 *, 0x1C) = (u16) (((M2C_FIELD(var_r7, u8 *, 0) << 6) & 0x3FFFC0 & ~0xC000) | ((temp_r8_2 << 0xE) & 0xC000));
        return arg0;
    case 8:
        sp37 = M2C_FIELD(var_r7, u8 *, 0);
        sp36 = M2C_FIELD(var_r7, u8 *, 1);
        sp35 = M2C_FIELD(var_r7, u8 *, 2);
        sp34 = M2C_FIELD(var_r7, u8 *, 3);
        M2C_FIELD(arg0, f32 *, 0) = M2C_BITWISE(f32, sp34);
        return arg0;
    case 9:
        sp33 = M2C_FIELD(var_r7, u8 *, 0);
        sp32 = M2C_FIELD(var_r7, u8 *, 1);
        sp31 = M2C_FIELD(var_r7, u8 *, 2);
        sp30 = M2C_FIELD(var_r7, u8 *, 3);
        M2C_FIELD(arg0, f32 *, 4) = M2C_BITWISE(f32, sp30);
        return arg0;
    case 10:
        sp2F = M2C_FIELD(var_r7, u8 *, 0);
        sp2E = M2C_FIELD(var_r7, u8 *, 1);
        sp2D = M2C_FIELD(var_r7, u8 *, 2);
        sp2C = M2C_FIELD(var_r7, u8 *, 3);
        M2C_FIELD(arg0, f32 *, 8) = M2C_BITWISE(f32, sp2C);
        return arg0;
    case 11:
        sp2B = M2C_FIELD(var_r7, u8 *, 0);
        sp2A = M2C_FIELD(var_r7, u8 *, 1);
        sp29 = M2C_FIELD(var_r7, u8 *, 2);
        sp28 = M2C_FIELD(var_r7, u8 *, 3);
        M2C_FIELD(arg0, f32 *, 0) = M2C_BITWISE(f32, sp28);
        sp27 = M2C_FIELD(var_r7, u8 *, 4);
        sp26 = M2C_FIELD(var_r7, u8 *, 5);
        sp25 = M2C_FIELD(var_r7, u8 *, 6);
        sp24 = M2C_FIELD(var_r7, u8 *, 7);
        M2C_FIELD(arg0, f32 *, 4) = M2C_BITWISE(f32, sp24);
        sp23 = M2C_FIELD(var_r7, u8 *, 8);
        sp22 = M2C_FIELD(var_r7, u8 *, 9);
        sp21 = M2C_FIELD(var_r7, u8 *, 0xA);
        sp20 = M2C_FIELD(var_r7, u8 *, 0xB);
        M2C_FIELD(arg0, f32 *, 8) = M2C_BITWISE(f32, sp20);
        /* fallthrough */
    default:
        return arg0;
    }
}
