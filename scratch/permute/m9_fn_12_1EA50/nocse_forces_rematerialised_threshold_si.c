#include "types.h"

extern void *lbl_12_bss_68;
__declspec(section ".data") extern M2C_UNK lbl_12_rodata_C08;
__declspec(section ".data") extern f32 lbl_12_rodata_C18;
__declspec(section ".data") extern f32 lbl_12_rodata_C20;
__declspec(section ".data") extern f32 lbl_12_rodata_C38;
__declspec(section ".data") extern f32 lbl_12_rodata_C54;
__declspec(section ".data") extern f32 lbl_12_rodata_C58;
__declspec(section ".data") extern f32 lbl_12_rodata_C5C;
__declspec(section ".data") extern f32 lbl_12_rodata_C60;
__declspec(section ".data") extern f32 lbl_12_rodata_C64;
__declspec(section ".data") extern f32 lbl_12_rodata_C68;
__declspec(section ".data") extern f32 lbl_12_rodata_C6C;
__declspec(section ".data") extern f32 lbl_12_rodata_C70;
__declspec(section ".data") extern f32 lbl_12_rodata_C74;
__declspec(section ".data") extern f32 lbl_12_rodata_C78;
extern M2C_UNK lbl_8029B2F0;
extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AFC;
extern f32 lbl_80385B00;
extern u8 lbl_80385C90;

