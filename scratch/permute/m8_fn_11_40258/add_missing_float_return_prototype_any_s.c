#include "types.h"

extern M2C_UNK fn_11_33D20();                      /* extern */
extern s32 fn_11_33EB8();                      /* extern */
void *fn_11_342D8(u8);                              /* extern */
extern M2C_UNK fn_11_34440();
extern s32 fn_11_35490();                                /* extern */
extern u64 fn_11_35530();                                /* extern */
__declspec(section ".data") extern const f32 lbl_11_rodata_1658;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;
extern void *lbl_80386450;

void fn_11_40258(void *arg0) {
    u8 sp_frame[20] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp20 (*(M2C_UNK *)(sp_frame + 0x0))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x10))

    f32 temp_f1;
    s16 temp_r0;
    s16 temp_r0_2;
    s16 temp_r3_6;
    s32 temp_cr0_eq;
    s32 temp_cr0_eq_2;
    s32 temp_cr0_eq_3;
    s32 temp_cr0_eq_4;
    s32 temp_cr0_eq_5;
    s32 temp_cr0_eq_6;
    s32 temp_cr0_eq_7;
    s32 temp_r0_3;
    s32 temp_r3_4;
    s32 temp_ret_2;
    s32 var_ctr;
    s32 var_r26;
    s32 var_r26_2;
    s32 var_r27;
    s32 var_r28;
    s32 var_r31;
    u32 temp_r3_2;
    u32 temp_ret;
    u32 var_r29;
    u32 var_r4;
    u8 temp_r4;
    u8 *temp_r31;
    u8 *temp_r3;
    u8 *temp_r3_3;
    u8 *temp_r3_5;
    u8 *temp_r3_7;
    u8 *temp_r4_2;
    u8 *temp_r4_3;
    u8 *temp_r4_4;
    u8 *temp_r4_5;
    u8 *temp_r4_6;
    u8 *temp_r4_7;
    u8 *temp_r4_8;
    u8 *var_r3;

    temp_r4 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x104), u8 *, 0xE);
    temp_r31 = M2C_FIELD(arg0, void **, 0x108);
    if (temp_r4 != (u8) M2C_FIELD(lbl_80386450, u8 *, 0xC4)) {
        fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
        fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
        return;
    }
    temp_r0 = M2C_FIELD(temp_r31, s16 *, 6);
    switch (temp_r0) {                              /* switch 1; irregular */
    case 3:                                         /* switch 1 */
        M2C_FIELD(arg0, f32 *, 0x184) = (f32) (M2C_FIELD(arg0, f32 *, 0x184) - lbl_80385B08);
        if (M2C_FIELD(arg0, f32 *, 0x184) < lbl_11_rodata_1658) {
            temp_r4_2 = M2C_FIELD(arg0, void **, 0x108);
            fn_11_33D20(M2C_FIELD(temp_r4_2, s16 *, 0x12), M2C_FIELD(temp_r4_2, s16 *, 0x14));
            temp_cr0_eq = (s16) M2C_FIELD(arg0, s16 *, 0x10E) == 0;
            if (temp_cr0_eq != 0) {
                fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
                fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
                return;
            }
            if (temp_cr0_eq == 0) {
                M2C_FIELD(arg0, s16 *, 0x10C) = 0;
                M2C_FIELD(arg0, u8 **, 0x108) = (u8 *) (M2C_FIELD(arg0, u8 **, 0x104) + (M2C_FIELD(arg0, s16 *, 0x10E) << 5));
                return;
            }
            M2C_FIELD(arg0, void **, 0x108) = NULL;
            return;
        }
        return;
    case 5:                                         /* switch 1 */
        fn_801269FC(NULL, &arg_sp20);
        fn_801268AC((u32) &arg_sp30, (u32) &arg_sp14, (u32) &arg_sp10, M2C_FIELD(temp_r31, u32 *, 0x18), ((s32)0));
        if (fn_80126A4C(arg_sp14, arg_sp10, ((s32)0), ((s32)0), ((s32)0)) < 0) {
            temp_r4_3 = M2C_FIELD(arg0, void **, 0x108);
            fn_11_33D20(M2C_FIELD(temp_r4_3, s16 *, 0x12), M2C_FIELD(temp_r4_3, s16 *, 0x14));
            temp_cr0_eq_2 = (s16) M2C_FIELD(arg0, s16 *, 0x10E) == 0;
            if (temp_cr0_eq_2 != 0) {
                fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
                fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
                return;
            }
            if (temp_cr0_eq_2 == 0) {
                M2C_FIELD(arg0, s16 *, 0x10C) = 0;
                M2C_FIELD(arg0, u8 **, 0x108) = (u8 *) (M2C_FIELD(arg0, u8 **, 0x104) + (M2C_FIELD(arg0, s16 *, 0x10E) << 5));
                return;
            }
            M2C_FIELD(arg0, void **, 0x108) = NULL;
            return;
        }
        break;
    case 6:                                         /* switch 1 */
        fn_801269FC(NULL, &arg_sp20);
        fn_801268AC((u32) &arg_sp30, (u32) &arg_sp14, (u32) &arg_sp10, M2C_FIELD(temp_r31, u32 *, 0x18), ((s32)0));
        if (fn_80126A4C(arg_sp14, arg_sp10, ((s32)0), ((s32)0), ((s32)0)) > 0) {
            temp_r4_4 = M2C_FIELD(arg0, void **, 0x108);
            fn_11_33D20(M2C_FIELD(temp_r4_4, s16 *, 0x12), M2C_FIELD(temp_r4_4, s16 *, 0x14));
            temp_cr0_eq_3 = (s16) M2C_FIELD(arg0, s16 *, 0x10E) == 0;
            if (temp_cr0_eq_3 != 0) {
                fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
                fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
                return;
            }
            if (temp_cr0_eq_3 == 0) {
                M2C_FIELD(arg0, s16 *, 0x10C) = 0;
                M2C_FIELD(arg0, u8 **, 0x108) = (u8 *) (M2C_FIELD(arg0, u8 **, 0x104) + (M2C_FIELD(arg0, s16 *, 0x10E) << 5));
                return;
            }
            M2C_FIELD(arg0, void **, 0x108) = NULL;
            return;
        }
        break;
    default:                                        /* switch 1 */
        temp_f1 = M2C_FIELD(arg0, f32 *, 0x198);
        if (lbl_11_rodata_1658 != temp_f1) {
            M2C_FIELD(arg0, f32 *, 0x198) = (f32) (temp_f1 - lbl_80385B08);
            if (M2C_FIELD(arg0, f32 *, 0x198) < lbl_11_rodata_1658) {
                M2C_FIELD(arg0, f32 *, 0x198) = (f32) lbl_11_rodata_1658;
                return;
            }
        } else {
            temp_r3 = fn_11_342D8(temp_r4);
            if (temp_r3 != NULL) {
                if ((s32) M2C_FIELD(temp_r3, s32 *, 4) != 0) {
                    var_r4 = (u32) fn_11_35530(temp_r4);
                    temp_r0_2 = M2C_FIELD(temp_r31, s16 *, 6);
                    switch (temp_r0_2) {            /* switch 2; irregular */
                    default:                        /* switch 2 */
                    case 0:                         /* switch 2 */
                        var_r31 = 0;
                        var_r29 = 0;
                        do {
                            /* add `extern f32 fn_80126798(s32);` at file scope if retail shows a bare `bl` with no conversion */
                            temp_ret = fn_80126798(var_r29, var_r4);
                            *((s32 *) &temp_r3_2) = temp_ret;
                            var_r4 = (u32) (u64) temp_ret;
                            if (temp_r3_2 != 0) {
                                var_r4 = M2C_FIELD(temp_r3_2, u32 *, 4);
                                if ((s32) var_r4 != 0) {
                                    temp_ret_2 = fn_11_35490((u8) var_r29);
                                    var_r4 = (u32) (u64) temp_ret_2;
                                    var_r31 += temp_ret_2;
                                }
                            }
                            var_r29 += 1;
                        } while ((s32) var_r29 < 8);
                        fn_80126DCC(var_r31);
                        if (var_r31 == 0) {
                            temp_r4_5 = M2C_FIELD(arg0, void **, 0x108);
                            fn_11_33D20(M2C_FIELD(temp_r4_5, s16 *, 0x12), M2C_FIELD(temp_r4_5, s16 *, 0x14));
                            temp_cr0_eq_4 = (s16) M2C_FIELD(arg0, s16 *, 0x10E) == 0;
                            if (temp_cr0_eq_4 != 0) {
                                fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
                                fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
                                return;
                            }
                            if (temp_cr0_eq_4 == 0) {
                                M2C_FIELD(arg0, s16 *, 0x10C) = 0;
                                M2C_FIELD(arg0, u8 **, 0x108) = (u8 *) (M2C_FIELD(arg0, u8 **, 0x104) + (M2C_FIELD(arg0, s16 *, 0x10E) << 5));
                                return;
                            }
                            M2C_FIELD(arg0, void **, 0x108) = NULL;
                            return;
                        }
                        break;
                    case 1:                         /* switch 2 */
                        temp_r3_3 = fn_11_342D8(temp_r4);
                        if (temp_r3_3 != NULL) {
                            if ((s32) M2C_FIELD(temp_r3_3, s32 *, 4) != 0) {
                                temp_r3_4 = fn_11_35490(temp_r4);
                                fn_80126DCC(temp_r3_4);
                                if (temp_r3_4 == 0) {
                                    temp_r4_6 = M2C_FIELD(arg0, void **, 0x108);
                                    fn_11_33D20(M2C_FIELD(temp_r4_6, s16 *, 0x12), M2C_FIELD(temp_r4_6, s16 *, 0x14));
                                    temp_cr0_eq_5 = (s16) M2C_FIELD(arg0, s16 *, 0x10E) == 0;
                                    if (temp_cr0_eq_5 != 0) {
                                        fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
                                        fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
                                        return;
                                    }
                                    if (temp_cr0_eq_5 == 0) {
                                        M2C_FIELD(arg0, s16 *, 0x10C) = 0;
                                        M2C_FIELD(arg0, u8 **, 0x108) = (u8 *) (M2C_FIELD(arg0, u8 **, 0x104) + (M2C_FIELD(arg0, s16 *, 0x10E) << 5));
                                        return;
                                    }
                                    M2C_FIELD(arg0, void **, 0x108) = NULL;
                                    return;
                                }
                            }
                        }
                        break;
                    case 2:                         /* switch 2 */
                        var_r27 = 0;
                        var_r26 = 0;
                        var_r28 = 0;
loop_57:
                        if (fn_11_33EB8(temp_r4, M2C_FIELD(temp_r31, s32 *, 8), var_r28) >= 0) {
                            temp_r3_5 = (unsigned char *) (fn_11_34440(temp_r4));
                            if (M2C_FIELD(temp_r3_5, u8 *, 4) & 4) {
                                temp_r3_6 = M2C_FIELD(temp_r3_5, s16 *, 0);
                                var_r26 += temp_r3_6;
                                var_r27 = temp_r3_6 + ((s8) M2C_FIELD(temp_r3_5, u8 *, 0xA) + var_r27);
                            } else {
                                var_r27 += 1;
                            }
                            var_r28 += 1;
                            goto loop_57;
                        }
                        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) != 0x19) {
                            fn_80126DCC(var_r27);
                        } else {
                            fn_80126DCC(var_r26);
                        }
                        if (var_r27 == 0) {
                            temp_r4_7 = M2C_FIELD(arg0, void **, 0x108);
                            fn_11_33D20(M2C_FIELD(temp_r4_7, s16 *, 0x12), M2C_FIELD(temp_r4_7, s16 *, 0x14));
                            temp_cr0_eq_6 = (s16) M2C_FIELD(arg0, s16 *, 0x10E) == 0;
                            if (temp_cr0_eq_6 != 0) {
                                fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
                                fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
                                return;
                            }
                            if (temp_cr0_eq_6 == 0) {
                                M2C_FIELD(arg0, s16 *, 0x10C) = 0;
                                M2C_FIELD(arg0, u8 **, 0x108) = (u8 *) (M2C_FIELD(arg0, u8 **, 0x104) + (M2C_FIELD(arg0, s16 *, 0x10E) << 5));
                                return;
                            }
                            M2C_FIELD(arg0, void **, 0x108) = NULL;
                            return;
                        }
                        break;
                    case 4:                         /* switch 2 */
                        var_r26_2 = 0;
                        temp_r3_7 = fn_11_342D8(temp_r4);
                        if (temp_r3_7 != NULL) {
                            if ((s32) M2C_FIELD(temp_r3_7, s32 *, 4) != 0) {
                                var_r3 = (unsigned char *) (fn_11_34440(temp_r4, 0));
                                if (var_r3 != NULL) {
                                    temp_r0_3 = M2C_FIELD(temp_r3_7, s32 *, 4);
                                    var_ctr = temp_r0_3;
                                    if (temp_r0_3 > 0) {
                                        do {
                                            if (!(M2C_FIELD(var_r3, u8 *, 4) & 2)) {
                                                var_r26_2 = var_r26_2 + M2C_FIELD(var_r3, s16 *, 2) + (s8) M2C_FIELD(var_r3, u8 *, 8) + (s8) M2C_FIELD(var_r3, u8 *, 9);
                                            }
                                            var_r3 += 0xC;
                                            var_ctr -= 1;
                                        } while (var_ctr != 0);
                                    }
                                    fn_80126DCC(M2C_FIELD(temp_r31, s16 *, 0x10) - var_r26_2);
                                    if (var_r26_2 >= (s16) M2C_FIELD(temp_r31, s16 *, 0x10)) {
                                        temp_r4_8 = M2C_FIELD(arg0, void **, 0x108);
                                        fn_11_33D20(M2C_FIELD(temp_r4_8, s16 *, 0x12), M2C_FIELD(temp_r4_8, s16 *, 0x14));
                                        temp_cr0_eq_7 = (s16) M2C_FIELD(arg0, s16 *, 0x10E) == 0;
                                        if (temp_cr0_eq_7 != 0) {
                                            fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
                                            fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
                                            return;
                                        }
                                        if (temp_cr0_eq_7 == 0) {
                                            M2C_FIELD(arg0, s16 *, 0x10C) = 0;
                                            M2C_FIELD(arg0, u8 **, 0x108) = (u8 *) (M2C_FIELD(arg0, u8 **, 0x104) + (M2C_FIELD(arg0, s16 *, 0x10E) << 5));
                                            return;
                                        }
                                        M2C_FIELD(arg0, void **, 0x108) = NULL;
                                    }
                                }
                            }
                        }
                        break;
                    }
                }
            }
        }
        break;
    }
}
