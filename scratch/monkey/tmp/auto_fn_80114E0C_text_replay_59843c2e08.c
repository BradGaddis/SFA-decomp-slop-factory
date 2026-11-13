#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern void *lbl_80386424;
extern s32 lbl_80386428;
extern const f32 lbl_8038A570;

u32 fn_80114E0C(u32 arg0) {
    u8 sp_frame[128] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(u8 *)(sp_frame - 0x10))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp84 (*(f32 *)(sp_frame + 0x64))
#define arg_sp8C (*(s32 *)(sp_frame + 0x6C))
#define arg_sp90 (*(f32 *)(sp_frame + 0x70))

    s16 temp_r0_2;
    s16 temp_r0_5;
    s16 temp_r0_6;
    s16 temp_r3_3;
    s16 temp_r3_5;
    s16 temp_r3_9;
    u16 temp_r0_4;
    u16 temp_r3_7;
    u16 temp_r4_2;
    u32 *temp_r4;
    u32 temp_r3_8;
    u8 temp_r0;
    u8 temp_r0_3;
    u8 temp_r3_10;
    u8 temp_r3_6;
    u8 *temp_r3;
    u8 *temp_r3_2;
    u8 *temp_r3_4;
    u8 *temp_r4_3;
    u8 *temp_r4_4;
    u8 *temp_r4_5;
    s32 phi_r31;
    u8 *phi_r30;
    s32 phi_r30_2;
    u8 *phi_r27;
    s32 phi_r29;
    u32 phi_r27_2;
    u32 phi_r3;

    phi_r27 = lbl_80386424;
    phi_r3 = arg0;
    if ((arg0 != 0) && ((void *) lbl_80386424 != NULL)) {
        if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 0x100) {
            return (u32) &lbl_802A2B60;
        }
        fn_80106FBC(&arg_sp20);
        temp_r3 = (unsigned char *) (arg0 + 0x2B0);
        M2C_FIELD(arg0, f32 *, 0x2B0) = (f32) (arg_sp20 - M2C_FIELD(arg0, f32 *, 0x2A0));
        M2C_FIELD(arg0, f32 *, 0x2B4) = (f32) (arg_sp24 - M2C_FIELD(arg0, f32 *, 0x2A4));
        M2C_FIELD(arg0, f32 *, 0x2B8) = (f32) (arg_sp28 - M2C_FIELD(arg0, f32 *, 0x2A8));
        fn_8015E904(temp_r3, temp_r3);
        temp_r3_2 = (unsigned char *) (arg0 + 0x2B0);
        fn_8015E8DC(temp_r3_2, temp_r3_2, ((s32)0));
        M2C_FIELD(arg0, f32 *, 0x2A0) = arg_sp20;
        M2C_FIELD(arg0, f32 *, 0x2A4) = arg_sp24;
        M2C_FIELD(arg0, f32 *, 0x2A8) = arg_sp28;
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E) == 0x15) {
            ((s32)0);
            if (((f32) arg_sp8C + arg_sp90) == lbl_8038A570) {
                phi_r31 = 0;
                phi_r30 = lbl_80386424;
loop_13:
                if (phi_r31 < (s32) lbl_80386428) {
                    if (M2C_FIELD(phi_r30, u16 *, 0) & 0x8000) {
                        temp_r4 = M2C_FIELD(phi_r30, u32 **, 4);
                        if (temp_r4 != NULL) {
                            if ((u32) *temp_r4 == (u32) M2C_FIELD(phi_r30, u32 *, 8)) {
                                fn_8003CE84((u32) &lbl_802B2900, (u32) temp_r4);
                                fn_8003CFD0((u32) &lbl_802B2900, (u32) M2C_FIELD(phi_r30, u32 **, 4));
                            }
                            M2C_FIELD(phi_r30, u16 *, 0) = (u16) (M2C_FIELD(phi_r30, u16 *, 0) | 0x2000);
                        }
                    }
                    phi_r31 += 1;
                    phi_r30 += 0x40;
                    goto loop_13;
                }
            }
        }
        M2C_FIELD(arg0, s16 *, 0x3A) = 0;
        M2C_FIELD(arg0, s16 *, 0x38) = 0;
        arg_sp10 = 0U;
        M2C_FIELD(arg0, s16 *, 0x4A) = (s16) (s8) M2C_FIELD(arg0, u8 *, 0x4C);
        M2C_FIELD(arg0, u8 *, 0x4C) = 0U;
        M2C_FIELD(arg0, u8 *, 0x290) = (u8) M2C_FIELD(arg0, u8 *, 0x4D);
        M2C_FIELD(arg0, u8 *, 0x4D) = 0U;
        phi_r30_2 = 0;
        phi_r3 = 0U;