void fn_12_1EA50(u8 *arg0) {
    M2C_UNK sp5C;
    f32 sp24;
    f32 sp28;
    M2C_UNK sp2C;
    f32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s16 spC;
    s16 spA;
    s16 sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;
    s16 temp_r0;
    s16 temp_r3;
    s16 temp_r3_2;
    s16 temp_r4;
    s32 temp_r31;
    s32 temp_r4_3;
    u32 temp_r4_2;
    void *temp_r30;
    void *temp_r3_3;
    s32 phi_r3;
    u8 *phi_r30;
    u32 phi_r4;
    s32 phi_r31;
    u32 phi_r4_2;

    u8 *unksp12;
    sp10 = M2C_FIELD(&lbl_12_rodata_C08, s32 *, 0);
    sp14 = M2C_FIELD(&lbl_12_rodata_C08, s32 *, 4);
    sp18 = M2C_FIELD(&lbl_12_rodata_C08, s32 *, 8);
    sp1C = M2C_FIELD(&lbl_12_rodata_C08, s32 *, 0xC);
    fn_800139B8((s32) &sp5C, arg0 + 0x10E, 4, arg0 + 0xFC);
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x114);
    ((s32)0);
    if (temp_f1 == lbl_12_rodata_C18) {
        M2C_FIELD(arg0, s16 *, 0x122) = (s16) (M2C_FIELD(arg0, s16 *, 0x122) - 1);
        if ((s16) M2C_FIELD(arg0, s16 *, 0x120) == 0) {
            if ((s16) M2C_FIELD(arg0, s16 *, 0x122) <= 0) {
                M2C_FIELD(arg0, s16 *, 0x120) = 1;
                M2C_FIELD(arg0, s16 *, 0x122) = (s16) (&sp10)[lbl_80385C90];
            }
        } else if ((s16) M2C_FIELD(arg0, s16 *, 0x122) <= 0) {
            M2C_FIELD(arg0, s16 *, 0x120) = 0;
            M2C_FIELD(arg0, u8 ***, 0x122) = (unsigned char **) ((s16) (M2C_FIELD(unksp12, u8 ***, 0))[lbl_80385C90]);
        }
        sp20 = M2C_FIELD(arg0, f32 *, 0xE4) - M2C_FIELD(&lbl_8029B2F0, f32 *, 0);
        sp24 = M2C_FIELD(arg0, f32 *, 0xE8) - M2C_FIELD(&lbl_8029B2F0, f32 *, 4);
        sp28 = M2C_FIELD(arg0, f32 *, 0xEC) - M2C_FIELD(&lbl_8029B2F0, f32 *, 8);
        fn_80013160(&sp20, &sp20, &lbl_8029B2F0 + 0x2C);
        if (sp28 > lbl_12_rodata_C54) {
            M2C_FIELD(arg0, s16 *, 0x120) = 0;
            M2C_FIELD(arg0, s16 *, 0x122) = 0;
        }
        if ((s16) M2C_FIELD(arg0, s16 *, 0x11E) > -0x14) {
            temp_r3 = M2C_FIELD(arg0, s16 *, 0x11C);
            if (temp_r3 <= -3) {
                if (temp_r3 < (s16) M2C_FIELD(arg0, s16 *, 0x118)) {
                    phi_r3 = 0;
                } else {
                    phi_r3 = (s32) (fn_80015AFC(2) * 2) >> 8;
                }
            } else keep the source, add -opt nocse so 3 is reloaded per chain {
                if (temp_r3 > (s16) M2C_FIELD(arg0, s16 *, 0x118)) {
                    phi_r3 = 0;
                } else {
                    phi_r3 = ((s32) (fn_80015AFC(2) * 2) >> 8) - 1;
                }
            } else {
                temp_r0 = M2C_FIELD(arg0, s16 *, 0x118);
                if (temp_r3 < temp_r0) {
                    phi_r3 = ((s32) (fn_80015AFC(2) * 2) >> 8) - 1;
                } else if (temp_r3 > temp_r0) {
                    phi_r3 = (s32) (fn_80015AFC(2) * 2) >> 8;
                } else {
                    phi_r3 = ((s32) (fn_80015AFC(2) * 3) >> 8) - 1;
                }
            }
            M2C_FIELD(arg0, s16 *, 0x118) = (s16) M2C_FIELD(arg0, s16 *, 0x11C);
            M2C_FIELD(arg0, s16 *, 0x11A) = (s16) M2C_FIELD(arg0, s16 *, 0x11E);
            M2C_FIELD(arg0, s16 *, 0x11C) = (s16) (M2C_FIELD(arg0, s16 *, 0x118) + phi_r3);
            if (phi_r3 == 0) {
                M2C_FIELD(arg0, s16 *, 0x11E) = (s16) (M2C_FIELD(arg0, s16 *, 0x11A) - 1);
            } else {
                M2C_FIELD(arg0, s16 *, 0x11E) = (s16) M2C_FIELD(arg0, s16 *, 0x11A);
            }
            M2C_FIELD(arg0, f32 *, 0x114) = (f32) lbl_12_rodata_C20;
            if ((s16) M2C_FIELD(arg0, s16 *, 0x120) != 0) {
                temp_r30 = arg0 + ((M2C_FIELD(arg0, s16 *, 0x124) * 0x4C) + 0x130);
                M2C_FIELD(temp_r30, f32 *, 0x44) = (f32) lbl_12_rodata_C58;
                M2C_FIELD(temp_r30, f32 *, 0x30) = (f32) lbl_12_rodata_C20;
                M2C_FIELD(temp_r30, f32 *, 0x38) = (f32) lbl_12_rodata_C18;
                sp8 = 0;
                temp_r4 = M2C_FIELD(arg0, s16 *, 0x11C);
                temp_r3_2 = M2C_FIELD(arg0, s16 *, 0x118);
                if (temp_r4 < temp_r3_2) {
                    spA = 0x4000;
                } else if (temp_r4 > temp_r3_2) {
                    spA = -0x4000;
                } else {
                    spA = 0;
                }
                spC = 0;
                sp24 = lbl_12_rodata_C60;
                sp20 = lbl_12_rodata_C5C * (f32) M2C_FIELD(arg0, s16 *, 0x118);
                sp28 = lbl_12_rodata_C5C * (f32) M2C_FIELD(arg0, s16 *, 0x11A);
                fn_800139B8((s32) &sp2C, (s32) &sp8, 4, (s32) &sp20);
                fn_800134B4(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                M2C_FIELD(temp_r30, f32 *, 0x40) = (f32) lbl_12_rodata_C18;
                M2C_FIELD(arg0, s16 *, 0x124) = (s16) (M2C_FIELD(arg0, s16 *, 0x124) + 1);
                if ((s16) M2C_FIELD(arg0, s16 *, 0x124) >= 9) {
                    M2C_FIELD(arg0, s16 *, 0x124) = 0;
                }
            }
        }
    } else {
        M2C_FIELD(arg0, f32 *, 0x114) = (f32) (temp_f1 - lbl_12_rodata_C64);
    }
    temp_f4 = M2C_FIELD(arg0, f32 *, 0x114);
    temp_f5 = lbl_12_rodata_C20 - temp_f4;
    M2C_FIELD(arg0, f32 *, 0xF0) = (f32) (lbl_12_rodata_C5C * (((f32) M2C_FIELD(arg0, s16 *, 0x118) * temp_f4) + ((f32) M2C_FIELD(arg0, s16 *, 0x11C) * temp_f5)));
    M2C_FIELD(arg0, f32 *, 0xF8) = (f32) (lbl_12_rodata_C5C * (((f32) M2C_FIELD(arg0, s16 *, 0x11A) * temp_f4) + ((f32) M2C_FIELD(arg0, s16 *, 0x11E) * temp_f5)));
    fn_800139B8((s32) &sp2C, (s32) (arg0 + 0x108), 4, (s32) (arg0 + 0xF0));
    temp_f31 = lbl_12_rodata_C18;
    phi_r30 = arg0 + 0x130;
    phi_r4 = (u32) (u64) fn_800134B4(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    phi_r31 = 0;
    do {
        temp_r4_2 = (u32) (u64) fn_80067A14((u32) M2C_FIELD(phi_r30, s16 *, 0x48), phi_r4, ((s32)0));
        temp_f1_2 = M2C_FIELD(phi_r30, f32 *, 0x44);
        phi_r4 = temp_r4_2;
        phi_r4_2 = temp_r4_2;
        if (temp_f1_2 > temp_f31) {
            if (temp_f1_2 < lbl_12_rodata_C68) {
                M2C_FIELD(phi_r30, f32 *, 0x30) = (f32) (M2C_FIELD(phi_r30, f32 *, 0x30) - lbl_12_rodata_C64);
                phi_r4_2 = (u32) &lbl_12_rodata_C64;
                if (M2C_FIELD(phi_r30, f32 *, 0x30) < lbl_12_rodata_C18) {
                    M2C_FIELD(phi_r30, f32 *, 0x30) = (f32) lbl_12_rodata_C18;
                }
            }
            if (M2C_FIELD(phi_r30, f32 *, 0x44) < lbl_12_rodata_C6C) {
                M2C_FIELD(phi_r30, f32 *, 0x38) = (f32) (M2C_FIELD(phi_r30, f32 *, 0x38) + lbl_12_rodata_C64);
                phi_r4_2 = (u32) &lbl_12_rodata_C64;
                if (M2C_FIELD(phi_r30, f32 *, 0x38) > lbl_12_rodata_C20) {
                    M2C_FIELD(phi_r30, f32 *, 0x38) = (f32) lbl_12_rodata_C20;
                }
            }
            if (M2C_FIELD(phi_r30, f32 *, 0x38) > lbl_12_rodata_C38) {
                fn_800679D4((u32) M2C_FIELD(phi_r30, s16 *, 0x48), phi_r4_2, ((s32)0));
            }
            temp_r4_3 = (phi_r31 + 1) & ~((s32) ~((phi_r31 - 8) | (8 - phi_r31)) >> 0x1F);
            temp_r3_3 = arg0 + (temp_r4_3 * 0x4C);
            temp_f1_3 = M2C_FIELD(temp_r3_3, f32 *, 0x154) - M2C_FIELD(phi_r30, f32 *, 0x24);
            sp20 = temp_f1_3;
            temp_f1_4 = M2C_FIELD(temp_r3_3, f32 *, 0x158) - M2C_FIELD(phi_r30, f32 *, 0x28);
            sp24 = temp_f1_4;
            temp_f3 = M2C_FIELD(temp_r3_3, f32 *, 0x15C) - M2C_FIELD(phi_r30, f32 *, 0x2C);
            sp28 = temp_f3;
            ((s32)0);
            phi_r4 = (u32) temp_r4_3;
            if (((temp_f3 * temp_f3) + ((temp_f1_3 * temp_f1_3) + (temp_f1_4 * temp_f1_4))) == lbl_12_rodata_C70) {
                M2C_FIELD(phi_r30, f32 *, 0x34) = (f32) M2C_FIELD(temp_r3_3, f32 *, 0x160);
                M2C_FIELD(phi_r30, f32 *, 0x3C) = (f32) M2C_FIELD(temp_r3_3, f32 *, 0x168);
            } else {
                M2C_FIELD(phi_r30, f32 *, 0x34) = (f32) M2C_FIELD(phi_r30, f32 *, 0x30);
                M2C_FIELD(phi_r30, f32 *, 0x3C) = (f32) M2C_FIELD(phi_r30, f32 *, 0x38);
            }
            if ((temp_r4_3 == (s16) M2C_FIELD(arg0, s16 *, 0x124)) && ((s16) M2C_FIELD(arg0, s16 *, 0x120) != 0)) {
                M2C_FIELD(phi_r30, f32 *, 0x40) = (f32) (lbl_12_rodata_C5C * (lbl_12_rodata_C20 - M2C_FIELD(arg0, f32 *, 0x114)));
                phi_r4 = (u32) &lbl_12_rodata_C5C;
            } else {
                M2C_FIELD(phi_r30, f32 *, 0x40) = (f32) lbl_12_rodata_C5C;
            }
            M2C_FIELD(phi_r30, f32 *, 0x44) = (f32) (M2C_FIELD(phi_r30, f32 *, 0x44) - lbl_80385B00);
        } else {
            M2C_FIELD(phi_r30, f32 *, 0x44) = (f32) lbl_12_rodata_C18;
        }
        temp_r31 = phi_r31 + 1;
        phi_r30 += 0x4C;
        phi_r31 = temp_r31;
    } while (temp_r31 < 9);
    M2C_FIELD(arg0, s32 *, 0x128) = (s32) (M2C_FIELD(arg0, s32 *, 0x128) + lbl_80385AFC);
    fn_80013454(M2C_FIELD(phi_r30, f32 *, 0x44), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    if ((s16) M2C_FIELD(arg0, s16 *, 0x120) != 0) {
        if ((s16) M2C_FIELD(arg0, s16 *, 0x126) < 0) {
            M2C_FIELD(arg0, s16 *, 0x126) = fn_800911D4(0x1AU, (u32) (arg0 + 0x3DC), 0U, (u32) arg0, ((s32)0), ((s32)0), ((s32)0), lbl_12_rodata_C20, lbl_12_rodata_C74);
        }
    } else {
        M2C_FIELD(arg0, s16 *, 0x126) = fn_80091020((u32) M2C_FIELD(arg0, s16 *, 0x126), lbl_12_rodata_C74);
    }
    if ((void *) lbl_12_bss_68 == NULL) {
        fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
        return;
    }
    if (M2C_FIELD(lbl_12_bss_68, f32 *, 0x38) > (lbl_12_rodata_C78 + M2C_FIELD(arg0, f32 *, 0x12C))) {
        fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
    }
}
