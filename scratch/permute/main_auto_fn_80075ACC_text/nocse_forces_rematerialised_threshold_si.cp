#include "types.h"



extern "C" M2C_UNK fabs(f32);

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80015A30(void *);
extern "C" M2C_UNK fn_8015D214(M2C_UNK);
extern "C" M2C_UNK fn_80172958(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801775E4();
extern "C" M2C_UNK fn_80177604();

__declspec(section ".data") extern M2C_UNK lbl_8022BAD0;
__declspec(section ".data") extern M2C_UNK lbl_802BD1D0;
extern "C" void *lbl_80385190;
extern "C" const f32 lbl_803880F0;
extern "C" const f64 lbl_80388100;
extern "C" const f32 lbl_80388108;
extern "C" const f32 lbl_8038810C;
extern "C" f32 lbl_80388110;
extern "C" const f32 lbl_80388124;
extern "C" const f32 lbl_8038812C;
extern "C" const f32 lbl_8038813C;
extern "C" const f32 lbl_80388140;
extern "C" f32 lbl_80388148;
extern "C" f32 lbl_8038814C;

extern "C" void fn_80075ACC(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    u8 sp_frame[24784] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp50 (*(M2C_UNK *)(sp_frame + 0x30))
#define arg_sp6070 (*(s32 *)(sp_frame + 0x6050))

    f32 temp_f0;
    u8 *phi_r22;
    f32 temp_f10;
    f32 temp_f10_2;
    f32 temp_f11;
    s32 phi_r28;
    f32 temp_f12;
    f32 temp_f12_2;
    f32 temp_f13;
    f32 temp_f13_2;
    f32 temp_f1;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f5_2;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f5;
    f32 temp_f2;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_f8_3;
    f32 temp_f9;
    s32 temp_ctr;
    s32 temp_ctr_2;
    s32 temp_r14;
    s32 temp_r15;
    s32 temp_r16;
    s32 temp_r17;
    s32 temp_r17_2;
    s32 temp_r18;
    s32 temp_r19;
    s32 temp_r20;
    s32 temp_r29;
    s32 temp_r30;
    s32 temp_r31;
    s32 temp_r3_2;
    u8 *temp_r19_2;
    u8 *temp_r19_3;
    u8 *temp_r27;
    u8 *temp_r28;
    u8 *temp_r3;
    u8 *temp_r4;
    u8 *temp_r5;
    u8 *temp_r6;
    u8 *temp_r6_2;
    f32 phi_f26;
    s32 phi_r18;
    s32 phi_r17;
    f64 phi_f1;
    f32 phi_f0;
    s32 phi_r19;
    f32 phi_f0_2;
    s32 phi_r19_2;
    s32 phi_r29;
    f32 temp_f11_2;
    s8 phi_r0;
    s32 phi_r12;
    f64 phi_f4;
    f32 phi_f5;
    s32 phi_r3;
    u8 *phi_r7;
    f32 phi_f3;
    u8 *phi_r8;
    s32 phi_ctr;
    u8 *phi_r10;
    u8 *phi_r11;
    u8 *phi_r12_2;
    s32 phi_r18_2;
    u8 *phi_r8_2;
    s32 phi_r17_2;
    u8 *phi_r9;
    s32 phi_ctr_2;
    u8 *phi_r23;
    s32 phi_r30;
    f32 phi_f6;
    u8 *phi_r10_2;
    f32 phi_f5_2;
    u8 *phi_r11_2;
    f32 temp_f0_2;
    u8 *phi_r21;
    u8 *phi_r20;
    u8 *phi_r19_3;
    s32 phi_r30_2;
    u8 *phi_r19_4;

    temp_r27 = (u8 *)&lbl_802BD1D0 + 0x260;
    ((s32)0);
    *((s32 *) &phi_f26) = farg0;
    if ((farg0 == lbl_80388108) || (farg0 > lbl_80388148)) {
        phi_f26 = lbl_80388148;
    }
    temp_f8 = M2C_FIELD(temp_r27, f32 *, 8);
    temp_f9 = M2C_FIELD(temp_r27, f32 *, 0xC);
    temp_r17 = (s32) ((temp_f8 * ((lbl_8038810C * M2C_FIELD(&lbl_802BD1D0, f32 *, 0x260)) + M2C_FIELD(lbl_80385190, f32 *, 0))) + lbl_80388124) + 0xFFF0BDC1;
    temp_r15 = (s32) (lbl_8038812C * (phi_f26 * temp_f8));
    temp_r16 = (s32) (lbl_8038812C * (phi_f26 * temp_f9));
    temp_r20 = (s32) ((temp_f9 * ((lbl_8038810C * M2C_FIELD(temp_r27, f32 *, 4)) + M2C_FIELD(lbl_80385190, f32 *, 8))) + lbl_80388124) + 0xFFF0BDC1;
    fn_80015A30(&arg_sp10);
    temp_f28 = M2C_FIELD(temp_r27, f32 *, 0x10) * __fres(phi_f26);
    fn_8015D214((s32) &arg_sp10);
    temp_r29 = temp_r20 - temp_r16;
    temp_r14 = temp_r17 - temp_r15;
    temp_f30 = lbl_80388108;
    arg_sp6070 = temp_r20 + temp_r16;
    temp_r28 = (u8 *)&lbl_802BD1D0 + 0x24F0;
    temp_r31 = temp_r17 + temp_r15;
    phi_r18 = temp_r29;
    phi_r19 = 0;
    phi_r19_2 = 0;
    phi_r29 = temp_r29;
loop_31:
    if (phi_r18 <= arg_sp6070) {
        phi_r17 = temp_r14;
loop_29:
        if (temp_r31 >= phi_r17) {
            temp_f3 = M2C_FIELD(temp_r27, f32 *, 0x14);
            temp_f12 = temp_f3 - M2C_FIELD(lbl_80385190, f32 *, 0x54);
            temp_f2 = M2C_FIELD(&lbl_802BD1D0, f32 *, 0x260) * (f32) phi_r17;
            temp_f13 = temp_f2 - M2C_FIELD(lbl_80385190, f32 *, 0x50);
            temp_f1 = M2C_FIELD(temp_r27, f32 *, 0x10);
            temp_f4 = M2C_FIELD(temp_r27, f32 *, 4) * (f32) phi_r18;
            temp_f11 = temp_f4 - M2C_FIELD(lbl_80385190, f32 *, 0x58);
            temp_f0 = (temp_f11 * temp_f11) + ((temp_f13 * temp_f13) + (temp_f12 * temp_f12));
            ((s32)0);
            if (temp_f0 == (phi_f26 * phi_f26)) {
                temp_f10 = (temp_f11 * M2C_FIELD(lbl_80385190, f32 *, 0x4C)) + ((temp_f13 * M2C_FIELD(lbl_80385190, f32 *, 0x44)) + (temp_f12 * M2C_FIELD(lbl_80385190, f32 *, 0x48)));
                ((s32)0);
                if (temp_f10 == temp_f1) {
                    temp_f7 = M2C_FIELD(lbl_80385190, f32 *, 0x98);
                    temp_f8_2 = -temp_f10 * M2C_FIELD(lbl_80385190, f32 *, 0x94);
                    ((s32)0);
                    if (((f32) ((f64) temp_f7 * fabs((temp_f11 * M2C_FIELD(lbl_80385190, f32 *, 0x34)) + ((temp_f13 * M2C_FIELD(lbl_80385190, f32 *, 0x2C)) + (temp_f12 * M2C_FIELD(lbl_80385190, f32 *, 0x30))))) == (temp_f1 + temp_f8_2)) && (((s32)0), (((f32) ((f64) temp_f7 * fabs((temp_f11 * M2C_FIELD(lbl_80385190, f32 *, 0x40)) + ((temp_f13 * M2C_FIELD(lbl_80385190, f32 *, 0x38)) + (temp_f12 * M2C_FIELD(lbl_80385190, f32 *, 0x3C))))) == ((M2C_FIELD(lbl_80385190, f32 *, 0x20) * temp_f8_2) + temp_f1)) != 0))) {
                        ((s32)0);
                        phi_f6 = lbl_80388108;
                        if (temp_f10 == lbl_80388108) {

                        } else {
                            if (lbl_80388108 == temp_f0) {
                                phi_f1 = lbl_80388100;
                            } else {
                                phi_f1 = (f64) temp_f0 * __frsqrte(temp_f0);
                            }
                            phi_f6 = (f32) (__fres(phi_f26) * phi_f1);
                        }
                    } else {
                        phi_f6 = lbl_803880F0;
                    }
                } else {
                    phi_f6 = lbl_803880F0;
                }
            } else {
                phi_f6 = lbl_803880F0;
            }
            ((s32)0);
            if ((phi_f6 == temp_f30) && (phi_f6 > (farg1 - temp_f28))) {
                if (phi_f6 < temp_f30) {
                    phi_f0_2 = temp_f30;
                } else {
                    temp_f0_2 = lbl_8038813C * (lbl_80388110 - phi_f6);
                    phi_f0 = temp_f0_2;
                    phi_f0_2 = temp_f0_2;
                    if (temp_f0_2 > lbl_80388110) {
                        phi_f0 = lbl_80388110;
                        phi_f0_2 = lbl_80388110;
                    }
                    if (phi_f0 < lbl_80388108) {
                        phi_f0_2 = lbl_80388108;
                    }
                }
                temp_r3 = (u8 *)&lbl_802BD1D0 + 0x24F0;
                temp_r5 = (unsigned char *) (&arg_sp50 + (phi_r19 * 0xC0));
                M2C_FIELD(temp_r5, f32 *, 0) = (f32) M2C_FIELD(&lbl_802BD1D0, f32 *, 0x24F0);
                temp_r4 = (u8 *)&lbl_802BD1D0 + 0x2664 + (phi_r19 * 8);
                M2C_FIELD(temp_r5, f32 *, 4) = (f32) M2C_FIELD(&lbl_802BD1D0, f32 *, 0x24F4);
                M2C_FIELD(temp_r5, f32 *, 8) = (f32) M2C_FIELD(&lbl_802BD1D0, f32 *, 0x24F8);
                M2C_FIELD(temp_r5, s32 *, 0xC) = (s32) M2C_FIELD(temp_r28, s32 *, 0xC);
                M2C_FIELD(temp_r5, s32 *, 0x10) = (s32) M2C_FIELD(temp_r28, s32 *, 0x10);
                M2C_FIELD(temp_r5, s32 *, 0x14) = (s32) M2C_FIELD(temp_r28, s32 *, 0x14);
                M2C_FIELD(temp_r5, s32 *, 0x18) = (s32) M2C_FIELD(temp_r28, s32 *, 0x18);
                M2C_FIELD(temp_r5, f32 *, 0x1C) = (f32) M2C_FIELD(temp_r28, f32 *, 0x1C);
                M2C_FIELD(temp_r5, f32 *, 0x20) = (f32) M2C_FIELD(temp_r28, f32 *, 0x20);
                M2C_FIELD(temp_r5, f32 *, 0x24) = (f32) M2C_FIELD(temp_r28, f32 *, 0x24);
                M2C_FIELD(temp_r5, s32 *, 0x28) = (s32) M2C_FIELD(temp_r28, s32 *, 0x28);
                M2C_FIELD(temp_r5, s32 *, 0x2C) = (s32) M2C_FIELD(temp_r28, s32 *, 0x2C);
                M2C_FIELD(temp_r4, s32 *, 0) = 4;
                M2C_FIELD(temp_r5, f32 *, 0) = (f32) (M2C_FIELD(temp_r5, f32 *, 0) + temp_f2);
                M2C_FIELD(temp_r5, f32 *, 4) = (f32) (M2C_FIELD(temp_r5, f32 *, 4) + temp_f3);
                M2C_FIELD(temp_r5, f32 *, 8) = (f32) (M2C_FIELD(temp_r5, f32 *, 8) + temp_f4);
                M2C_FIELD(temp_r5, f32 *, 0x1C) = phi_f0_2;
                M2C_FIELD(temp_r5, f32 *, 0x30) = (f32) M2C_FIELD(temp_r3, f32 *, 0x30);
                M2C_FIELD(temp_r5, f32 *, 0x34) = (f32) M2C_FIELD(temp_r3, f32 *, 0x34);
                M2C_FIELD(temp_r5, f32 *, 0x38) = (f32) M2C_FIELD(temp_r3, f32 *, 0x38);
                M2C_FIELD(temp_r5, s32 *, 0x3C) = (s32) M2C_FIELD(temp_r3, s32 *, 0x3C);
                M2C_FIELD(temp_r5, s32 *, 0x40) = (s32) M2C_FIELD(temp_r3, s32 *, 0x40);
                M2C_FIELD(temp_r5, s32 *, 0x44) = (s32) M2C_FIELD(temp_r3, s32 *, 0x44);
                M2C_FIELD(temp_r5, s32 *, 0x48) = (s32) M2C_FIELD(temp_r3, s32 *, 0x48);
                M2C_FIELD(temp_r5, f32 *, 0x4C) = (f32) M2C_FIELD(temp_r3, f32 *, 0x4C);
                M2C_FIELD(temp_r5, f32 *, 0x50) = (f32) M2C_FIELD(temp_r3, f32 *, 0x50);
                M2C_FIELD(temp_r5, f32 *, 0x54) = (f32) M2C_FIELD(temp_r3, f32 *, 0x54);
                M2C_FIELD(temp_r5, s32 *, 0x58) = (s32) M2C_FIELD(temp_r3, s32 *, 0x58);
                M2C_FIELD(temp_r5, s32 *, 0x5C) = (s32) M2C_FIELD(temp_r3, s32 *, 0x5C);
                M2C_FIELD(temp_r4, void **, 4) = temp_r5;
                M2C_FIELD(temp_r5, f32 *, 0x30) = (f32) (M2C_FIELD(temp_r5, f32 *, 0x30) + temp_f2);
                M2C_FIELD(temp_r5, f32 *, 0x34) = (f32) (M2C_FIELD(temp_r5, f32 *, 0x34) + temp_f3);
                M2C_FIELD(temp_r5, f32 *, 0x38) = (f32) (M2C_FIELD(temp_r5, f32 *, 0x38) + temp_f4);
                M2C_FIELD(temp_r5, f32 *, 0x4C) = phi_f0_2;
                M2C_FIELD(temp_r5, f32 *, 0x60) = (f32) M2C_FIELD(temp_r3, f32 *, 0x60);
                M2C_FIELD(temp_r5, f32 *, 0x64) = (f32) M2C_FIELD(temp_r3, f32 *, 0x64);
                M2C_FIELD(temp_r5, f32 *, 0x68) = (f32) M2C_FIELD(temp_r3, f32 *, 0x68);
                M2C_FIELD(temp_r5, s32 *, 0x6C) = (s32) M2C_FIELD(temp_r3, s32 *, 0x6C);
                M2C_FIELD(temp_r5, s32 *, 0x70) = (s32) M2C_FIELD(temp_r3, s32 *, 0x70);
                M2C_FIELD(temp_r5, s32 *, 0x74) = (s32) M2C_FIELD(temp_r3, s32 *, 0x74);
                M2C_FIELD(temp_r5, s32 *, 0x78) = (s32) M2C_FIELD(temp_r3, s32 *, 0x78);
                M2C_FIELD(temp_r5, f32 *, 0x7C) = (f32) M2C_FIELD(temp_r3, f32 *, 0x7C);
                temp_r19 = phi_r19 + 1;
                M2C_FIELD(temp_r5, f32 *, 0x80) = (f32) M2C_FIELD(temp_r3, f32 *, 0x80);
                M2C_FIELD(temp_r5, f32 *, 0x84) = (f32) M2C_FIELD(temp_r3, f32 *, 0x84);
                M2C_FIELD(temp_r5, s32 *, 0x88) = (s32) M2C_FIELD(temp_r3, s32 *, 0x88);
                M2C_FIELD(temp_r5, s32 *, 0x8C) = (s32) M2C_FIELD(temp_r3, s32 *, 0x8C);
                M2C_FIELD(temp_r5, f32 *, 0x60) = (f32) (M2C_FIELD(temp_r5, f32 *, 0x60) + temp_f2);
                M2C_FIELD(temp_r5, f32 *, 0x64) = (f32) (M2C_FIELD(temp_r5, f32 *, 0x64) + temp_f3);
                M2C_FIELD(temp_r5, f32 *, 0x68) = (f32) (M2C_FIELD(temp_r5, f32 *, 0x68) + temp_f4);
                M2C_FIELD(temp_r5, f32 *, 0x7C) = phi_f0_2;
                M2C_FIELD(temp_r5, f32 *, 0x90) = (f32) M2C_FIELD(temp_r3, f32 *, 0x90);
                M2C_FIELD(temp_r5, f32 *, 0x94) = (f32) M2C_FIELD(temp_r3, f32 *, 0x94);
                M2C_FIELD(temp_r5, f32 *, 0x98) = (f32) M2C_FIELD(temp_r3, f32 *, 0x98);
                M2C_FIELD(temp_r5, s32 *, 0x9C) = (s32) M2C_FIELD(temp_r3, s32 *, 0x9C);
                M2C_FIELD(temp_r5, s32 *, 0xA0) = (s32) M2C_FIELD(temp_r3, s32 *, 0xA0);
                M2C_FIELD(temp_r5, s32 *, 0xA4) = (s32) M2C_FIELD(temp_r3, s32 *, 0xA4);
                M2C_FIELD(temp_r5, s32 *, 0xA8) = (s32) M2C_FIELD(temp_r3, s32 *, 0xA8);
                M2C_FIELD(temp_r5, f32 *, 0xAC) = (f32) M2C_FIELD(temp_r3, f32 *, 0xAC);
                M2C_FIELD(temp_r5, f32 *, 0xB0) = (f32) M2C_FIELD(temp_r3, f32 *, 0xB0);
                M2C_FIELD(temp_r5, f32 *, 0xB4) = (f32) M2C_FIELD(temp_r3, f32 *, 0xB4);
                M2C_FIELD(temp_r5, s32 *, 0xB8) = (s32) M2C_FIELD(temp_r3, s32 *, 0xB8);
                M2C_FIELD(temp_r5, s32 *, 0xBC) = (s32) M2C_FIELD(temp_r3, s32 *, 0xBC);
                M2C_FIELD(temp_r5, f32 *, 0x90) = (f32) (M2C_FIELD(temp_r5, f32 *, 0x90) + temp_f2);
                M2C_FIELD(temp_r5, f32 *, 0x94) = (f32) (M2C_FIELD(temp_r5, f32 *, 0x94) + temp_f3);
                M2C_FIELD(temp_r5, f32 *, 0x98) = (f32) (M2C_FIELD(temp_r5, f32 *, 0x98) + temp_f4);
                M2C_FIELD(temp_r5, f32 *, 0xAC) = phi_f0_2;
                phi_r19 = temp_r19;
                phi_r19 = temp_r19;
                phi_r19_2 = temp_r19;
                keep the source, add -opt nocse so 0x80 is reloaded per chain {
                    fn_80172958( (M2C_UNK)((s32) ((u8 *)&lbl_802BD1D0 + 0x2664)) , temp_r19, M2C_FIELD(temp_r27, s32 *, 0x434), 0x01011954);
                    phi_r19 = 0;
                    phi_r19 = 0;
                    phi_r19_2 = 0;
                }
            }
            phi_r17 += 1;
            goto loop_29;
        }
        phi_r18 += 1;
        goto loop_31;
    }
    if (phi_r19_2 > 0) {
        fn_80172958( (M2C_UNK)((s32) ((u8 *)&lbl_802BD1D0 + 0x2664)) , phi_r19_2, M2C_FIELD(temp_r27, s32 *, 0x434), 0x01011954);
    }
    fn_80177604();
    fn_801775E4();
    temp_f30_2 = lbl_80388108;
    ((s32)0);
    if (farg1 != temp_f30_2) {
        temp_f29 = phi_f26 * farg1;
        temp_f27 = lbl_8038812C * (lbl_8038814C * M2C_FIELD(temp_r27, f32 *, 0x10)) * lbl_80388140;
loop_74:
        if (phi_r29 <= arg_sp6070) {
            phi_r28 = temp_r14;
loop_72:
            if (phi_r28 <= temp_r31) {
                phi_r3 = -1;
                phi_r10_2 = ((u8 *)&lbl_802BD1D0 + 0x2640) - 6;
                phi_r11_2 = ((u8 *)&lbl_802BD1D0 + 0x25B0) - 0x18;
                do {
                    phi_r12 = -1;
                    phi_r7 = phi_r10_2 - 1;
                    phi_r8 = phi_r11_2 - 4;
                    phi_ctr = 6;
loop_39:
                    temp_f11_2 = M2C_FIELD(temp_r27, f32 *, 0x14) - M2C_FIELD(lbl_80385190, f32 *, 0x54);
                    temp_r6 = (u8 *)&lbl_802BD1D0 + 0x6F0 + ((phi_r3 & 3) * 0x780) + ((phi_r12 & 3) * 0x1E0);
                    temp_f13_2 = ((M2C_FIELD(&lbl_802BD1D0, f32 *, 0x260) * (f32) (phi_r28 + (phi_r12 >> 2))) + M2C_FIELD(temp_r6, f32 *, 0)) - M2C_FIELD(lbl_80385190, f32 *, 0x50);
                    temp_f12_2 = ((M2C_FIELD(temp_r27, f32 *, 4) * (f32) (phi_r29 + (phi_r3 >> 2))) + M2C_FIELD(temp_r6, f32 *, 8)) - M2C_FIELD(lbl_80385190, f32 *, 0x58);
                    temp_f10_2 = (temp_f12_2 * temp_f12_2) + ((temp_f13_2 * temp_f13_2) + (temp_f11_2 * temp_f11_2));
                    ((s32)0);
                    if (temp_f10_2 == (temp_f29 * temp_f29)) {
                        temp_f8_3 = (temp_f12_2 * M2C_FIELD(lbl_80385190, f32 *, 0x4C)) + ((temp_f13_2 * M2C_FIELD(lbl_80385190, f32 *, 0x44)) + (temp_f11_2 * M2C_FIELD(lbl_80385190, f32 *, 0x48)));
                        if (lbl_80388108 == temp_f10_2) {
                            phi_f4 = lbl_80388100;
                        } else {
                            phi_f4 = (f64) temp_f10_2 * __frsqrte(temp_f10_2);
                        }
                        temp_f6 = (f32) (__fres(temp_f29) * phi_f4);
                        ((s32)0);
                        if (temp_f8_3 == temp_f27) {
                            temp_f5 = M2C_FIELD(lbl_80385190, f32 *, 0x98);
                            temp_f7_2 = -temp_f8_3 * M2C_FIELD(lbl_80385190, f32 *, 0x94);
                            ((s32)0);
                            if (((f32) ((f64) temp_f5 * fabs((temp_f12_2 * M2C_FIELD(lbl_80385190, f32 *, 0x34)) + ((temp_f13_2 * M2C_FIELD(lbl_80385190, f32 *, 0x2C)) + (temp_f11_2 * M2C_FIELD(lbl_80385190, f32 *, 0x30))))) == (temp_f27 + temp_f7_2)) && (((s32)0), (((f32) ((f64) temp_f5 * fabs((temp_f12_2 * M2C_FIELD(lbl_80385190, f32 *, 0x40)) + ((temp_f13_2 * M2C_FIELD(lbl_80385190, f32 *, 0x38)) + (temp_f11_2 * M2C_FIELD(lbl_80385190, f32 *, 0x3C))))) == ((M2C_FIELD(lbl_80385190, f32 *, 0x20) * temp_f7_2) + temp_f27)) != 0))) {
                                ((s32)0);
                                if (temp_f8_3 == lbl_80388108) {
                                    phi_r0 = 1;
                                } else {
                                    phi_r0 = 1;
                                }
                            } else {
                                phi_r0 = 0;
                            }
                        } else {
                            phi_r0 = 0;
                        }
                        phi_f5_2 = lbl_80388108;
                        if (temp_f6 < lbl_80388108) {

                        } else {
                            temp_f5_2 = lbl_8038813C * (lbl_80388110 - temp_f6);
                            phi_f5 = temp_f5_2;
                            phi_f5_2 = temp_f5_2;
                            if (temp_f5_2 > lbl_80388110) {
                                phi_f5 = lbl_80388110;
                                phi_f5_2 = lbl_80388110;
                            }
                            if (phi_f5 < lbl_80388108) {
                                phi_f5_2 = lbl_80388108;
                            }
                        }
                        phi_f3 = phi_f5_2;
                    } else {
                        phi_r0 = 0;
                        phi_f3 = lbl_80388108;
                    }
                    M2C_FIELD(phi_r7, s8 *, 7) = phi_r0;
                    M2C_FIELD(phi_r8, f32 *, 0x1C) = phi_f3;
                    temp_ctr = phi_ctr - 1;
                    phi_r12 += 1;
                    phi_r7 += 1;
                    phi_r8 += 4;
                    phi_ctr = temp_ctr;
                    if (temp_ctr != 0) {
                        goto loop_39;
                    }
                    temp_r3_2 = phi_r3 + 1;
                    phi_r3 = temp_r3_2;
                    phi_r10_2 += 6;
                    phi_r11_2 += 0x18;
                } while (temp_r3_2 < 5);
                arg_sp44 = temp_f30_2;
                arg_sp40 = M2C_FIELD(&lbl_802BD1D0, f32 *, 0x260) * (f32) phi_r28;
                arg_sp48 = M2C_FIELD(temp_r27, f32 *, 4) * (f32) phi_r29;
                fn_8015D214((s32) &arg_sp10);
                temp_r19_2 = (u8 *)&lbl_802BD1D0 + 0x2664;
                phi_r18_2 = 0;
                phi_r30 = 0;
                phi_r22 = (u8 *)&lbl_802BD1D0 + 0x2640;
                phi_r21 = (u8 *)&lbl_802BD1D0 + 0x25B0;
                phi_r20 = (u8 *)&lbl_802BD1D0 + 0x6F0;
                phi_r19_3 = temp_r19_2;
                phi_r30_2 = 0;
                phi_r19_4 = temp_r19_2;
                do {
                    phi_r10 = phi_r22;
                    phi_r11 = phi_r21;
                    phi_r12_2 = phi_r20;
                    phi_r17_2 = 0;
                    phi_r23 = phi_r19_3;
loop_63:
                    if ((s8) M2C_FIELD(phi_r10, u8 *, 7) != 0) {
                        temp_f4_2 = M2C_FIELD(phi_r11, f32 *, 0x1C);
                        M2C_FIELD(phi_r12_2, f32 *, 0x1C) = temp_f4_2;
                        temp_r6_2 = (u8 *)&lbl_802BD1D0 + 0x25B0;
                        phi_r8_2 = (u8 *)&lbl_8022BAD0 + 8;
                        phi_r9 = phi_r12_2 + 0x30;
                        phi_ctr_2 = 3;
                        do {
                            M2C_FIELD(phi_r9, f32 *, 0x1C) = (f32) (lbl_8038810C * (temp_f4_2 + *(temp_r6_2 + (((phi_r18_2 + M2C_FIELD(phi_r8_2, s32 *, 4) + 1) * 0x18) + ((phi_r17_2 + M2C_FIELD(phi_r8_2, s32 *, 0) + 1) * 4)))));
                            M2C_FIELD(phi_r9, f32 *, 0x4C) = (f32) (lbl_8038810C * (temp_f4_2 + *(temp_r6_2 + (((phi_r18_2 + M2C_FIELD(phi_r8_2, s32 *, 0xC) + 1) * 0x18) + ((phi_r17_2 + M2C_FIELD(phi_r8_2, s32 *, 8) + 1) * 4)))));
                            M2C_FIELD(phi_r9, f32 *, 0x7C) = (f32) (lbl_8038810C * (temp_f4_2 + *(temp_r6_2 + (((phi_r18_2 + M2C_FIELD(phi_r8_2, s32 *, 0x14) + 1) * 0x18) + ((phi_r17_2 + M2C_FIELD(phi_r8_2, s32 *, 0x10) + 1) * 4)))));
                            temp_ctr_2 = phi_ctr_2 - 1;
                            phi_r8_2 += 0x18;
                            phi_r9 += 0x90;
                            phi_ctr_2 = temp_ctr_2;
                        } while (temp_ctr_2 != 0);
                        temp_r19_3 = phi_r19_4 + 8;
                        M2C_FIELD(phi_r23, s32 *, 0) = 0xA;
                        temp_r30 = phi_r30_2 + 1;
                        M2C_FIELD(phi_r23, void **, 4) = phi_r12_2;
                        phi_r23 += 8;
                        phi_r30 = temp_r30;
                        phi_r30 = temp_r30;
                        phi_r30 = temp_r30;
                        phi_r19_3 = temp_r19_3;
                        phi_r30_2 = temp_r30;
                        phi_r30_2 = temp_r30;
                        phi_r19_4 = temp_r19_3;
                        phi_r19_4 = temp_r19_3;
                    }
                    temp_r17_2 = phi_r17_2 + 1;
                    phi_r10 += 1;
                    phi_r11 += 4;
                    phi_r12_2 += 0x1E0;
                    phi_r17_2 = temp_r17_2;
                    if (temp_r17_2 < 4) {
                        goto loop_63;
                    }
                    temp_r18 = phi_r18_2 + 1;
                    phi_r18_2 = temp_r18;
                    phi_r22 += 6;
                    phi_r21 += 0x18;
                    phi_r20 += 0x780;
                } while (temp_r18 < 4);
                if (phi_r30 > 0) {
                    fn_80172958( (M2C_UNK)((s32) ((u8 *)&lbl_802BD1D0 + 0x2664)) , phi_r30, M2C_FIELD(temp_r27, s32 *, 0x434), 0x01019854);
                }
                phi_r28 += 1;
                goto loop_72;
            }
            phi_r29 += 1;
            goto loop_74;
        }
        fn_80177604();
        fn_801775E4();
    }
}
