#include "types.h"

__declspec(section ".data") extern s32 lbl_802D28E4;
extern u8 lbl_803861C8;
extern const f32 lbl_80389474;

extern void *memcpy(...);
u32 fn_800D5E48(u32 arg0) {
    s32 sp94;
    s32 sp90;
    s32 sp8C;
    s32 sp88;
    s32 sp84;
    s32 sp80;
    s32 sp7C;
    s32 sp78;
    s32 sp74;
    s32 sp70;
    s32 sp6C;
    f32 sp68;
    f32 sp38;
    f32 sp34;
    f32 sp30;
    f32 sp2C;
    f32 sp28;
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f6;
    f32 temp_f6_2;
    u8 temp_r3;
    f32 temp_f6_4;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f7_3;
    f32 temp_f7_4;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_f8_3;
    f32 temp_f8_4;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_3;
    f32 temp_f6_3;
    void *temp_r4;
    void *temp_r4_2;
    void *temp_r5;
    void *temp_r5_2;
    f32 phi_f1;
    f32 phi_f2;
    f32 phi_f3;
    f32 phi_f4;
    f32 phi_f5;
    u8 *sp5C;
    f32 phi_f7;
    s32 phi_r4;
    f32 phi_f8;
    f32 *phi_r29;
    void *phi_r3;
    void *phi_r3_2;
    u32 phi_r3_3;

    f32 phi_f6;
    u8 *sp58;
    u8 *sp54;
    u8 *sp50;
    u8 *sp4C;
    u8 *sp48;
    u8 *sp44;
    u8 *sp40;
    u8 *sp3C;
    u8 *sp60;
    u8 *sp64;
    if ((s8) lbl_803861C8 == 0) {
        lbl_803861C8 = 1;
    }
    if (M2C_FIELD(arg0, u16 *, 0x44) & 0x80) {
        temp_r5 = M2C_FIELD(arg0, void **, 0xE0);
        temp_r4 = M2C_FIELD(arg0, void **, 0xE4);
        temp_f8 = M2C_FIELD(temp_r5, f32 *, 0x20);
        temp_f7 = M2C_FIELD(temp_r5, f32 *, 0x1C);
        temp_f6 = M2C_FIELD(temp_r5, f32 *, 0x18);
        temp_f5 = M2C_FIELD(temp_r5, f32 *, 0x14);
        temp_f4 = M2C_FIELD(temp_r5, f32 *, 0x10);
        temp_f3 = M2C_FIELD(temp_r5, f32 *, 0xC);
        temp_f2 = M2C_FIELD(temp_r5, f32 *, 8);
        temp_f1 = M2C_FIELD(temp_r5, f32 *, 4);
        M2C_FIELD(&lbl_802D28E4, f32 *, 0) = M2C_FIELD(temp_r5, f32 *, 0);
        M2C_FIELD(&lbl_802D28E4, f32 *, 4) = temp_f1;
        M2C_FIELD(&lbl_802D28E4, f32 *, 8) = temp_f2;
        M2C_FIELD(&lbl_802D28E4, f32 *, 0xC) = temp_f3;
        if (M2C_FIELD(&lbl_802D28E4, f32 *, 0xC)) M2C_FIELD(&lbl_802D28E4, f32 *, 0x10) = temp_f4;
        M2C_FIELD(&lbl_802D28E4, f32 *, 0x14) = temp_f5;
        M2C_FIELD(&lbl_802D28E4, f32 *, 0x18) = temp_f6;
        M2C_FIELD(&lbl_802D28E4, f32 *, 0x1C) = temp_f7;
        M2C_FIELD(&lbl_802D28E4, f32 *, 0x20) = temp_f8;
        M2C_FIELD(&lbl_802D28E4, f32 *, 0x24) = (f32) M2C_FIELD(temp_r4, f32 *, 0);
        M2C_FIELD(&lbl_802D28E4, f32 *, 0x28) = (f32) M2C_FIELD(temp_r4, f32 *, 4);
        M2C_FIELD(&lbl_802D28E4, f32 *, 0x2C) = (f32) M2C_FIELD(temp_r4, f32 *, 8);
        phi_f1 = temp_f1;
        phi_f2 = temp_f2;
        phi_f3 = temp_f3;
        phi_f4 = temp_f4;
        phi_f5 = temp_f5;
        phi_f6 = temp_f6;
        phi_f7 = temp_f7;
        phi_f8 = temp_f8;
    } else {
        temp_r5_2 = M2C_FIELD(arg0, void **, 0xE0);
        temp_r4_2 = M2C_FIELD(arg0, void **, 0xE4);
        temp_f8_2 = M2C_FIELD(temp_r5_2, f32 *, 0x28);
        temp_f7_2 = M2C_FIELD(temp_r5_2, f32 *, 0x24);
        temp_f6_2 = M2C_FIELD(temp_r5_2, f32 *, 0x20);
        temp_f5_2 = M2C_FIELD(temp_r5_2, f32 *, 0x18);
        temp_f4_2 = M2C_FIELD(temp_r5_2, f32 *, 0x14);
        temp_f3_2 = M2C_FIELD(temp_r5_2, f32 *, 0x10);
        temp_f2_2 = M2C_FIELD(temp_r5_2, f32 *, 8);
        temp_f1_2 = M2C_FIELD(temp_r5_2, f32 *, 4);
        M2C_FIELD(&lbl_802D28E4, f32 *, 0) = M2C_FIELD(temp_r5_2, f32 *, 0);
        M2C_FIELD(&lbl_802D28E4, f32 *, 4) = temp_f1_2;
        M2C_FIELD(&lbl_802D28E4, f32 *, 8) = temp_f2_2;
        M2C_FIELD(&lbl_802D28E4, f32 *, 0xC) = temp_f3_2;
        M2C_FIELD(&lbl_802D28E4, f32 *, 0x10) = temp_f4_2;
        M2C_FIELD(&lbl_802D28E4, f32 *, 0x14) = temp_f5_2;
        M2C_FIELD(&lbl_802D28E4, f32 *, 0x18) = temp_f6_2;
        M2C_FIELD(&lbl_802D28E4, f32 *, 0x1C) = temp_f7_2;
        M2C_FIELD(&lbl_802D28E4, f32 *, 0x20) = temp_f8_2;
        M2C_FIELD(&lbl_802D28E4, f32 *, 0x24) = (f32) M2C_FIELD(temp_r4_2, f32 *, 0);
        M2C_FIELD(&lbl_802D28E4, f32 *, 0x28) = (f32) M2C_FIELD(temp_r4_2, f32 *, 4);
        M2C_FIELD(&lbl_802D28E4, f32 *, 0x2C) = (f32) M2C_FIELD(temp_r4_2, f32 *, 8);
        phi_f1 = temp_f1_2;
        phi_f2 = temp_f2_2;
        phi_f3 = temp_f3_2;
        phi_f4 = temp_f4_2;
        phi_f5 = temp_f5_2;
        phi_f6 = temp_f6_2;
        phi_f7 = temp_f7_2;
        phi_f8 = temp_f8_2;
    }
    if (M2C_FIELD(arg0, u8 *, 0x46) & 4) {
        temp_f1_3 = M2C_FIELD(&lbl_802D28E4, f32 *, 0x28);
        M2C_FIELD(&lbl_802D28E4, f32 *, 0x28) = (f32) (temp_f1_3 * lbl_80389474);
        phi_f1 = temp_f1_3;
    }
    if (M2C_FIELD(arg0, u16 *, 0x44) & 0x800) {
        phi_r29 = (float *) (&lbl_802D28E4);
    } else {
        if ((u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x6C), u8 *, 9) != 0) {

        }
        fn_800134B4(phi_f1, phi_f2, phi_f3, phi_f4, phi_f5, phi_f6, phi_f7, phi_f8);
        sp68 = sp38;
        sp6C = (int) (sp3C);
        sp70 = (int) (sp40);
        sp74 = (int) (sp44);
        sp78 = (int) (sp48);
        sp7C = (int) (sp4C);
        sp80 = (int) (sp50);
        sp84 = (int) (sp54);
        sp88 = (int) (sp58);
        sp8C = (int) (sp5C);
        sp90 = (int) (sp60);
        sp94 = (int) (sp64);
        phi_r29 = &sp68;
    }
    temp_r0 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x6C), u8 *, 7);
    if (temp_r0 != 0) {
        phi_r4 = arg0 + temp_r0 + 0x6C;
    } else {
        phi_r4 = 0;
    }
    M2C_STRUCT_COPY(phi_r4, phi_r29, 0x30);
    temp_r3 = M2C_FIELD(arg0, u8 *, 0x47);
    phi_r3_3 = (u32) temp_r3;
    if (temp_r3 & ~0xFFFFFF7F) {
        if (temp_r3 & 1) {
            temp_r0_2 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x6C), u8 *, 7);
            if (temp_r0_2 != 0) {
                phi_r3 = (void *) (arg0 + temp_r0_2 + 0x6C);
            } else {
                phi_r3 = NULL;
            }
            temp_f6_3 = M2C_FIELD(arg0, f32 *, 0x108);
            temp_f7_3 = M2C_FIELD(arg0, f32 *, 0x104);
            temp_f8_3 = M2C_FIELD(arg0, f32 *, 0x10C);
            sp14 = (temp_f8_3 * M2C_FIELD(phi_r3, f32 *, 0x18)) + ((temp_f7_3 * M2C_FIELD(phi_r3, f32 *, 0)) + (temp_f6_3 * M2C_FIELD(phi_r3, f32 *, 0xC)));
            sp18 = (temp_f8_3 * M2C_FIELD(phi_r3, f32 *, 0x1C)) + ((temp_f7_3 * M2C_FIELD(phi_r3, f32 *, 4)) + (temp_f6_3 * M2C_FIELD(phi_r3, f32 *, 0x10)));
            sp1C = (temp_f8_3 * M2C_FIELD(phi_r3, f32 *, 0x20)) + ((temp_f7_3 * M2C_FIELD(phi_r3, f32 *, 8)) + (temp_f6_3 * M2C_FIELD(phi_r3, f32 *, 0x14)));
            sp2C = sp14;
            sp30 = sp18;
            sp34 = sp1C;
            M2C_FIELD(arg0, f32 *, 0x110) = sp2C;
            M2C_FIELD(arg0, f32 *, 0x114) = sp30;
            M2C_FIELD(arg0, f32 *, 0x118) = sp34;
            phi_r3_3 = (*( u32 *)(void *)&(sp18));
        }
        if (M2C_FIELD(arg0, u8 *, 0x47) & 2) {
            temp_r0_3 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x6C), u8 *, 7);
            if (temp_r0_3 != 0) {
                phi_r3_2 = (void *) (arg0 + temp_r0_3 + 0x6C);
            } else {
                phi_r3_2 = NULL;
            }
            temp_f6_4 = M2C_FIELD(arg0, f32 *, 0x120);
            temp_f7_4 = M2C_FIELD(arg0, f32 *, 0x11C);
            temp_f8_4 = M2C_FIELD(arg0, f32 *, 0x124);
            sp8 = (temp_f8_4 * M2C_FIELD(phi_r3_2, f32 *, 0x18)) + ((temp_f7_4 * M2C_FIELD(phi_r3_2, f32 *, 0)) + (temp_f6_4 * M2C_FIELD(phi_r3_2, f32 *, 0xC)));
            spC = (temp_f8_4 * M2C_FIELD(phi_r3_2, f32 *, 0x1C)) + ((temp_f7_4 * M2C_FIELD(phi_r3_2, f32 *, 4)) + (temp_f6_4 * M2C_FIELD(phi_r3_2, f32 *, 0x10)));
            sp10 = (temp_f8_4 * M2C_FIELD(phi_r3_2, f32 *, 0x20)) + ((temp_f7_4 * M2C_FIELD(phi_r3_2, f32 *, 8)) + (temp_f6_4 * M2C_FIELD(phi_r3_2, f32 *, 0x14)));
            sp20 = sp8;
            sp24 = spC;
            sp28 = sp10;
            M2C_FIELD(arg0, f32 *, 0x128) = sp20;
            M2C_FIELD(arg0, f32 *, 0x12C) = sp24;
            M2C_FIELD(arg0, f32 *, 0x130) = sp28;
            phi_r3_3 = (*( u32 *)(void *)&(spC));
        }
    }
    return phi_r3_3;
}
