#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern const f32 lbl_8038AE28;
extern const f32 lbl_8038AE2C;

u32 fn_801781FC(u32 arg0, u32 arg1, u32 arg2) {
    u16 s0;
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
    s32 temp_r0;
    s32 temp_r0_3;
    s32 temp_r10_2;
    s32 temp_r8;
    s32 var_r12;
    s32 var_r6;
    s32 var_r7;
    s32 var_r9;
    u16 temp_r10;
    u16 temp_r10_3;
    u32 var_r3;
    u8 temp_r0_2;
    u8 temp_r10_5;
    u8 temp_r11_3;
    void *temp_r10_4;
    void *temp_r11;
    void *temp_r11_2;
    void *temp_r12;
    void *temp_r31;
    void *var_r31;
    void *var_r6_2;
    void *var_r8;
    u32 b0;

    *((s32 *) &var_r3) = arg0;
  var_r7 = 0;
   var_r9 = 0;
loop_52:
    temp_r11 = M2C_FIELD(arg1, void **, 0);
    if (var_r9 < (s32) M2C_FIELD(temp_r11, u16 *, 2)) {
        temp_r10 = M2C_FIELD(temp_r11, u16 *, 0);
        var_r6 = M2C_FIELD(arg1, s32 *, 0x18);
        if (temp_r10 & 2) {
            if (*((u8 *) M2C_FIELD(arg1, u8 ***, 8) + (var_r7 + 7)) & 2) {
                var_r8 = NULL;
            } else {
                goto block_4;
            }
        } else {
block_4:
            if (temp_r10 & 4) {
                if (var_r6 != 0) {
                    temp_r12 = (void *) (M2C_FIELD(arg1, s32 *, 8) + var_r7);
                    if (M2C_FIELD(temp_r12, u8 *, 7) & 4) {
                        var_r6 = 0;
                        goto block_11;
                    }
                    temp_r10_2 = M2C_FIELD(temp_r11, u8 *, 0xF) & 0xF;
                    if (((u32) ((1 | ~temp_r10_2) - ((u32) (1 - temp_r10_2) >> 1U)) >> 0x1FU) == 0) {
                        var_r6 = var_r6 / temp_r10_2;
                    }
                    var_r8 = (void *) (M2C_FIELD(M2C_FIELD(arg1, void **, 4), s32 *, 0xC) + (((var_r6 - 1) * M2C_FIELD(temp_r11, u16 *, 6)) + M2C_FIELD(temp_r12, s32 *, 8) + M2C_FIELD(arg1, s32 *, 0x10)));
                } else {
                    goto block_11;
                }
            } else {
block_11:
                temp_r8 = M2C_FIELD(arg1, s32 *, 0x10);
                temp_r0 = M2C_FIELD(temp_r11, u8 *, 0xF) & 0xF;
                if (temp_r0 != 0) {
                    if (temp_r0 == 1) {
                        goto block_13;
                    }
                    var_r8 = *(M2C_FIELD(arg1, u8 ***, 8) + (var_r7 + 0xC)) + ((M2C_FIELD(M2C_FIELD(arg1, void **, 4), s32 *, 0xC) * (var_r6 / temp_r0)) + temp_r8);
                } else {
block_13:
                    var_r8 = *(M2C_FIELD(arg1, u8 ***, 8) + (var_r7 + 0xC)) + ((var_r6 * M2C_FIELD(M2C_FIELD(arg1, void **, 4), s32 *, 0xC)) + temp_r8);
                }
            }
        }
        if (!arg2) {
            var_r6_2 = NULL;
        } else {
            temp_r11_2 = M2C_FIELD(arg2, void **, 0);
            var_r12 = M2C_FIELD(arg2, s32 *, 0x18);
            temp_r10_3 = M2C_FIELD(temp_r11_2, u16 *, 0);
            if (temp_r10_3 & 2) {
                if (*((u8 *) M2C_FIELD(arg2, u8 ***, 8) + (var_r7 + 7)) & 2) {
                    var_r31 = NULL;
                } else {
                    goto block_20;
                }
            } else {
block_20:
                if (temp_r10_3 & 4) {
                    if (var_r12) {
                        temp_r31 = (void *) (M2C_FIELD(arg2, s32 *, 8) + var_r7);
                        if (M2C_FIELD(temp_r31, u8 *, 7) & 4) {
                            var_r12 = 0;
                            goto block_25;
                        }
                        var_r31 = (void *) (M2C_FIELD(M2C_FIELD(arg2, void **, 4), s32 *, 0xC) + (((var_r12 - 1) * M2C_FIELD(temp_r11_2, u16 *, 6)) + M2C_FIELD(temp_r31, s32 *, 8) + M2C_FIELD(arg2, s32 *, 0x10)));
                    } else {
                        goto block_25;
                    }
                } else {
block_25:
                    var_r31 = *(M2C_FIELD(arg2, u8 ***, 8) + (var_r7 + 0xC)) + ((var_r12 * M2C_FIELD(M2C_FIELD(arg2, void **, 4), s32 *, 0xC)) + M2C_FIELD(arg2, s32 *, 0x10));
                }
            }
            var_r6_2 = var_r31;
        }
        M2C_FIELD(var_r3, f32 *, 8) = (f32) lbl_8038AE2C;
        temp_r10_4 = (void *) (M2C_FIELD(arg1, s32 *, 8) + var_r7);
        M2C_FIELD(var_r3, f32 *, 4) = (f32) lbl_8038AE2C;
        M2C_FIELD(var_r3, f32 *, 0) = (f32) lbl_8038AE2C;
        M2C_FIELD(var_r3, u16 *, 0x1C) = 0U;
        M2C_FIELD(var_r3, u16 *, 0x1A) = 0U;
        M2C_FIELD(var_r3, u16 *, 0x18) = 0U;
        M2C_FIELD(var_r3, f32 *, 0x14) = (f32) lbl_8038AE28;
        M2C_FIELD(var_r3, f32 *, 0x10) = (f32) lbl_8038AE28;
        M2C_FIELD(var_r3, f32 *, 0xC) = (f32) lbl_8038AE28;
        if (var_r8 == NULL) {
            if (var_r6_2 != NULL) {
                if ((u8) M2C_FIELD(temp_r10_4, u8 *, 4) == 7) {
                    sp67 = M2C_FIELD(var_r6_2, u8 *, 0);
                    sp66 = M2C_FIELD(var_r6_2, u8 *, 1);
                    sp65 = M2C_FIELD(var_r6_2, u8 *, 2);
                    sp64 = M2C_FIELD(var_r6_2, u8 *, 3);
                    M2C_FIELD(var_r3, f32 *, 0) = (*( f32 *)(void *)&(sp64));
                    sp63 = M2C_FIELD(var_r6_2, u8 *, 4);
                    sp62 = M2C_FIELD(var_r6_2, u8 *, 5);
                    sp61 = M2C_FIELD(var_r6_2, u8 *, 6);
                    sp60 = M2C_FIELD(var_r6_2, u8 *, 7);
                    M2C_FIELD(var_r3, f32 *, 4) = (*( f32 *)(void *)&(sp60));
                    sp5F = M2C_FIELD(var_r6_2, u8 *, 8);
                    sp5E = M2C_FIELD(var_r6_2, u8 *, 9);
                    sp5D = M2C_FIELD(var_r6_2, u8 *, 0xA);
                    sp5C = M2C_FIELD(var_r6_2, u8 *, 0xB);
                    M2C_FIELD(var_r3, f32 *, 8) = (*( f32 *)(void *)&(sp5C));
                }
            }
        } else {
            temp_r0_2 = M2C_FIELD(temp_r10_4, u8 *, 4);
            switch (temp_r0_2) {
            case 0:
                sp5B = M2C_FIELD(var_r8, u8 *, 0);
                sp5A = M2C_FIELD(var_r8, u8 *, 1);
                sp59 = M2C_FIELD(var_r8, u8 *, 2);
                sp58 = M2C_FIELD(var_r8, u8 *, 3);
                M2C_FIELD(var_r3, f32 *, 0xC) = (*( f32 *)(void *)&(sp58));
                break;
            case 1:
                sp57 = M2C_FIELD(var_r8, u8 *, 0);
                sp56 = M2C_FIELD(var_r8, u8 *, 1);
                sp55 = M2C_FIELD(var_r8, u8 *, 2);
                sp54 = M2C_FIELD(var_r8, u8 *, 3);
                M2C_FIELD(var_r3, f32 *, 0x10) = (*( f32 *)(void *)&(sp54));
                break;
            case 2:
                sp53 = M2C_FIELD(var_r8, u8 *, 0);
                sp52 = M2C_FIELD(var_r8, u8 *, 1);
                sp51 = M2C_FIELD(var_r8, u8 *, 2);
                sp50 = M2C_FIELD(var_r8, u8 *, 3);
                M2C_FIELD(var_r3, f32 *, 0x14) = (*( f32 *)(void *)&(sp50));
                break;
            case 3:
                sp4F = M2C_FIELD(var_r8, u8 *, 0);
                sp4E = M2C_FIELD(var_r8, u8 *, 1);
                sp4D = M2C_FIELD(var_r8, u8 *, 2);
                sp4C = M2C_FIELD(var_r8, u8 *, 3);
                M2C_FIELD(var_r3, f32 *, 0xC) = (*( f32 *)(void *)&(sp4C));
                sp4B = M2C_FIELD(var_r8, u8 *, 4);
                sp4A = M2C_FIELD(var_r8, u8 *, 5);
                sp49 = M2C_FIELD(var_r8, u8 *, 6);
                sp48 = M2C_FIELD(var_r8, u8 *, 7);
                M2C_FIELD(var_r3, f32 *, 0x10) = (*( f32 *)(void *)&(sp48));
                sp47 = M2C_FIELD(var_r8, u8 *, 8);
                sp46 = M2C_FIELD(var_r8, u8 *, 9);
                sp45 = M2C_FIELD(var_r8, u8 *, 0xA);
                sp44 = M2C_FIELD(var_r8, u8 *, 0xB);
                M2C_FIELD(var_r3, f32 *, 0x14) = (*( f32 *)(void *)&(sp44));
                break;
            case 4:
                sp1C = M2C_FIELD(var_r8, u8 *, 1);
                sp1D = M2C_FIELD(var_r8, u8 *, 0);
                M2C_FIELD(var_r3, u16 *, 0x18) = (u16) sp1C;
                break;
            case 5:
                sp18 = M2C_FIELD(var_r8, u8 *, 1);
                sp19 = M2C_FIELD(var_r8, u8 *, 0);
                M2C_FIELD(var_r3, u16 *, 0x1A) = (u16) sp18;
                break;
            case 6:
                sp14 = M2C_FIELD(var_r8, u8 *, 1);
                sp15 = M2C_FIELD(var_r8, u8 *, 0);
                M2C_FIELD(var_r3, u16 *, 0x1C) = (u16) sp14;
                break;
            case 7:
                if (var_r6_2 != NULL) {
                    sp43 = M2C_FIELD(var_r6_2, u8 *, 0);
                    sp42 = M2C_FIELD(var_r6_2, u8 *, 1);
                    sp41 = M2C_FIELD(var_r6_2, u8 *, 2);
                    sp40 = M2C_FIELD(var_r6_2, u8 *, 3);
                    M2C_FIELD(var_r3, f32 *, 0) = (*( f32 *)(void *)&(sp40));
                    sp3F = M2C_FIELD(var_r6_2, u8 *, 4);
                    sp3E = M2C_FIELD(var_r6_2, u8 *, 5);
                    sp3D = M2C_FIELD(var_r6_2, u8 *, 6);
                    sp3C = M2C_FIELD(var_r6_2, u8 *, 7);
                    M2C_FIELD(var_r3, f32 *, 4) = (*( f32 *)(void *)&(sp3C));
                    sp3B = M2C_FIELD(var_r6_2, u8 *, 8);
                    sp3A = M2C_FIELD(var_r6_2, u8 *, 9);
                    sp39 = M2C_FIELD(var_r6_2, u8 *, 0xA);
                    sp38 = M2C_FIELD(var_r6_2, u8 *, 0xB);
                    M2C_FIELD(var_r3, f32 *, 8) = (*( f32 *)(void *)&(sp38));
                }
                temp_r0_3 = M2C_FIELD(M2C_FIELD(arg1, void **, 0), u8 *, 0xF) & 0xF;
                if ((temp_r0_3 < 6) != 0) {
                    if ((temp_r0_3 < 0) != 0) {
                        goto block_46;
                    }
                    sp10 = M2C_FIELD(var_r8, u8 *, 1);
                    sp11 = M2C_FIELD(var_r8, u8 *, 0);
                    M2C_FIELD(var_r3, u16 *, 0x18) = (u16) sp10;
                    spC = M2C_FIELD(var_r8, u8 *, 3);
                    spD = M2C_FIELD(var_r8, u8 *, 2);
                    M2C_FIELD(var_r3, u16 *, 0x1A) = (u16) spC;
                    sp8 = M2C_FIELD(var_r8, u8 *, 5);
                    sp9 = M2C_FIELD(var_r8, u8 *, 4);
                    M2C_FIELD(var_r3, u16 *, 0x1C) = (u16) sp8;
                } else {
block_46:
                    temp_r10_5 = M2C_FIELD(var_r8, u8 *, 2);
                    temp_r11_3 = M2C_FIELD(var_r8, u8 *, 1);
                    M2C_FIELD(var_r3, u16 *, 0x18) = (u16) ((temp_r10_5 & ~0xFFFF001F & ~0xFF00) | ((M2C_FIELD(var_r8, u8 *, 3) << 8) & 0xFF00));
                    M2C_FIELD(var_r3, u16 *, 0x1A) = (u16) (((temp_r11_3 * 8) & 0x7FFE0 & ~0xF800) | ((temp_r10_5 << 0xB) & 0xF800));
                    M2C_FIELD(var_r3, u16 *, 0x1C) = (u16) (((M2C_FIELD(var_r8, u8 *, 0) << 6) & 0x3FFFC0 & ~0xC000) | ((temp_r11_3 << 0xE) & 0xC000));
                }
                break;
            case 8:
                sp37 = M2C_FIELD(var_r8, u8 *, 0);
                sp36 = M2C_FIELD(var_r8, u8 *, 1);
                sp35 = M2C_FIELD(var_r8, u8 *, 2);
                sp34 = M2C_FIELD(var_r8, u8 *, 3);
                M2C_FIELD(var_r3, f32 *, 0) = (*( f32 *)(void *)&(sp34));
                break;
            case 9:
                sp33 = M2C_FIELD(var_r8, u8 *, 0);
                sp32 = M2C_FIELD(var_r8, u8 *, 1);
                sp31 = M2C_FIELD(var_r8, u8 *, 2);
                sp30 = M2C_FIELD(var_r8, u8 *, 3);
                M2C_FIELD(var_r3, f32 *, 4) = (*( f32 *)(void *)&(sp30));
                break;
            case 10:
                sp2F = M2C_FIELD(var_r8, u8 *, 0);
                sp2E = M2C_FIELD(var_r8, u8 *, 1);
                sp2D = M2C_FIELD(var_r8, u8 *, 2);
                sp2C = M2C_FIELD(var_r8, u8 *, 3);
                M2C_FIELD(var_r3, f32 *, 8) = (*( f32 *)(void *)&(sp2C));
                break;
            case 11:
                sp2B = M2C_FIELD(var_r8, u8 *, 0);
                sp2A = M2C_FIELD(var_r8, u8 *, 1);
                sp29 = M2C_FIELD(var_r8, u8 *, 2);
                sp28 = M2C_FIELD(var_r8, u8 *, 3);
                M2C_FIELD(var_r3, f32 *, 0) = (*( f32 *)(void *)&(sp28));
                sp27 = M2C_FIELD(var_r8, u8 *, 4);
                sp26 = M2C_FIELD(var_r8, u8 *, 5);
                sp25 = M2C_FIELD(var_r8, u8 *, 6);
                sp24 = M2C_FIELD(var_r8, u8 *, 7);
                M2C_FIELD(var_r3, f32 *, 4) = (*( f32 *)(void *)&(sp24));
                sp23 = M2C_FIELD(var_r8, u8 *, 8);
                sp22 = M2C_FIELD(var_r8, u8 *, 9);
                sp21 = M2C_FIELD(var_r8, u8 *, 0xA);
                sp20 = M2C_FIELD(var_r8, u8 *, 0xB);
                M2C_FIELD(var_r3, f32 *, 8) = (*( f32 *)(void *)&(sp20));
                break;
            }
        }
        var_r7 += 0x10;
        var_r3 += 0x20;
        var_r9 += 1;
        goto loop_52;
    }
    return var_r3;
}