loop_61:
        if (phi_r30_2 < (s32) lbl_80386428) {
            if ((M2C_FIELD(phi_r27, u16 *, 0) & 0x8000) && ((M2C_FIELD(arg0, s16 *, 0x38) = (s16) (M2C_FIELD(arg0, s16 *, 0x38) + 1), temp_r3_3 = M2C_FIELD(phi_r27, s16 *, 0xE), phi_r3 = (u32) temp_r3_3, ((temp_r3_3 == 0) != 0)) || (temp_r3_3 == (s16) M2C_FIELD(arg0, s16 *, 0x3C)))) {
                temp_r4_2 = M2C_FIELD(phi_r27, u16 *, 0);
                if (!(temp_r4_2 & 0x2000)) {
                    if (temp_r4_2 & 0x4000) {
                        if ((u32) M2C_FIELD(M2C_FIELD(phi_r27, void **, 4), u32 *, 0) != (u32) M2C_FIELD(phi_r27, u32 *, 8)) {
                            M2C_FIELD(phi_r27, u16 *, 0) = (u16) (temp_r4_2 | 0x2000);
                            M2C_FIELD(phi_r27, void **, 4) = NULL;
                            M2C_FIELD(phi_r27, u32 *, 8) = -1U;
                            phi_r3 = 0U;
                        } else {
                            M2C_FIELD(arg0, s16 *, 0x3A) = (s16) (M2C_FIELD(arg0, s16 *, 0x3A) + 1);
                            temp_r3_4 = M2C_FIELD(phi_r27, void **, 4);
                            temp_r0 = M2C_FIELD(temp_r3_4, u8 *, 0xFE);
                            if ((s8) temp_r0 != 2) {
                                if ((s8) temp_r0 < 2) {
                                    if ((s8) temp_r0 != 0) {

                                    } else {
                                        temp_r0_2 = M2C_FIELD(phi_r27, s16 *, 0x38);
                                        if ((arg_sp8C > temp_r0_2) || ((arg_sp8C == temp_r0_2) && (((s32)0), ((arg_sp90 == M2C_FIELD(phi_r27, f32 *, 0x34)) != 0)))) {
                                            M2C_FIELD(temp_r3_4, u8 *, 0xFE) = 1U;
                                        }
                                    }
                                }
                            } else {
                                if (!(M2C_FIELD(phi_r27, u16 *, 0) & 0xF)) {
                                    M2C_FIELD(arg0, s16 *, 0x4A) = (s16) (M2C_FIELD(arg0, s16 *, 0x4A) + 1);
                                }
                                temp_r3_5 = M2C_FIELD(phi_r27, s16 *, 0xC);
                                if (temp_r3_5 != 0) {
                                    temp_r4_3 = (unsigned char *) (arg0 + (temp_r3_5 * 2));
                                    temp_r3_6 = M2C_FIELD(temp_r4_3, u8 *, 0x60);
                                    if ((s8) temp_r3_6 >= 0) {
                                        M2C_FIELD(temp_r4_3, u8 *, 0x60) = (u8) (temp_r3_6 + 1);
                                        if ((s8) M2C_FIELD(temp_r4_3, u8 *, 0x60) == (s8) M2C_FIELD(temp_r4_3, u8 *, 0x61)) {
                                            M2C_FIELD(temp_r4_3, u8 *, 0x60) = -2U;
                                            temp_r0_3 = M2C_FIELD(arg0, u8 *, 0x290);
                                            if ((s8) temp_r0_3 < 4) {
                                                temp_r4_4 = M2C_FIELD(phi_r27, void **, 4);
                                                if ((u8) M2C_FIELD(temp_r4_4, u8 *, 4) == 4) {
                                                    M2C_FIELD(arg0 + (((s8) temp_r0_3 * 0xC) + 0x260), M2C_UNK *, 0) = (int) (M2C_FIELD(temp_r4_4, u8 ***, 0x80));
                                                    M2C_FIELD(arg0 + (((s8) M2C_FIELD(arg0, u8 ***, 0x290) * 0xC) + 0x264), M2C_UNK *, 0) = (int) (M2C_FIELD(temp_r4_4, u8 ***, 0x84));
                                                    M2C_FIELD(arg0 + (((s8) M2C_FIELD(arg0, u8 ***, 0x290) * 0xC) + 0x268), M2C_UNK *, 0) = (int) (M2C_FIELD(temp_r4_4, u8 ***, 0x88));
                                                }
                                                M2C_FIELD(arg0, u8 *, 0x290) = (u8) (M2C_FIELD(arg0, u8 *, 0x290) + 1);
                                            }
                                        }
                                    }
                                }
                                M2C_FIELD(phi_r27, s32 *, 0x3C) = 1;
                                M2C_FIELD(M2C_FIELD(phi_r27, void **, 4), u8 *, 0xFE) = 1U;
                            }
                            temp_r3_7 = M2C_FIELD(phi_r27, u16 *, 0);
                            phi_r3 = (u32) temp_r3_7;
                            if ((temp_r3_7 & 0x1000) && ((s32) (arg_sp8C - M2C_FIELD(phi_r27, s16 *, 0x2C)) > 4) && (temp_r3_7 & 0x8000)) {
                                temp_r4_5 = M2C_FIELD(phi_r27, void **, 4);
                                if (temp_r4_5 != NULL) {
                                    temp_r3_8 = M2C_FIELD(temp_r4_5, u32 *, 0);
                                    phi_r3 = temp_r3_8;
                                    if (temp_r3_8 == (u32) M2C_FIELD(phi_r27, u32 *, 8)) {
                                        fn_8003CE84((u32) &lbl_802B2900, (u32) temp_r4_5);
                                        phi_r3 = fn_8003CFD0((u32) &lbl_802B2900, (u32) M2C_FIELD(phi_r27, void **, 4));
                                    }
                                    M2C_FIELD(phi_r27, u16 *, 0) = (u16) (M2C_FIELD(phi_r27, u16 *, 0) | 0x2000);
                                }
                            }
                        }
                    } else if ((((s8) M2C_FIELD(arg0, u8 *, 0x2C8) == 0) || !(temp_r4_2 & 0xC)) && ((s8) arg_sp10 <= 4) && ((temp_r0_4 = M2C_FIELD(phi_r27, u16 *, 2), ((temp_r0_4 == 0x1C) != 0)) || (temp_r0_4 == 0x20) || ((temp_r3_9 = M2C_FIELD(phi_r27, s16 *, 0x2C), phi_r3 = (u32) temp_r3_9, ((temp_r3_9 > (s32) (arg_sp8C + 4)) == 0)) && ((s32) (arg_sp8C - temp_r3_9) <= 4))) && (!(temp_r4_2 & 0x800) || ((temp_r0_5 = M2C_FIELD(phi_r27, s16 *, 0x38), ((temp_r0_5 > arg_sp8C) == 0)) && ((temp_r0_5 != arg_sp8C) || !(M2C_FIELD(phi_r27, f32 *, 0x34) > arg_sp90))))) {
                        fn_80115634((s32) arg0, (s32) phi_r27);
                        temp_r3_10 = arg_sp10;
                        arg_sp10 = temp_r3_10 + 1;
                        phi_r3 = (u32) temp_r3_10;
                    }
                }
            }
            phi_r30_2 += 1;
            phi_r27 += 0x40;
            goto loop_61;
        }
        temp_r0_6 = M2C_FIELD(arg0, s16 *, 0x4A);
        if (temp_r0_6 >= 5) {
            fn_8010E1E4(arg0 + 0x50, temp_r0_6 * 2, 0U);
            phi_r3 = fn_8001DC88(M2C_FIELD(arg0, s16 *, 0x4A) * 2);
        }
        M2C_FIELD(arg0, s32 *, 0x5C) = 0;
        phi_r29 = 0;
        phi_r27_2 = arg0;
loop_66:
        if (phi_r29 < (s8) M2C_FIELD(arg0, u8 *, 0x290)) {
            fn_8010E1E4(phi_r27_2 + 0x260, 0xAU, 1U);
            phi_r29 += 1;
            phi_r27_2 += 0xC;
            phi_r3 = fn_8001DC88(0xA);
            goto loop_66;
        }
        /* Duplicate return node #67. Try simplifying control flow for better match */
        return phi_r3;
    }
    return phi_r3;
}
