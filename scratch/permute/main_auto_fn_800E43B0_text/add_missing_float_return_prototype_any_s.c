#include "types.h"

extern f32 lbl_80385544;
extern f32 lbl_8038554C;
extern f32 lbl_80385550;
extern f32 lbl_80385554;
extern volatile f32 lbl_8038555C;
extern f32 lbl_80385560;
extern volatile f32 lbl_80385564;
extern volatile f32 lbl_80385568;
extern f32 lbl_8038556C;
extern f32 lbl_80385570;
extern f32 lbl_80385574;
extern f32 lbl_80385578;
extern f32 lbl_8038557C;
extern f32 lbl_80385580;
extern f32 lbl_80385584;
extern f32 lbl_80385B08;
extern f32 lbl_803861F8;
extern f32 lbl_803861FC;
extern const s32 lbl_8038959C;
extern f32 lbl_803895A8;
extern const f32 lbl_803895B4;
extern f32 lbl_8038962C;
extern const f32 lbl_80389630;
extern f32 lbl_80389634;
extern const f32 lbl_80389638;

void fn_800E43B0(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    s32 sp184;
    s32 sp180;
    s32 sp168;
    s32 sp164;
    s32 sp160;
    s32 sp15C;
    s32 sp158;
    s32 sp154;
    s32 sp150;
    s32 sp14C;
    s32 sp148;
    M2C_UNK sp4C;
    s32 sp140;
    s32 temp_r28_2;
    M2C_UNK sp10C;
    M2C_UNK spDC;
    s32 spAC;
    f32 spA8;
    f32 spA4;
    f32 spA0;
    f32 sp9C;
    f32 sp98;
    f32 sp94;
    s32 sp90;
    s32 sp8C;
    s16 sp88;
    s16 sp86;
    s16 sp84;
    s32 sp80;
    s32 sp7C;
    M2C_UNK sp74;
    s32 sp70;
    s32 sp6C;
    s32 sp68;
    s32 sp64;
    s32 sp60;
    s32 sp5C;
    s32 sp58;
    s32 sp54;
    s32 sp144;
    s32 sp48;
    s32 sp44;
    s32 sp40;
    s32 sp3C;
    s32 sp38;
    s32 sp34;
    M2C_UNK sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    u8 *spD4;
    u8 *spD0;
    u8 *spCC;
    u8 *spC8;
    u8 *spC4;
    u8 *spC0;
    u8 *spBC;
    u8 *spB8;
    u8 *spB4;
    u8 *spB0;
    u8 *unkspE;
    u8 *unkspD;
    u8 *spD8;
    s32 spC;                                        /* compiler-managed */
    s32 sp8;
    f32 temp_f12;
    f32 temp_f23;
    f32 temp_f23_2;
    f32 temp_f23_3;
    f32 temp_f23_4;
    f32 temp_f23_5;
    f32 temp_f23_6;
    f32 temp_f24;
    f32 temp_f24_2;
    f32 temp_f24_3;
    f32 temp_f24_4;
    f32 temp_f24_5;
    f32 temp_f25;
    f32 temp_f25_2;
    f32 temp_f25_3;
    f32 temp_f25_4;
    f32 temp_f25_5;
    f32 temp_f26;
    f32 temp_f26_2;
    f32 temp_f27;
    f32 temp_f27_2;
    f32 temp_f27_3;
    f32 temp_f27_4;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    s32 temp_r28;
    s32 sp13C;
    s32 temp_r28_3;
    s32 temp_r30;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 temp_r3_5;
    u8 phi_r28;
    u8 *phi_r4;
    s32 phi_r5;
    u8 *phi_r4_2;
    s32 phi_r5_2;
    s32 phi_r29;
    void *phi_r28_2;
    s32 phi_r28_3;

    sp8C = 0;
    sp90 = -1;
    phi_r28 = 0U;
    if ((fn_800AA0B8(&sp10) == 0) || (sp10 != 5)) {
        phi_r28 = 1U;
    }
    if (phi_r28) {
        M2C_FIELD(arg0, f32 *, 0x3C) = (f32) (M2C_FIELD(arg0, f32 *, 0x3C) - lbl_80385B08);
        if (M2C_FIELD(arg0, f32 *, 0x3C) < lbl_803895A8) {
            temp_r28 = M2C_FIELD(arg0, s32 *, 0xA8);
            temp_r3 = (s32) (temp_r28 * fn_801F9500()) / 32768;
            phi_r4 = (void *) arg0;
            phi_r5 = 0;
loop_10:
            if (temp_r3 >= (s16) M2C_FIELD(phi_r4, s16 *, 0x4C)) {
                phi_r4 += 8;
                phi_r5 += 1;
                goto loop_10;
            }
            temp_r28_2 = phi_r5 * 8;
            if (fn_8006EE74(M2C_FIELD((temp_r28_2 + arg0), u32 *, 0x48), -1U, (u32) &sp13C, 0U) == 0) {
                *((s32 *) &spC) = lbl_8038959C;
                if (M2C_FIELD((arg0 + temp_r28_2), s16 *, 0x4E) == 0) {
                    sp84 = 0;
                    sp86 = -0x8000;
                    sp88 = 0;
                    fn_800139B8((s32) &sp10C, (s32) &sp84, 4, 0);
                    fn_800134B4(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    sp13C = spAC;
                    sp140 = (int) (spB0);
                    sp144 = (int) (spB4);
                    sp148 = (int) (spB8);
                    sp14C = (int) (spBC);
                    sp150 = (int) (spC0);
                    sp154 = (int) (spC4);
                    sp158 = (int) (spC8);
                    sp15C = (int) (spCC);
                    sp160 = (int) (spD0);
                    sp164 = (int) (spD4);
                    sp168 = (int) (spD8);
                    spC = 0x5F;
                    unkspD = (unsigned char *) (0xFF);
                    unkspE = (unsigned char *) (0xFF);
                } else {
                    spC = 0xC8;
                    unkspD = (unsigned char *) (0x7F);
                    unkspE = (unsigned char *) (0x2F);
                }
                fn_800D335C((u32) &sp74, (u32) &sp8C, 0U, 0x15CU, 0U, 0U, 0U, 1U, lbl_80385544);
                sp6C = sp8C;
                sp70 = sp90;
                fn_800D32DC(&sp6C, 0, sp8C, ((s32)0));
                sp64 = sp8C;
                sp68 = sp90;
                fn_800D214C(&sp64, fn_801EFB1C(lbl_803861F8, ((s32)0)));
                sp5C = sp8C;
                sp60 = sp90;
                fn_800D2B1C((u32) &sp5C, (u32) &sp13C);
                sp8 = (s32) spC;
                sp54 = sp8C;
                sp58 = sp90;
                fn_800D1834(&sp54, &sp8, -1);
                temp_f25 = lbl_80385550;
                temp_f24 = lbl_8038554C;
                M2C_FIELD(arg0, f32 *, 0x3C) = (f32) (M2C_FIELD(arg0, f32 *, 0x3C) + (temp_f24 + (((temp_f25 - temp_f24) * (f32) fn_801F9500()) / lbl_803895B4)));
            } else {
                M2C_FIELD(arg0, f32 *, 0x3C) = (f32) lbl_803895A8;
            }
        }
        M2C_FIELD(arg0, f32 *, 0x40) = (f32) (M2C_FIELD(arg0, f32 *, 0x40) - lbl_80385B08);
        if (M2C_FIELD(arg0, f32 *, 0x40) < lbl_803895A8) {
            temp_r30 = M2C_FIELD(arg0, s32 *, 0xA8);
            temp_r3_2 = (s32) (temp_r30 * fn_801F9500()) / 32768;
            phi_r4_2 = (void *) arg0;
            phi_r5_2 = 0;
loop_20:
            if (temp_r3_2 >= (s16) M2C_FIELD(phi_r4_2, s16 *, 0x4C)) {
                phi_r4_2 += 8;
                phi_r5_2 += 1;
                goto loop_20;
            }
            if (fn_8006EE74(M2C_FIELD((arg0 + (phi_r5_2 * 8)), u32 *, 0x48), -1U, (u32) &spDC, 0U) == 0) {
                fn_800D335C((u32) &sp4C, (u32) &sp8C, 0U, 0x15BU, 0U, 0U, 0U, 1U, lbl_80385554);
                sp44 = sp8C;
                sp48 = sp90;
                fn_800D32DC(&sp44, 0, sp8C, ((s32)0));
                sp3C = sp8C;
                sp40 = sp90;
                fn_800D214C(&sp3C, fn_801EFB1C(lbl_803861FC, ((s32)0)));
                sp34 = sp8C;
                sp38 = sp90;
                fn_800D2B1C((u32) &sp34, (u32) &spDC);
                temp_f25_2 = lbl_80385560;
                temp_f24_2 = lbl_8038555C;
                M2C_FIELD(arg0, f32 *, 0x40) = (f32) (M2C_FIELD(arg0, f32 *, 0x40) + (temp_f24_2 + (((temp_f25_2 - temp_f24_2) * (f32) fn_801F9500()) / lbl_803895B4)));
            } else {
                M2C_FIELD(arg0, f32 *, 0x40) = (f32) lbl_803895A8;
            }
        }
        M2C_FIELD(arg0, f32 *, 0x44) = (f32) (M2C_FIELD(arg0, f32 *, 0x44) - lbl_80385B08);
        if (M2C_FIELD(arg0, f32 *, 0x44) < lbl_803895A8) {
            temp_f25_3 = lbl_80385568;
            temp_f24_3 = lbl_80385564;
            M2C_FIELD(arg0, f32 *, 0x44) = (f32) (M2C_FIELD(arg0, f32 *, 0x44) + (temp_f24_3 + (((temp_f25_3 - temp_f24_3) * (f32) fn_801F9500()) / lbl_803895B4)));
            phi_r29 = 0;
            phi_r28_2 = NULL;
loop_27:
            if ((phi_r29 < 4) && ((!phi_r28_2))) {
                phi_r29 += 1;
                phi_r28_2 = (void *) (fn_8001DB04((u32) phi_r29));
                goto loop_27;
            }
            if (phi_r28_2 != NULL) {
                temp_f26 = lbl_8038556C;
                temp_f24_4 = -temp_f26;
                temp_f23 = lbl_8038962C * temp_f24_4;
                temp_f25_4 = lbl_80389630 * temp_f24_4;
                temp_f23_2 = temp_f23 + ((((lbl_8038962C * temp_f26) - temp_f23) * (f32) fn_801F9500()) / lbl_803895B4);
                temp_f12 = temp_f25_4 + ((((lbl_80389630 * temp_f26) - temp_f25_4) * (f32) fn_801F9500()) / lbl_803895B4);
                sp7C = 0;
                temp_f24_5 = M2C_FIELD(phi_r28_2, f32 *, 0x70) + ((temp_f26 * M2C_FIELD(phi_r28_2, f32 *, 0x60)) + ((temp_f12 * M2C_FIELD(phi_r28_2, f32 *, 0x40)) + (temp_f23_2 * M2C_FIELD(phi_r28_2, f32 *, 0x50))));
                temp_f26_2 = M2C_FIELD(phi_r28_2, f32 *, 0x74) + ((temp_f26 * M2C_FIELD(phi_r28_2, f32 *, 0x64)) + ((temp_f12 * M2C_FIELD(phi_r28_2, f32 *, 0x44)) + (temp_f23_2 * M2C_FIELD(phi_r28_2, f32 *, 0x54))));
                temp_f25_5 = M2C_FIELD(phi_r28_2, f32 *, 0x78) + ((temp_f26 * M2C_FIELD(phi_r28_2, f32 *, 0x68)) + ((temp_f12 * M2C_FIELD(phi_r28_2, f32 *, 0x48)) + (temp_f23_2 * M2C_FIELD(phi_r28_2, f32 *, 0x58))));
                sp80 = -1;
                temp_f29 = lbl_80389638;
                temp_f30 = lbl_803895B4;
                temp_f31 = lbl_80389634;
                phi_r28_3 = 0;
                do {
                    temp_f23_3 = temp_f31 + ((temp_f29 * (f32) fn_801F9500()) / temp_f30);
                    temp_f27 = temp_f31 + ((temp_f29 * (f32) fn_801F9500()) / temp_f30);
                    temp_r3_3 = fn_801F9500();
                    sp184 = temp_r3_3 ^ 0x80000000;
                    temp_f23_4 = lbl_80385574;
                    sp180 = 0x43300000;
                    temp_f27_2 = lbl_80385570;
                    sp98 = temp_f26_2 + temp_f27;
                    sp9C = temp_f23_3 + temp_f25_5;
                    spA4 = sp98;
                    spA8 = sp9C;
                    sp94 = temp_f24_5 + (temp_f31 + ((temp_f29 * (f32) temp_r3_3) / temp_f30));
                    spA0 = sp94;
                    fn_800D335C((u32) &sp2C, (u32) &sp7C, 0U, 0x15AU, (u32) &spA0, 0U, 0U, 1U, temp_f27_2 + (((temp_f23_4 - temp_f27_2) * (f32) fn_801F9500()) / temp_f30));
                    temp_f27_3 = lbl_8038557C;
                    temp_f23_5 = lbl_80385578;
                    temp_r3_4 = fn_801F9500();
                    sp24 = sp7C;
                    sp28 = sp80;
                    fn_800D32DC(&sp24, 0, sp7C, ((s32)0));
                    temp_f27_4 = lbl_80385584;
                    temp_f23_6 = lbl_80385580;
                    /* add `extern f32 fn_801F9500(s32);` at file scope if retail shows a bare `bl` with no conversion */
                    temp_r3_5 = fn_801F9500();
                    sp1C = sp7C;
                    sp20 = sp80;
                    fn_800D23DC(&sp1C);
                    sp14 = sp7C;
                    sp18 = sp80;
                    fn_800D214C(&sp14, 0);
                    temp_r28_3 = phi_r28_3 + 1;
                    phi_r28_3 = temp_r28_3;
                } while (temp_r28_3 < 3);
            }
        }
    }
}
