#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern f32 fn_80011C68();                            /* extern */
extern f32 fn_8001475C();                       /* extern */
extern M2C_UNK fn_80014854();                        /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802B2CD0;
extern s16 lbl_80385D80;
extern s16 lbl_80385D98;
extern s16 lbl_80385DA4;
extern const f32 lbl_80387DA4;

void fn_80063274(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0, f32 farg1) {
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f31;
    f32 temp_f5;
    s16 temp_r0;
    s32 temp_r0_2;
    s32 temp_r29;
    s32 temp_r4_2;
    s16 var_r0;
    s32 temp_r4;
    s32 temp_r4_3;
    s32 var_r0_2;
    u32 temp_r24;
    void *temp_r3;
    u8 *temp_r3_2;
    u8 *temp_r5;
    void *temp_r5_2;
    void *temp_r6;

    __typeof__(fn_800147C0(fn_8001475C((u8 *)&lbl_802B2CD0 + 0x59D8, temp_r24), ((s32)0), ((s32)0), ((s32)0), ((s32)0))) __m2c_bw1;
    __typeof__(fn_800147C0(fn_80011C68((u8 *)&lbl_802B2CD0 + 0x59D8), ((s32)0), ((s32)0), ((s32)0), ((s32)0))) __m2c_bw2;
    __typeof__(fn_80063654((u32) &sp14, (u32) &sp8, M2C_FIELD(temp_r6, u32 *, 0x4C), M2C_FIELD(temp_r6, u32 *, 0x58), farg0, farg1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0))) __m2c_bw3;
    if (arg2 != 0) {
        temp_r0 = M2C_FIELD(arg2, s16 *, 0);
        if ((temp_r0 >= 0) && (temp_r0 < (s16) lbl_80385D80)) {
            M2C_FIELD(((u8 *)&lbl_802B2CD0 + 0x59A0), s32 *, 0x14) = (s32) ((s32)0);
            ((s32)0);
            ((s32)0);
            ((s32)0);
            temp_r5 = (u8 *)&lbl_802B2CD0 + 0xDA0;
            temp_r4 = arg4 & M2C_FIELD((temp_r5 + (*((u8 *)&lbl_802B2CD0 + 0x55A0 + (temp_r0 * 2)) * 0x24)), s16 *, 0x1A);
            if (((arg3 == 0) || ((u32) M2C_FIELD((temp_r5 + (temp_r0 * 0x24)), u32 *, 0xC) != arg3)) && !(temp_r4 & 0x3000) && (temp_r4 & 0xFFF)) {
                temp_r3 = (u8 *)&lbl_802B2CD0 + 0xDA0 + (temp_r0 * 0x24);
                temp_r24 = M2C_FIELD(temp_r3, u32 *, 4);
                sp14 = M2C_FIELD(arg0, f32 *, 0);
                sp18 = M2C_FIELD(arg0, f32 *, 4);
                sp1C = M2C_FIELD(arg0, f32 *, 8);
                sp8 = M2C_FIELD(arg1, f32 *, 0);
                spC = M2C_FIELD(arg1, f32 *, 4);
                sp10 = M2C_FIELD(arg1, f32 *, 8);
                if (temp_r24 != 0U) {
                    __m2c_bw1 = (fn_800147C0(fn_8001475C((u8 *)&lbl_802B2CD0 + 0x59D8, temp_r24), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                    temp_f1 = (*( f32 *)(void *)&__m2c_bw1);
                    lbl_80385DA4 = 1;
                    fn_80013454(temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    fn_800131C4(&sp8, (void *) arg1, (u8 *)&lbl_802B2CD0 + 0x5A08);
                } else if ((u32) M2C_FIELD(temp_r3, u32 *, 8) != 0U) {
                    __m2c_bw2 = (fn_800147C0(fn_80011C68((u8 *)&lbl_802B2CD0 + 0x59D8), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                    temp_f1_2 = (*( f32 *)(void *)&__m2c_bw2);
                    lbl_80385DA4 = 1;
                    fn_80013454(temp_f1_2, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    fn_800131C4(&sp8, (void *) arg1, (u8 *)&lbl_802B2CD0 + 0x5A08);
                } else {
                    fn_80014854((u8 *)&lbl_802B2CD0 + 0x59D8);
                    fn_80014854((u8 *)&lbl_802B2CD0 + 0x5A08);
                    lbl_80385DA4 = 0;
                }
                temp_r6 = (void *) (*((u8 *)&lbl_802B2CD0 + 0xDA0 + (M2C_FIELD(arg2, s16 *, 0) * 0x24)));
                __m2c_bw3 = (fn_80063654((u32) &sp14, (u32) &sp8, M2C_FIELD(temp_r6, u32 *, 0x4C), M2C_FIELD(temp_r6, u32 *, 0x58), farg0, farg1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                temp_f1_3 = (*( f32 *)(void *)&__m2c_bw3);
                if (temp_f1_3 < farg1) {
                    temp_r29 = M2C_FIELD(arg2, s16 *, 0);
                    temp_f31 = farg1 - temp_f1_3;
                    temp_r4_2 = M2C_FIELD(arg2, s16 *, 4);
                    if ((temp_r29 < 0) || (temp_r29 >= 0x200)) {
                        var_r0 = lbl_80385D98;
                    } else {
                        temp_r0_2 = M2C_FIELD(((u8 *)&lbl_802B2CD0 + 0xDA0 + (temp_r29 * 0x24)), s16 *, 0x18);
                        if ((temp_r0_2 < 0) || (temp_r0_2 >= 0x2D0)) {
                            var_r0 = lbl_80385D98;
                        } else {
                            temp_r5_2 = (void *) (*((u8 *)&lbl_802B2CD0 + 0x260 + (temp_r0_2 * 4)));
                            if (temp_r5_2 == NULL) {
                                var_r0 = lbl_80385D98;
                            } else if ((temp_r4_2 < 0) || (temp_r4_2 >= (s16) M2C_FIELD(temp_r5_2, s16 *, 0x20))) {
                                var_r0 = lbl_80385D98;
                            } else {
                                var_r0 = (s16) (s8) *(M2C_FIELD(temp_r5_2, u8 ***, 0x50) + ((temp_r4_2 * 0x10) + 8));
                            }
                        }
                    }
                    M2C_FIELD(arg2, s16 *, 6) = var_r0;
                    fn_80067098((u32) temp_r29, (u32) temp_r4_2, arg2 + 8, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), temp_f1_3, ((s32)0));
                    ((s32)0);
                    if (temp_f31 == lbl_80387DA4) {
                        temp_f5 = farg1 - temp_f31;
                        M2C_FIELD(arg2, f32 *, 0x14) = (f32) ((temp_f5 * M2C_FIELD(arg1, f32 *, 0)) + M2C_FIELD(arg0, f32 *, 0));
                        M2C_FIELD(arg2, f32 *, 0x18) = (f32) ((temp_f5 * M2C_FIELD(arg1, f32 *, 4)) + M2C_FIELD(arg0, f32 *, 4));
                        M2C_FIELD(arg2, f32 *, 0x1C) = (f32) ((temp_f5 * M2C_FIELD(arg1, f32 *, 8)) + M2C_FIELD(arg0, f32 *, 8));
                    }
                    M2C_FIELD(arg2, f32 *, 0x2C) = temp_f31;
                    fn_80066F38(arg2 + 0x20, (s32) M2C_FIELD(arg2, s16 *, 0));
                    if ((temp_r29 < 0) || (temp_r29 >= 0x200) || (temp_r4_3 = temp_r29 * 0x24, temp_r3_2 = (u8 *)&lbl_802B2CD0 + 0xDA0, (((u32) *(temp_r3_2 + temp_r4_3) == 0U) != 0))) {
                        var_r0_2 = 0;
                    } else {
                        var_r0_2 = M2C_FIELD((temp_r3_2 + temp_r4_3), s32 *, 0xC);
                    }
                    M2C_FIELD(arg2, s32 *, 0x30) = var_r0_2;
                    ((s32)0);
                    return;
                }
                fn_80061F84(arg0, arg1, arg2, arg3, arg4, farg0, farg1, ((s32)0), ((s32)0), ((s32)0));
                return;
            }
            fn_80061F84(arg0, arg1, arg2, arg3, arg4, farg0, farg1, ((s32)0), ((s32)0), ((s32)0));
            return;
        }
    }
    fn_80061F84(arg0, arg1, arg2, arg3, arg4, farg0, farg1, ((s32)0), ((s32)0), ((s32)0));
}
