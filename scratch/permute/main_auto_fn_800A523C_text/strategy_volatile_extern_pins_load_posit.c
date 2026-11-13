#include "types.h"

extern f32 lbl_80385AA8;
extern s32 lbl_80386028;
extern u8 lbl_8038602C;
extern const f32 lbl_80388C20;
extern f32 lbl_80388C38;
extern const f32 lbl_80388C40;
extern f32 lbl_80388C44;
extern const f32 lbl_80388C48;
extern f32 lbl_80388DD0;
extern const f32 lbl_80388DD4;
extern const f32 lbl_80388DE0;
extern const f32 lbl_80388DE4;
extern volatile f32 lbl_80388DE8;
extern f32 lbl_80388DEC;
extern const f64 lbl_80388DF0;
extern const f64 lbl_80388DF8;
extern f32 lbl_80388E00;
extern const f32 lbl_80388E04;
extern const f32 lbl_80388E08;
extern const f32 lbl_80388E10;
extern f32 lbl_80388E14;
extern f32 lbl_80388E18;

void fn_800A523C(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    u8 sp_frame[1056] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp4C (*(f32 *)(sp_frame + 0x2C))
#define arg_sp50 (*(f32 *)(sp_frame + 0x30))
#define arg_sp54 (*(f32 *)(sp_frame + 0x34))
#define arg_sp58 (*(f32 *)(sp_frame + 0x38))
#define arg_sp5C (*(f32 *)(sp_frame + 0x3C))
#define arg_sp60 (*(M2C_UNK *)(sp_frame + 0x40))
#define arg_sp68 (*(f32 *)(sp_frame + 0x48))
#define arg_sp70 (*(M2C_UNK *)(sp_frame + 0x50))
#define arg_sp78 (*(f32 *)(sp_frame + 0x58))
#define arg_sp80 (*(M2C_UNK *)(sp_frame + 0x60))
#define arg_sp88 (*(f32 *)(sp_frame + 0x68))
#define arg_sp90 (*(f32 *)(sp_frame + 0x70))
#define arg_sp94 (*(f32 *)(sp_frame + 0x74))
#define arg_sp98 (*(f32 *)(sp_frame + 0x78))
#define arg_sp9C (*(f32 *)(sp_frame + 0x7C))
#define arg_spA0 (*(f32 *)(sp_frame + 0x80))
#define arg_spA4 (*(f32 *)(sp_frame + 0x84))
#define arg_spA8 (*(f32 *)(sp_frame + 0x88))
#define arg_spAC (*(f32 *)(sp_frame + 0x8C))
#define arg_spB0 (*(M2C_UNK *)(sp_frame + 0x90))
#define arg_spE0 (*(f32 *)(sp_frame + 0xC0))
#define arg_spE4 (*(f32 *)(sp_frame + 0xC4))
#define arg_spE8 (*(f32 *)(sp_frame + 0xC8))
#define arg_spF0 (*(f32 *)(sp_frame + 0xD0))
#define arg_spF4 (*(f32 *)(sp_frame + 0xD4))
#define arg_spF8 (*(f32 *)(sp_frame + 0xD8))
#define arg_sp100 (*(f32 *)(sp_frame + 0xE0))
#define arg_sp104 (*(f32 *)(sp_frame + 0xE4))
#define arg_sp108 (*(f32 *)(sp_frame + 0xE8))
#define arg_sp10C (*(f32 *)(sp_frame + 0xEC))
#define arg_sp110 (*(f32 *)(sp_frame + 0xF0))
#define arg_sp114 (*(f32 *)(sp_frame + 0xF4))
#define arg_sp118 (*(s32 *)(sp_frame + 0xF8))
#define arg_sp11C (*(s32 *)(sp_frame + 0xFC))
#define arg_sp120 (*(f32 *)(sp_frame + 0x100))
#define arg_sp124 (*(f32 *)(sp_frame + 0x104))
#define arg_sp128 (*(f32 *)(sp_frame + 0x108))
#define arg_sp12C (*(f32 *)(sp_frame + 0x10C))
#define arg_sp130 (*(s32 *)(sp_frame + 0x110))
#define arg_sp134 (*(s32 *)(sp_frame + 0x114))
#define arg_sp140 (*(f32 *)(sp_frame + 0x120))
#define arg_sp144 (*(f32 *)(sp_frame + 0x124))
#define arg_sp170 (*(f32 *)(sp_frame + 0x150))
#define arg_sp174 (*(f32 *)(sp_frame + 0x154))
#define arg_sp320 (*(f32 *)(sp_frame + 0x300))
#define arg_sp324 (*(f32 *)(sp_frame + 0x304))
#define arg_sp350 (*(f32 *)(sp_frame + 0x330))
#define arg_sp354 (*(f32 *)(sp_frame + 0x334))

    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f13;
    f32 temp_f18;
    f32 temp_f18_2;
    f32 temp_f19;
    f32 temp_f19_2;
    f32 temp_f19_3;
    f32 temp_f1_7;
    f32 temp_f1_8;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f21;
    f32 temp_f22;
    f32 temp_f24;
    f32 temp_f25;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f5;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f9;
    f64 temp_f1;
    f64 temp_f1_10;
    f64 temp_f1_11;
    f64 temp_f1_12;
    f64 temp_f1_2;
    f64 temp_f1_3;
    f64 temp_f1_4;
    f64 temp_f1_5;
    f64 temp_f1_6;
    f64 temp_f1_9;
    s32 temp_ctr;
    s32 temp_r30_2;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 temp_r3_5;
    s32 temp_r8;
    u32 temp_r30;
    u32 temp_ret;
    u32 temp_ret_2;
    u8 *temp_r6;
    f32 phi_f19;
    f32 phi_f21;
    f32 *phi_r7;
    s32 phi_r3;
    s32 phi_r8;
    f32 phi_f13;
    s32 phi_ctr;
    s32 phi_r0;
    f32 phi_f4;
    s32 phi_r0_2;
    f32 phi_f7;
    s32 phi_r0_3;
    f32 phi_f4_2;
    u32 phi_r3_2;
    f32 phi_f1;
    f32 phi_f2;
    f32 phi_f3;

    __typeof__(fn_8015EB54((u32) &arg_spA0, (u32) &arg_spA0, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0))) __m2c_bw1;
    __typeof__((s32) temp_f3_2) __m2c_bw2;
    if ((s8) lbl_8038602C == 0) {
        lbl_80386028 = 0;
        lbl_8038602C = 1;
    }
    arg_spA0 = lbl_80388C38;
    arg_spA4 = lbl_80388C38;
    arg_spA8 = lbl_80388C38;
    arg_sp90 = M2C_FIELD(arg0, f32 *, 0x174);
    arg_sp94 = lbl_80388C38;
    arg_sp98 = lbl_80388C38;
    fn_8015CD34();
    fn_8015D214(arg0 + 0x130);
    fn_8015CD34();
    fn_8015CDF8();
    fn_8015E974(&arg_sp80, &arg_spA0);
    if (arg_sp88 > lbl_80388DD0) {
        fn_8015CD98();
        fn_8015CD98();
        return;
    }
    fn_8015E974(&arg_sp70, &arg_sp90);
    if (arg_sp78 > lbl_80388DD0) {
        fn_8015CD98();
        fn_8015CD98();
        return;
    }
    if (arg_sp88 > lbl_80388DD0) {
        temp_f19 = (arg_sp88 - lbl_80388DD0) / (arg_sp88 - arg_sp78);
        arg_spA0 += temp_f19 * (arg_sp90 - arg_spA0);
        fn_8015E974(&arg_sp80, &arg_spA0);
        phi_f19 = temp_f19;
    } else {
        phi_f19 = lbl_80388C38;
    }
    if (arg_sp78 > lbl_80388DD0) {
        temp_f21 = (arg_sp88 - lbl_80388DD0) / (arg_sp88 - arg_sp78);
        arg_sp90 = (temp_f21 * (arg_sp90 - arg_spA0)) + arg_spA0;
        fn_8015E974(&arg_sp70, &arg_sp90);
        phi_f21 = temp_f21;
    } else {
        phi_f21 = arg_sp90 / M2C_FIELD(arg0, f32 *, 0xD0);
    }
    fn_8015D1C4();
    fn_8015CE2C();
    arg_sp34 = lbl_80388C38;
    arg_sp38 = lbl_80388C38;
    arg_sp30 = farg0 * (((M2C_FIELD(arg0, f32 *, 0x178) - lbl_80388C44) * phi_f19) + lbl_80388C44);
    fn_8015E974(&arg_sp30, &arg_sp30);
    arg_sp24 = lbl_80388C38;
    arg_sp28 = lbl_80388C38;
    arg_sp20 = farg0 * (((M2C_FIELD(arg0, f32 *, 0x178) - lbl_80388C44) * phi_f21) + lbl_80388C44);
    fn_8015E974(&arg_sp20, &arg_sp20);
    temp_f20 = arg_sp30 / arg_sp88;
    temp_f19_2 = arg_sp20 / arg_sp78;
    temp_f31 = (lbl_80388DD4 * phi_f21) + lbl_80388C48;
    fn_8015CD98();
    fn_8015E8A8(&arg_sp60, &arg_sp70, &arg_sp80);
    temp_ret = fn_8015E904(&arg_sp60, &arg_sp60);
    fn_801FFD40(temp_ret, (s32) (u32) (u64) temp_ret, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    temp_f29 = (f32) ((s32)0);
    __m2c_bw1 = (fn_8015EB54((u32) &arg_spA0, (u32) &arg_spA0, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
    fn_8015EB54((u32) &arg_sp90, (u32) &arg_sp90, (*( f32 *)(void *)&__m2c_bw1), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    temp_r30 = fn_8015F1BC(arg_sp94 - arg_spA4, arg_sp90 - arg_spA0, arg_sp94);
    temp_r3 = temp_r30 + 0x4000;
    arg_sp58 = arg_spA8;
    arg_sp48 = arg_sp98;
    arg_sp50 = arg_spA0;
    arg_sp54 = arg_spA4;
    arg_sp5C = arg_spAC;
    arg_sp58 = -arg_sp88;
    arg_sp40 = arg_sp90;
    arg_sp44 = arg_sp94;
    arg_sp4C = arg_sp9C;
    arg_sp48 = -arg_sp78;
    temp_f28 = (temp_f20 * fn_8015EFD0(temp_r3)) + arg_sp50;
    temp_f27 = (temp_f20 * fn_8015F068(temp_r30 + 0x4000)) + arg_sp54;
    temp_f25 = (temp_f20 * fn_8015EFD0(temp_r30 + 0xC000)) + arg_sp50;
    temp_f24 = (temp_f20 * fn_8015F068(temp_r30 + 0xC000)) + arg_sp54;
    temp_f18 = (temp_f19_2 * fn_8015EFD0(temp_r30 + 0x4000)) + arg_sp40;
    temp_f22 = (temp_f19_2 * fn_8015F068(temp_r30 + 0x4000)) + arg_sp44;
    temp_f20_2 = (temp_f19_2 * fn_8015EFD0(temp_r30 + 0xC000)) + arg_sp40;
    temp_f7 = arg_sp48 - arg_sp58;
    temp_f9 = ((temp_f19_2 * fn_8015F068(temp_r30 + 0xC000)) + arg_sp44) - temp_f24;
    phi_r7 = &arg_sp140;
    phi_r3 = 0x30;
    phi_r8 = 0;
    phi_ctr = 6;
    do {
        temp_r6 = (unsigned char *) (&arg_sp140 + (phi_r3 + 0x10));
        M2C_FIELD(phi_r7, f32 *, 0x40) = (f32) M2C_FIELD(arg0, f32 *, 0x190);
        M2C_FIELD(phi_r7, f32 *, 0x44) = (f32) M2C_FIELD(arg0, f32 *, 0x194);
        M2C_FIELD(phi_r7, f32 *, 0x48) = (f32) M2C_FIELD(arg0, f32 *, 0x198);
        M2C_FIELD(phi_r7, f32 *, 0x4C) = (f32) M2C_FIELD(arg0, f32 *, 0x19C);
        M2C_FIELD(phi_r7, f32 *, 0x10) = (f32) M2C_FIELD(temp_r6, f32 *, 0);
        M2C_FIELD(phi_r7, f32 *, 0x14) = (f32) M2C_FIELD(temp_r6, f32 *, 4);
        temp_f13 = (lbl_80388C44 - temp_f29) * (lbl_80388C48 + (((temp_f31 - lbl_80388C48) * (f32) (phi_r8 + 1)) / lbl_80388DE0));
        M2C_FIELD(phi_r7, f32 *, 0x18) = (f32) M2C_FIELD(temp_r6, f32 *, 8);
        M2C_FIELD(phi_r7, f32 *, 0x1C) = (f32) M2C_FIELD(temp_r6, f32 *, 0xC);
        phi_f13 = temp_f13;
        if (temp_f13 < lbl_80388C38) {
            phi_f13 = lbl_80388C38;
        } else if (temp_f13 > lbl_80388C44) {
            phi_f13 = lbl_80388C44;
        }
        M2C_FIELD(phi_r7, f32 *, 0x4C) = phi_f13;
        temp_r8 = phi_r8 + 1;
        M2C_FIELD(phi_r7, f32 *, 0x1C) = phi_f13;
        temp_f18_2 = (f32) phi_r8 / lbl_80388DE0;
        M2C_FIELD(phi_r7, f32 *, 0) = (temp_f18_2 * (temp_f18 - temp_f28)) + temp_f28;
        M2C_FIELD(phi_r7, f32 *, 4) = (f32) ((temp_f18_2 * (temp_f22 - temp_f27)) + temp_f27);
        M2C_FIELD(phi_r7, f32 *, 8) = (f32) ((temp_f18_2 * temp_f7) + arg_sp58);
        M2C_FIELD(phi_r7, f32 *, 0x20) = (f32) lbl_80388DE4;
        M2C_FIELD(phi_r7, f32 *, 0x24) = (f32) lbl_80388C38;
        M2C_FIELD(phi_r7, f32 *, 0x30) = (f32) ((temp_f18_2 * (temp_f20_2 - temp_f25)) + temp_f25);
        M2C_FIELD(phi_r7, f32 *, 0x34) = (f32) ((temp_f18_2 * temp_f9) + temp_f24);
        M2C_FIELD(phi_r7, f32 *, 0x38) = (f32) ((temp_f18_2 * temp_f7) + arg_sp58);
        M2C_FIELD(phi_r7, f32 *, 0x50) = (f32) lbl_80388DE4;
        M2C_FIELD(phi_r7, f32 *, 0x54) = (f32) lbl_80388DE8;
        temp_ctr = phi_ctr - 1;
        phi_r7 += 0x60;
        phi_r3 += 0x60;
        phi_r8 = temp_r8;
        phi_ctr = temp_ctr;
    } while (temp_ctr != 0);
    fn_80171A34((u32) &arg_sp140, temp_r8 * 2, 0x1000126EU, 0x02000114U);
    arg_sp120 = M2C_FIELD(arg0, f32 *, 0x190);
    arg_sp124 = M2C_FIELD(arg0, f32 *, 0x194);
    temp_f0 = lbl_80388C40 * farg0 * lbl_80388DEC;
    arg_sp128 = M2C_FIELD(arg0, f32 *, 0x198);
    arg_sp12C = M2C_FIELD(arg0, f32 *, 0x19C);
    arg_sp104 = lbl_80388C38;
    arg_sp100 = lbl_80388C38;
    arg_sp108 = lbl_80388DE8;
    arg_sp10C = lbl_80388DE8;
    arg_sp118 = 0;
    arg_sp11C = 4;
    arg_sp130 = 0x02000114;
    arg_sp134 = 0x1000126E;
    arg_spF0 = lbl_80388C38;
    arg_spF4 = lbl_80388C38;
    arg_spF8 = lbl_80388C38;
    arg_sp114 = temp_f0;
    arg_sp110 = temp_f0;
    fn_8015CD34();
    fn_8015D214(arg0 + 0xF0);
    fn_80170E18(&arg_spF0);
    fn_8015CD98();
    ((s32)0);
    if (arg_sp68 == lbl_80388C38) {
        temp_f2 = arg_sp170 - arg_sp140;
        temp_f0_2 = arg_sp174 - arg_sp144;
        arg_spF0 = arg_sp50;
        arg_spF4 = arg_sp54;
        temp_f4 = (temp_f2 * temp_f2) + (temp_f0_2 * temp_f0_2);
        arg_spF8 = arg_sp58;
        phi_f4 = temp_f4;
        if (temp_f4 > lbl_80388C38) {
            temp_f1 = __frsqrte(temp_f4);
            temp_f1_2 = lbl_80388DF0 * temp_f1 * -(((f64) temp_f4 * (temp_f1 * temp_f1)) - lbl_80388DF8);
            temp_f1_3 = lbl_80388DF0 * temp_f1_2 * -(((f64) temp_f4 * (temp_f1_2 * temp_f1_2)) - lbl_80388DF8);
            phi_f4 = (f32) ((f64) temp_f4 * (lbl_80388DF0 * temp_f1_3 * -(((f64) temp_f4 * (temp_f1_3 * temp_f1_3)) - lbl_80388DF8)));
        } else if (temp_f4 < lbl_80388C38) {
            phi_f4 = lbl_80385AA8;
        } else {
            arg_sp18 = temp_f4;
            temp_r3_2 = (*( s32 *)(void *)&(arg_sp18)) & 0x7F800000;
            switch (temp_r3_2) {                    /* switch 1; irregular */
            case 0x7F800000:                        /* switch 1 */
                if ((*( s32 *)(void *)&(arg_sp18)) & 0x7FFFFF) {
                    phi_r0 = 1;
                } else {
                    phi_r0 = 2;
                }
                break;
            case 0x0:                               /* switch 1 */
                if ((*( s32 *)(void *)&(arg_sp18)) & 0x7FFFFF) {
                    phi_r0 = 5;
                } else {
                    phi_r0 = 3;
                }
                break;
            default:                                /* switch 1 */
                phi_r0 = 4;
                break;
            }
            if (phi_r0 == 1) {
                phi_f4 = lbl_80385AA8;
            }
        }
        arg_sp12C = temp_f29;
        temp_f0_3 = lbl_80388C20 * temp_f29 * phi_f4 * lbl_80388DEC;
        arg_sp114 = temp_f0_3;
        arg_sp110 = temp_f0_3;
        fn_8016F89C((u32) &arg_spF0);
    }
    ((s32)0);
    if (arg_sp68 == lbl_80388C38) {
        ((s32)0);
        if (arg_sp88 == lbl_80388E00) {
            temp_f2_2 = arg_sp350 - arg_sp320;
            temp_f3 = arg_sp354 - arg_sp324;
            temp_f7_2 = (temp_f2_2 * temp_f2_2) + (temp_f3 * temp_f3);
            arg_spF0 = (lbl_80388E04 * (arg_sp40 - arg_sp50)) + arg_sp50;
            arg_spF4 = (lbl_80388E04 * (arg_sp44 - arg_sp54)) + arg_sp54;
            arg_spF8 = (lbl_80388E04 * (arg_sp48 - arg_sp58)) + arg_sp58;
            phi_f7 = temp_f7_2;
            if (temp_f7_2 > lbl_80388C38) {
                temp_f1_4 = __frsqrte(temp_f7_2);
                temp_f1_5 = lbl_80388DF0 * temp_f1_4 * -(((f64) temp_f7_2 * (temp_f1_4 * temp_f1_4)) - lbl_80388DF8);
                temp_f1_6 = lbl_80388DF0 * temp_f1_5 * -(((f64) temp_f7_2 * (temp_f1_5 * temp_f1_5)) - lbl_80388DF8);
                phi_f7 = (f32) ((f64) temp_f7_2 * (lbl_80388DF0 * temp_f1_6 * -(((f64) temp_f7_2 * (temp_f1_6 * temp_f1_6)) - lbl_80388DF8)));
            } else if (temp_f7_2 < lbl_80388C38) {
                phi_f7 = lbl_80385AA8;
            } else {
                arg_sp14 = temp_f7_2;
                temp_r3_3 = (*( s32 *)(void *)&(arg_sp14)) & 0x7F800000;
                switch (temp_r3_3) {                /* switch 2; irregular */
                case 0x7F800000:                    /* switch 2 */
                    if ((*( s32 *)(void *)&(arg_sp14)) & 0x7FFFFF) {
                        phi_r0_2 = 1;
                    } else {
                        phi_r0_2 = 2;
                    }
                    break;
                case 0x0:                           /* switch 2 */
                    if ((*( s32 *)(void *)&(arg_sp14)) & 0x7FFFFF) {
                        phi_r0_2 = 5;
                    } else {
                        phi_r0_2 = 3;
                    }
                    break;
                default:                            /* switch 2 */
                    phi_r0_2 = 4;
                    break;
                }
                if (phi_r0_2 == 1) {
                    phi_f7 = lbl_80385AA8;
                }
            }
            temp_f1_7 = lbl_80388E04 * (phi_f7 * lbl_80388DEC);
            arg_sp114 = temp_f1_7;
            arg_sp110 = temp_f1_7;
            arg_sp12C = ((lbl_80388E08 + arg_sp88) / lbl_80388E08) * temp_f29;
            fn_8016F89C((u32) &arg_spF0);
        }
    }
    if ((u32) M2C_FIELD(arg0, u32 *, 0xC4) != 0U) {
        fn_8015D214(arg0 + 0x40);
        fn_8015D840(((s32)0), ((s32)0), ((s32)0));
        fn_8015D25C(&arg_spB0);
        fn_8015D1C4();
        fn_8015D840(((s32)0), ((s32)0), ((s32)0));
        fn_801FFCA0(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        temp_f2_3 = M2C_FIELD(arg0, f32 *, 0x1A8);
        temp_f5 = M2C_FIELD(arg0, f32 *, 0x1B0);
        temp_f2_4 = temp_f2_3 * temp_f2_3;
        temp_f1_8 = temp_f5 * temp_f5;
        temp_f3_2 = (lbl_80388E10 * (f32) ((s32)0)) / lbl_80388E14;
        temp_f4_2 = temp_f2_4 + temp_f1_8;
        temp_r30_2 = (s32) temp_f3_2;
        phi_f4_2 = temp_f4_2;
        phi_f1 = temp_f1_8;
        phi_f2 = temp_f2_4;
        __m2c_bw2 = ((s32) temp_f3_2);
        phi_f3 = (*( f32 *)(void *)&__m2c_bw2);
        if (temp_f4_2 > lbl_80388C38) {
            temp_f1_9 = __frsqrte(temp_f4_2);
            temp_f1_10 = lbl_80388DF0 * temp_f1_9 * -(((f64) temp_f4_2 * (temp_f1_9 * temp_f1_9)) - lbl_80388DF8);
            temp_f1_11 = lbl_80388DF0 * temp_f1_10 * -(((f64) temp_f4_2 * (temp_f1_10 * temp_f1_10)) - lbl_80388DF8);
            temp_f1_12 = lbl_80388DF0 * temp_f1_11;
            phi_f4_2 = (f32) ((f64) temp_f4_2 * (temp_f1_12 * -(((f64) temp_f4_2 * (temp_f1_11 * temp_f1_11)) - lbl_80388DF8)));
            phi_f1 = (f32) temp_f1_12;
            phi_f2 = (f32) lbl_80388DF8;
            phi_f3 = (f32) lbl_80388DF0;
        } else if (temp_f4_2 < lbl_80388C38) {
            phi_f4_2 = lbl_80385AA8;
        } else {
            arg_sp10 = temp_f4_2;
            temp_r3_4 = (*( s32 *)(void *)&(arg_sp10)) & 0x7F800000;
            switch (temp_r3_4) {                    /* switch 3; irregular */
            case 0x7F800000:                        /* switch 3 */
                if ((*( s32 *)(void *)&(arg_sp10)) & 0x7FFFFF) {
                    phi_r0_3 = 1;
                } else {
                    phi_r0_3 = 2;
                }
                break;
            case 0x0:                               /* switch 3 */
                if ((*( s32 *)(void *)&(arg_sp10)) & 0x7FFFFF) {
                    phi_r0_3 = 5;
                } else {
                    phi_r0_3 = 3;
                }
                break;
            default:                                /* switch 3 */
                phi_r0_3 = 4;
                break;
            }
            if (phi_r0_3 == 1) {
                phi_f4_2 = lbl_80385AA8;
            }
        }
        if (lbl_80388C38 == phi_f4_2) {
            phi_r3_2 = 0U;
        } else {
            temp_f19_3 = M2C_FIELD(arg0, f32 *, 0x1A8) / phi_f4_2;
            fn_801FFC80(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            temp_f3_3 = (f32) ((s32)0);
            temp_f2_5 = lbl_80388E10 * temp_f3_3;
            temp_r3_5 = (s32) (temp_f2_5 / lbl_80388E14);
            phi_r3_2 = (u32) temp_r3_5;
            phi_f1 = lbl_80388E14;
            phi_f2 = temp_f2_5;
            phi_f3 = temp_f3_3;
            if (temp_f19_3 < lbl_80388C38) {
                phi_r3_2 = 0x10000 - temp_r3_5;
            }
        }
        temp_ret_2 = fn_8015D484(phi_r3_2, ((s32)0), ((s32)0), phi_f1, phi_f2, phi_f3, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        fn_8015D2A4((u32) temp_r30_2, (u32) (u64) temp_ret_2, ((s32)0), (*( f32 *)(void *)&(temp_ret_2)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        arg_spF0 = lbl_80388C38;
        arg_spF4 = lbl_80388C38;
        arg_spF8 = lbl_80388C38;
        arg_sp12C = lbl_80388E18;
        arg_sp130 = 0x02000114;
        temp_f0_4 = lbl_80388C40 * (farg0 * M2C_FIELD(arg0, f32 *, 0x178)) * lbl_80388DEC;
        arg_sp114 = temp_f0_4;
        arg_sp110 = temp_f0_4;
        fn_80170E18(&arg_spF0);
    }
    fn_8015CD98();
}
