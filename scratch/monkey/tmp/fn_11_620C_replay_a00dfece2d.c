#include "types.h"

extern f32 fn_11_38D38();                      /* extern */
extern M2C_UNK fn_11_3B74C();                   /* extern */
extern s32 fn_11_3BD3C();                       /* extern */
extern M2C_UNK fn_11_3C7F8();                   /* extern */
extern s32 fn_11_3C89C();                             /* extern */
extern M2C_UNK fn_11_3C948(); /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_770;
__declspec(section ".data") extern f32 lbl_11_rodata_778;
__declspec(section ".data") extern f32 lbl_11_rodata_77C;
__declspec(section ".data") extern f32 lbl_11_rodata_780;
__declspec(section ".data") extern f32 lbl_11_rodata_784;
__declspec(section ".data") extern f32 lbl_11_rodata_788;
__declspec(section ".data") extern f32 lbl_11_rodata_78C;
__declspec(section ".data") extern f32 lbl_11_rodata_790;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

void fn_11_620C(u8 *arg0) {
    f32 sp2C;
    f32 sp28;
    f32 sp24;
    M2C_UNK sp18;
    f32 sp10;
    M2C_UNK spC;
    M2C_UNK sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    s32 temp_r0;
    s32 temp_ret;
    u16 temp_r29;
    u32 *temp_r4;
    u32 *temp_r4_2;
    void *temp_r4_3;
    s32 phi_r30;
    u32 *phi_r27;
    f32 phi_f31;
    u32 *phi_r28;
    u32 *phi_r4;
    u32 *phi_r4_2;
    f32 phi_f1;

    f32 __m2c_bw1;
    u8 *sp14;
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x34);
    if (temp_r0 != 2) {
        if (temp_r0 < 2) {
            if (temp_r0 != 0) {
                if (temp_r0 < 0) {

                } else {
                    if ((void *) M2C_FIELD(&lbl_802A2B60, void **, 0x188) == NULL) {
                        phi_r28 = NULL;
                    } else {
                        temp_r29 = M2C_FIELD(M2C_FIELD(&lbl_802A2B60, void **, 0x188), u16 *, 8);
                        phi_r30 = 0;
                        phi_r27 = M2C_FIELD(M2C_FIELD(&lbl_802A2B60, void **, 0x188), u32 **, 0x18);
                        phi_f31 = lbl_11_rodata_778;
                        phi_r28 = NULL;
loop_17:
                        if (phi_r30 < (s32) temp_r29) {
                            if (((u32) (M2C_FIELD(phi_r27, u32 *, 0) + 0x10000) != 0xFFFF) && (M2C_FIELD(phi_r27, u8 *, 5) & 8) && !(M2C_FIELD(phi_r27, f32 *, 0x84) < M2C_FIELD(arg0, f32 *, 0x84))) {
                                fn_8015E8A8(&sp18, phi_r27 + 0x80, arg0 + 0x80);
                                __m2c_bw1 = (fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                                temp_f1 = (*( f32 *)(void *)&__m2c_bw1);
                                if (phi_f31 > temp_f1) {
                                    phi_f31 = temp_f1;
                                    phi_r28 = phi_r27;
                                }
                                fn_8003C9F8(phi_r27);
                                phi_r27 = ((s32)0);
                            }
                            phi_r30 += 1;
                            goto loop_17;
                        }
                    }
                    M2C_FIELD(arg0, u32 **, 0x130) = phi_r28;
                    if (phi_r28 != NULL) {
                        M2C_FIELD(arg0, u32 *, 0x134) = (u32) *phi_r28;
                    }
                    temp_r4 = M2C_FIELD(arg0, u32 **, 0x130);
                    phi_r4 = temp_r4;
                    if ((temp_r4 != NULL) && ((u32) *temp_r4 == (u32) M2C_FIELD(arg0, u32 *, 0x134))) {

                    } else {
                        phi_r4 = NULL;
                    }
                    if (phi_r4 != NULL) {
                        M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
                    }
                }
            } else {
                fn_11_3C7F8(M2C_FIELD(arg0, u32 *, 0x144), arg0 + 0xE0);
                M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
            }
        }
    } else {
        temp_r4_2 = M2C_FIELD(arg0, u32 **, 0x130);
        phi_r4_2 = temp_r4_2;
        if ((temp_r4_2 != NULL) && ((u32) *temp_r4_2 == (u32) M2C_FIELD(arg0, u32 *, 0x134))) {

        } else {
            phi_r4_2 = NULL;
        }
        if (phi_r4_2 != NULL) {
            M2C_FIELD(arg0, f32 *, 0xE0) = (f32) M2C_FIELD(phi_r4_2, f32 *, 0x80);
            M2C_FIELD(arg0, f32 *, 0xE4) = (f32) M2C_FIELD(phi_r4_2, f32 *, 0x84);
            M2C_FIELD(arg0, f32 *, 0xE8) = (f32) M2C_FIELD(phi_r4_2, f32 *, 0x88);
        } else {
            M2C_FIELD(arg0, s32 *, 0x34) = 0;
        }
    }
    M2C_FIELD(arg0, f32 *, 0x140) = (f32) (M2C_FIELD(arg0, f32 *, 0x140) - lbl_80385B08);
    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x140);
    phi_f1 = temp_f1_2;
    if (temp_f1_2 < lbl_11_rodata_770) {
        M2C_FIELD(arg0, f32 *, 0x140) = (f32) ((f32) fn_80020344(0x64, 0xC8) / lbl_11_rodata_77C);
        if ((u32) M2C_FIELD(arg0, u32 *, 0x144) == 0U) {
            M2C_FIELD(arg0, s32 *, 0x110) = (s32) (fn_800203E4(0x100) + 0x200);
            temp_f1_3 = (f32) fn_80020344(0x64, 0x12C);
            M2C_FIELD(arg0, f32 *, 0xF4) = (f32) (temp_f1_3 / lbl_11_rodata_780);
            phi_f1 = temp_f1_3;
        } else {
            temp_f1_4 = fn_11_38D38(6U);
            ((s32)0);
            if (temp_f1_4 == lbl_11_rodata_770) {
                M2C_FIELD(arg0, f32 *, 0xF4) = (f32) ((f32) fn_80020344(0x64, 0x12C) / lbl_11_rodata_780);
            } else {
                M2C_FIELD(arg0, f32 *, 0xF4) = (f32) (temp_f1_4 - ((f32) fn_80020344(0, 0x64) / lbl_11_rodata_780));
            }
            temp_f1_5 = fn_11_38D38(M2C_FIELD(arg0, u32 *, 0x144), 9);
            ((s32)0);
            if (temp_f1_5 == lbl_11_rodata_770) {
                temp_ret = fn_800203E4(0x100);
                M2C_FIELD(arg0, s32 *, 0x110) = (s32) (temp_ret + 0x200);
                phi_f1 = (*( f32 *)(void *)&(temp_ret));
            } else {
                temp_f1_6 = (f32) fn_800203E4(0x100);
                M2C_FIELD(arg0, s32 *, 0x110) = (s32) (((lbl_11_rodata_784 * temp_f1_5 * lbl_80385B08) / lbl_11_rodata_788) - temp_f1_6);
                phi_f1 = temp_f1_6;
            }
        }
    }
    temp_r4_3 = arg0 + 0xE0;
    fn_800208FC((u32) arg0, (u32) temp_r4_3, (u32) temp_r4_3, (u32) &sp10, phi_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    if (((s32) M2C_FIELD((u32) arg0, s32 *, 0x34) == 2) && ((sp10 > (float)(u32) lbl_11_rodata_78C) || ((u32) sp14 < lbl_11_rodata_790))) {
        M2C_FIELD(arg0, s32 *, 0x34) = 0;
    }
    if ((u32) M2C_FIELD(arg0, u32 *, 0x144) != 0U) {
        sp24 = M2C_FIELD(arg0, f32 *, 0x80);
        sp28 = M2C_FIELD(arg0, f32 *, 0x84);
        sp2C = M2C_FIELD(arg0, f32 *, 0x88);
        if (fn_11_3C89C(&sp24) < 0) {
            if ((s32) M2C_FIELD(arg0, s32 *, 0x34) == 3) {
                M2C_FIELD(arg0, s32 *, 0x34) = 0;
            }
        } else {
            M2C_FIELD(arg0, s32 *, 0x34) = 3;
            fn_11_3C948(M2C_FIELD(arg0, u32 *, 0x144), arg0 + 0xE0, &sp8, &spC);
            M2C_FIELD(arg0, f32 *, 0xE4) = sp28;
        }
    }
    if (fn_11_3BD3C(arg0, M2C_FIELD(arg0, u32 *, 0x144)) < 0) {
        fn_11_3B74C(arg0, M2C_FIELD(arg0, u32 *, 0x144));
        fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
    }
}
