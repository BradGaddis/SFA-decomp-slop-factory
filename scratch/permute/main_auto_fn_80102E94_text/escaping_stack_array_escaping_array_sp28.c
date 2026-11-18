#include "types.h"

extern M2C_UNK fn_800FAF2C();            /* extern */
extern M2C_UNK fn_80104118(); /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802234D0;
__declspec(section ".data") extern M2C_UNK lbl_8025D620;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2D20;
__declspec(section ".data") extern M2C_UNK lbl_802A2E54;
__declspec(section ".data") extern M2C_UNK lbl_802D7E28;
__declspec(section ".data") extern M2C_UNK lbl_802D7E38;
extern s32 lbl_80385AFC;
extern s32 lbl_80385B14;
extern f32 lbl_803862D8;
extern f32 lbl_803862DC;
extern f32 lbl_803862E0;
extern f32 lbl_803862E4;
extern const f32 lbl_80389E80;
extern const f32 lbl_80389E84;
extern const f32 lbl_80389E88;
extern const f32 lbl_80389E94;
extern const f32 lbl_80389E98;
extern const f32 lbl_80389E9C;
extern const f32 lbl_80389EA0;
extern const f32 lbl_80389EA4;
extern const f32 lbl_80389EA8;
extern f32 lbl_80389EAC;
extern f32 lbl_80389EB0;
extern f32 lbl_80389EB4;
extern const f32 lbl_80389EB8;
extern const f32 lbl_80389EBC;
extern f32 lbl_80389EC0;
extern f32 lbl_80389EC4;
extern f32 lbl_80389EC8;
extern f32 lbl_80389ECC;

    extern M2C_UNK fn_8001E398;
extern f32 fn_8015EFD0();
void fn_80102E94(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    M2C_UNK *sp58;
    M2C_UNK *sp54;
    M2C_UNK *sp50;
    s32 sp4C;
    u8 *sp48;
    s32 sp44;
    s32 sp40;
    f32 sp28Arr[2]; sp28Arr[1];
    s32 sp20;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    s8 var_r20;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 var_f19;
    f32 var_f20;
    f32 var_f21;
    f32 var_f22;
    f32 var_f23;
    f32 var_f24;
    f32 var_f25;
    f32 var_f26;
    f32 var_f27;
    f32 var_f28;
    f32 var_f29;
    f32 var_f30;
    s32 temp_r0_2;
    s32 temp_r22;
    s32 temp_r23;
    void *temp_r3_3;
    s32 temp_r5;
    s8 temp_r18;
    u8 temp_r19;
    u8 temp_r21;
    M2C_UNK *var_r17;
    u32 temp_r0;
    u32 temp_r0_3;
    u32 temp_r4;
    u32 var_r16;
    u8 temp_r17;
    u8 temp_r24;
    u8 temp_r3_4;
    void *temp_r14;
    void *temp_r25;
    void *temp_r26;
    void *temp_r26_2;
    void *temp_r26_3;
    void *temp_r27;
    void *temp_r27_2;
    void *temp_r27_3;
    void *temp_r3;
    void *temp_r3_2;
    s32 temp_r24_2;
    void *temp_r4_2;
    void *temp_r4_3;
    void *temp_r4_4;
    void *temp_r4_5;
    void *temp_r4_6;
    void *temp_r4_7;
    void *temp_r6;
    void *temp_r5_2;

    u32 saved_reg_f24;
    u32 saved_reg_f23;
    u32 saved_reg_f22;

    var_f22 = saved_reg_f22;
    var_f23 = saved_reg_f23;
    var_f24 = saved_reg_f24;
    temp_r22 = lbl_80385B14;
    var_f30 = lbl_80389E88;
    temp_r23 = arg0 + 0x40;
    var_f29 = var_f30;
    temp_r3 = (u8 *)&lbl_802A2B60 + (temp_r22 * 0x48);
    var_f28 = var_f30;
    var_f27 = var_f30;
    temp_r17 = M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C);
    temp_r21 = (s8) M2C_FIELD(temp_r3, u8 *, 0x15);
    sp40 = (s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D);
    var_r20 = (s8) M2C_FIELD(temp_r3, u8 *, 0xB);
    temp_r24 = M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F);
    temp_r19 = (s8) M2C_FIELD(temp_r3, u8 *, 0xE);
    temp_r18 = (s8) M2C_FIELD(temp_r3, u8 *, 0x13);
    if (((s8) M2C_FIELD((u8 *) arg0, u8 *, temp_r22 + 0x188) != 0) && (((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) != 1) || ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x168) == 0)) && !(M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 0x10) && (temp_r22 < 4)) {
        if (sp40 == 1) {
            temp_r5 = temp_r22 * 4;
            temp_r6 = (void *) (arg0 + temp_r5);
            temp_r4 = M2C_FIELD(temp_r6, u32 *, 0xA8);
            if (temp_r4 != 0U) {
                M2C_FIELD(temp_r6, s32 *, 0xB8) = (s32) (M2C_FIELD(temp_r6, s32 *, 0xB8) + temp_r4);
                M2C_FIELD(temp_r6, u32 *, 0xA8) = 0U;
            }
            if ((s8) M2C_FIELD(temp_r3, u8 *, 0x17) != 0) {
                if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1)) {
                    temp_r4_2 = (void *) (arg0 + temp_r5);
                    M2C_FIELD(temp_r4_2, s32 *, 0xDC) = (s32) (M2C_FIELD(temp_r4_2, s32 *, 0xDC) + (lbl_80385AFC * 5));
                }
                var_f30 = ((lbl_80389E88 + fn_8015EFD0(M2C_FIELD((arg0 + temp_r5), s32 *, 0xDC))) * lbl_80389E94) + lbl_80389E88;
            } else {
                M2C_FIELD((arg0 + temp_r5), s32 *, 0xDC) = -0x8000;
            }
        }
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
            temp_r3_2 = (void *) (arg0 + temp_r22);
            if ((var_r20 > (s8) M2C_FIELD(temp_r3_2, u8 *, 0xEC)) || (temp_r19 > (s8) M2C_FIELD(temp_r3_2, u8 *, 0xF0))) {
                temp_r4_3 = (void *) (arg0 + temp_r22);
                M2C_FIELD(temp_r4_3, u8 *, 0xF8) = (u8) (M2C_FIELD(temp_r4_3, u8 *, 0xF8) + 1);
                if ((u8) M2C_FIELD(temp_r4_3, u8 *, 0xF8) > 8U) {
                    M2C_FIELD(temp_r4_3, u8 *, 0xF8) = 8U;
                }
            }
        } else {
            temp_r4_4 = (void *) (arg0 + temp_r22);
            if (var_r20 > (s8) M2C_FIELD(temp_r4_4, u8 *, 0xEC)) {
                M2C_FIELD(temp_r4_4, u8 *, 0xF8) = (u8) (M2C_FIELD(temp_r4_4, u8 *, 0xF8) + 1);
                if ((u8) M2C_FIELD(temp_r4_4, u8 *, 0xF8) > 8U) {
                    M2C_FIELD(temp_r4_4, u8 *, 0xF8) = 8U;
                }
            }
            if (temp_r19 > (s8) M2C_FIELD((u8 *) arg0, u8 *, temp_r22 + 0xF0)) {
                M2C_FIELD(arg0, u8 *, 0x120) = (u8) (M2C_FIELD(arg0, u8 *, 0x120) + 1);
                if ((u8) M2C_FIELD(arg0, u8 *, 0x120) > 8U) {
                    M2C_FIELD(arg0, u8 *, 0x120) = 8U;
                }
            }
        }
        temp_r14 = (void *) (arg0 + temp_r22);
        if (temp_r21 > (s8) M2C_FIELD(temp_r14, u8 *, 0xF4)) {
            M2C_FIELD(temp_r14, u8 *, 0x10C) = (u8) (M2C_FIELD(temp_r14, u8 *, 0x10C) + 1);
        }
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
            temp_r27 = (void *) (temp_r22 + arg0);
            if ((u8) M2C_FIELD(temp_r27, u8 *, 0xF8) != 0) {
                if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1)) {
                    temp_r4_5 = (void *) (arg0 + (temp_r22 * 4));
                    M2C_FIELD(temp_r4_5, s32 *, 0xFC) = (s32) (M2C_FIELD(temp_r4_5, s32 *, 0xFC) + (lbl_80385AFC * 6));
                }
                temp_r26 = (void *) (arg0 + (temp_r22 * 4));
                var_f29 = ((lbl_80389E88 + fn_8015EFD0(M2C_FIELD(temp_r26, s32 *, 0xFC))) * lbl_80389E80) + lbl_80389E88;
                if ((s32) M2C_FIELD(temp_r26, s32 *, 0xFC) >= 0x8000) {
                    M2C_FIELD(temp_r26, s32 *, 0xFC) = -0x8000;
                    M2C_FIELD(temp_r27, u8 *, 0xF8) = (u8) (M2C_FIELD(temp_r27, u8 *, 0xF8) - 1);
                }
            }
        } else {
            temp_r27_2 = (void *) (arg0 + temp_r22);
            if ((u8) M2C_FIELD(temp_r27_2, u8 *, 0xF8) != 0) {
                if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1)) {
                    temp_r4_6 = (void *) (arg0 + (temp_r22 * 4));
                    M2C_FIELD(temp_r4_6, s32 *, 0xFC) = (s32) (M2C_FIELD(temp_r4_6, s32 *, 0xFC) + (lbl_80385AFC * 6));
                }
                temp_r26_2 = (void *) (arg0 + (temp_r22 * 4));
                var_f29 = lbl_80389E88 + ((lbl_80389E88 + fn_8015EFD0(M2C_FIELD(temp_r26_2, s32 *, 0xFC))) * lbl_80389E94);
                if ((s32) M2C_FIELD(temp_r26_2, s32 *, 0xFC) >= 0x8000) {
                    M2C_FIELD(temp_r26_2, s32 *, 0xFC) = -0x8000;
                    M2C_FIELD(temp_r27_2, u8 *, 0xF8) = (u8) (M2C_FIELD(temp_r27_2, u8 *, 0xF8) - 1);
                }
            }
            if ((u8) M2C_FIELD(arg0, u8 *, 0x120) != 0) {
                if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1)) {
                    M2C_FIELD(arg0, s32 *, 0x124) = (s32) (M2C_FIELD(arg0, s32 *, 0x124) + (lbl_80385AFC * 6));
                }
                var_f28 = lbl_80389E88 + ((lbl_80389E88 + fn_8015EFD0(M2C_FIELD(arg0, s32 *, 0x124))) * lbl_80389E94);
                if ((s32) M2C_FIELD(arg0, s32 *, 0x124) >= 0x8000) {
                    M2C_FIELD(arg0, s32 *, 0x124) = -0x8000;
                    M2C_FIELD(arg0, u8 *, 0x120) = (u8) (M2C_FIELD(arg0, u8 *, 0x120) - 1);
                }
            }
        }
        temp_r27_3 = (void *) (arg0 + temp_r22);
        if ((u8) M2C_FIELD(temp_r27_3, u8 *, 0x10C) != 0) {
            if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1)) {
                temp_r4_7 = (void *) (arg0 + (temp_r22 * 4));
                M2C_FIELD(temp_r4_7, s32 *, 0x110) = (s32) (M2C_FIELD(temp_r4_7, s32 *, 0x110) + (lbl_80385AFC * 6));
            }
            temp_r26_3 = (void *) (arg0 + (temp_r22 * 4));
            var_f27 = ((lbl_80389E88 + fn_8015EFD0(M2C_FIELD(temp_r26_3, s32 *, 0x110))) * lbl_80389E80) + lbl_80389E88;
            if ((s32) M2C_FIELD(temp_r26_3, s32 *, 0x110) >= 0x8000) {
                M2C_FIELD(temp_r26_3, s32 *, 0x110) = -0x8000;
                M2C_FIELD(temp_r27_3, u8 *, 0x10C) = (u8) (M2C_FIELD(temp_r27_3, u8 *, 0x10C) - 1);
            }
        }
        temp_r3_3 = (void *) (arg0 + temp_r22);
        M2C_FIELD(temp_r3_3, s8 *, 0xEC) = var_r20;
        M2C_FIELD(temp_r3_3, s8 *, 0xF0) = temp_r19;
        M2C_FIELD(temp_r14, u8 *, 0xF4) = (temp_r21 & 0xFF);
        if (sp40 == 1) {
            var_r17 = (int *) ((u8 *)&lbl_8025D620 + 0xB80);
        } else if (temp_r24 == 1) {
            var_r17 = (int *) ((u8 *)&lbl_8025D620 + 0x8C0);
        } else if (temp_r24 == 2) {
            var_r17 = (int *) ((u8 *)&lbl_8025D620 + 0x4C0);
        } else if (((u32) (temp_r17 - 0x18) <= 2U) || ((s32) temp_r17 == 0x1E)) {
            var_r17 = (int *) ((u8 *)&lbl_8025D620 + 0x4C0);
        } else {
            var_r17 = &lbl_8025D620;
        }
        temp_r25 = (u8 *)&lbl_8025D620 + 0x1140 + (temp_r22 * 0x10);
        temp_f31 = lbl_80389E88;
        sp44 = temp_r18 * 0x30;
        temp_r24_2 = temp_r22 * 4;
        sp50 = &lbl_802A2D20;
        sp4C = temp_r24_2 + 0xB8;
  sp48 = (u8 *)&lbl_802A2B60 + temp_r22 + 0x143;
         temp_r5_2 = (u8 *)&lbl_802A2E54 + temp_r22;
        sp54 = &lbl_802D7E38;
        sp58 = &lbl_802D7E28;
loop_179:
        if ((s32) M2C_FIELD(var_r17, s32 *, 0x38) != 0) {
            var_f26 = lbl_80389E84;
            sp28Arr[0] = temp_f31;
            var_f21 = var_f26;
            var_f20 = var_f26;
            sp28Arr[1] = temp_f31;
            var_f19 = var_f26;
            var_f25 = M2C_FIELD(var_r17, f32 *, 0x14);
            if ((sp40 == 1) && ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) == 2)) {
                var_f21 = lbl_80389E98;
            }
            temp_r0 = M2C_FIELD(var_r17, u32 *, 0x30);
            switch (temp_r0) {                      /* switch 1 */
            case 1:                                 /* switch 1 */
                fn_80104118(var_r17, &sp28Arr[0], &sp28Arr[1], &sp20);
                var_f24 = lbl_80389E9C;
                var_r16 = 3;
                break;
            case 0:                                 /* switch 1 */
                var_r16 = 4;
                var_f24 = lbl_80389E9C;
                sp20 = M2C_FIELD(sp50, s32 *, 0xC);
                break;
            case 2:                                 /* switch 1 */
                sp20 = (s32) temp_r21;
                var_r16 = 2;
                var_f24 = lbl_80389EA0;
                break;
            case 3:                                 /* switch 1 */
                sp20 = (s32) temp_r21;
                var_r16 = 2;
                var_f24 = lbl_80389EA4;
                break;
            case 4:                                 /* switch 1 */
                if (!temp_r18) {
                    var_r20 = temp_r19;
                }
                if (var_r20 == -1) {
                    var_r20 = 0;
                }
                sp20 = (s32) var_r20;
                var_r16 = 1;
                var_f24 = lbl_80389EA0;
                break;
            case 5:                                 /* switch 1 */
                if (temp_r18 == 0) {
                    var_r20 = temp_r19;
                }
                if (var_r20 == -1) {
                    var_r20 = 0;
                }
                sp20 = (s32) var_r20;
                var_f24 = lbl_80389EA0;
                var_r16 = 1;
                if (temp_r18 == 0) {
                    M2C_FIELD(var_r17, f32 *, 0x2C) = (f32) lbl_80389E84;
                } else if (temp_r18 == 2) {
                    M2C_FIELD(var_r17, f32 *, 0x2C) = (f32) lbl_80389E84;
                } else {
                    M2C_FIELD(var_r17, f32 *, 0x2C) = (f32) lbl_80389E88;
                }
                break;
            case 6:                                 /* switch 1 */
                sp20 = (s32) temp_r19;
                var_f24 = lbl_80389EA0;
                var_r16 = 1;
                if (temp_r18 == 0) {
                    M2C_FIELD(var_r17, f32 *, 0x2C) = (f32) lbl_80389E88;
                } else {
                    M2C_FIELD(var_r17, f32 *, 0x2C) = (f32) lbl_80389E84;
                }
                break;
            case 7:                                 /* switch 1 */
                var_r16 = 3;
                sp20 = M2C_FIELD(arg0 + sp4C, M2C_UNK *, 0);
                var_f24 = M2C_FIELD(var_r17, f32 *, 0x10);
                break;
            case 8:                                 /* switch 1 */
                var_r16 = 2;
                var_f24 = lbl_80389EA8;
                sp20 = M2C_FIELD(arg0, s32 *, 0x90);
                break;
            case 11:                                /* switch 1 */
                if (temp_r18 == 1) {
                    M2C_FIELD(var_r17, f32 *, 0x2C) = (f32) lbl_80389E88;
                } else {
                    M2C_FIELD(var_r17, f32 *, 0x2C) = (f32) lbl_80389EAC;
                }
                sp28Arr[1] = var_f29;
                sp28Arr[0] = var_f29;
                temp_f1 = M2C_FIELD(var_r17, f32 *, 0x14);
                temp_f3 = M2C_FIELD(var_r17, f32 *, 0x10);
                var_f19 = (((temp_f1 * var_f29) - temp_f1) * lbl_80389E80) / lbl_80389EB0;
                var_f20 = (((temp_f3 * var_f29) - temp_f3) * lbl_80389E80) / lbl_80389EB0;
                break;
            case 12:                                /* switch 1 */
                if (temp_r18 == 0) {
                    M2C_FIELD(var_r17, f32 *, 0x2C) = (f32) lbl_80389E88;
                } else {
                    M2C_FIELD(var_r17, f32 *, 0x2C) = (f32) lbl_80389EAC;
                }
                sp28Arr[1] = var_f28;
                sp28Arr[0] = var_f28;
                temp_f1_2 = M2C_FIELD(var_r17, f32 *, 0x14);
                temp_f3_2 = M2C_FIELD(var_r17, f32 *, 0x10);
                var_f19 = (((var_f28 * temp_f1_2) - temp_f1_2) * lbl_80389E80) / lbl_80389EB0;
                var_f20 = (((temp_f3_2 * var_f28) - temp_f3_2) * lbl_80389E80) / lbl_80389EB0;
                break;
            case 14:                                /* switch 1 */
                sp28Arr[0] = *((u8 *)&lbl_802234D0 + (*sp48 * 4));
                break;
            case 19:                                /* switch 1 */
                var_f25 = lbl_80389EB4 * ((f32) (s32) M2C_FIELD(sp50, f32 *, 0x10) / lbl_80389EB8);
                break;
            case 24:                                /* switch 1 */
                M2C_FIELD(var_r17, f32 *, 0x20) = (f32) M2C_FIELD(temp_r25, f32 *, 0);
                M2C_FIELD(var_r17, f32 *, 0x24) = (f32) M2C_FIELD(temp_r25, f32 *, 4);
                M2C_FIELD(var_r17, f32 *, 0x28) = (f32) M2C_FIELD(temp_r25, f32 *, 8);
                M2C_FIELD(var_r17, f32 *, 0x2C) = (f32) M2C_FIELD(temp_r25, f32 *, 0xC);
                break;
            case 25:                                /* switch 1 */
                M2C_FIELD(var_r17, f32 *, 0x20) = (f32) M2C_FIELD(temp_r25, f32 *, 0);
                M2C_FIELD(var_r17, f32 *, 0x24) = (f32) M2C_FIELD(temp_r25, f32 *, 4);
                M2C_FIELD(var_r17, f32 *, 0x28) = (f32) M2C_FIELD(temp_r25, f32 *, 8);
                M2C_FIELD(var_r17, f32 *, 0x2C) = (f32) M2C_FIELD(temp_r25, f32 *, 0xC);
                sp28Arr[1] = var_f30;
                sp28Arr[0] = var_f30;
                break;
            case 26:                                /* switch 1 */
                sp28Arr[1] = var_f30;
                sp28Arr[0] = var_f30;
                break;
            case 20:                                /* switch 1 */
                var_f26 = lbl_80389EBC;
                break;
            case 21:                                /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x14D) == 0) {
                    if (temp_r18 == 0) {
                        var_f26 = lbl_80389EC0;
                    } else if (temp_r18 == 1) {
                        var_f26 = lbl_80389E84;
                    }
                } else if (temp_r18 == 1) {
                    var_f26 = lbl_80389E84;
                }
                sp28Arr[1] = var_f29;
                sp28Arr[0] = var_f29;
                break;
            case 22:                                /* switch 1 */
                var_f26 = (f32) sp44;
                break;
            case 27:                                /* switch 1 */
                if (temp_r18 == 1) {
                    M2C_FIELD(var_r17, f32 *, 0x2C) = (f32) lbl_80389E88;
                } else {
                    M2C_FIELD(var_r17, f32 *, 0x2C) = (f32) lbl_80389E84;
                }
                break;
            case 28:                                /* switch 1 */
                if (!temp_r18) {
                    M2C_FIELD(var_r17, f32 *, 0x2C) = (f32) lbl_80389E88;
                } else {
                    M2C_FIELD(var_r17, f32 *, 0x2C) = (f32) lbl_80389E84;
                }
                break;
            case 23:                                /* switch 1 */
                sp28Arr[1] = var_f27;
                sp28Arr[0] = var_f27;
                temp_f0 = M2C_FIELD(var_r17, f32 *, 0x14);
                temp_f2 = M2C_FIELD(var_r17, f32 *, 0x10);
                var_f19 = ((temp_f0 * var_f27) - temp_f0) * lbl_80389E80;
                var_f20 = ((temp_f2 * var_f27) - temp_f2) * lbl_80389E80;
                break;
            case 33:                                /* switch 1 */
                var_f21 = lbl_80389E84;
                break;
            case 32:                                /* switch 1 */
                var_f21 = lbl_80389E84;
                break;
            case 31:                                /* switch 1 */
                var_f21 = lbl_80389E84;
                if ((fn_8001E398 != 0) && ((u8) M2C_FIELD(&lbl_802A2E54, u8 *, 7) != (u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153))) {
                    temp_r3_4 = M2C_FIELD(temp_r5_2, u8 *, 0x14);
                    if (temp_r3_4 < 3U) {
                        var_f26 = (f32) temp_r3_4 * M2C_FIELD(var_r17, f32 *, 0x10);
                    }
                }
                break;
            case 35:                                /* switch 1 */
                sp28Arr[1] = var_f27;
                sp28Arr[0] = var_f27;
                var_f26 = lbl_80389EBC;
                temp_f0_2 = M2C_FIELD(var_r17, f32 *, 0x14);
                temp_f2_2 = M2C_FIELD(var_r17, f32 *, 0x10);
                var_f19 = ((temp_f0_2 * var_f27) - temp_f0_2) * lbl_80389E80;
                var_f20 = ((temp_f2_2 * var_f27) - temp_f2_2) * lbl_80389E80;
                break;
            case 36:                                /* switch 1 */
                sp20 = (s32) temp_r21;
                var_r16 = 1;
                var_f24 = lbl_80389EA0;
                break;
            }
            temp_r0_2 = M2C_FIELD(var_r17, s32 *, 0x34);
            switch (temp_r0_2) {                    /* switch 2; irregular */
            case 0:                                 /* switch 2 */
                var_f23 = lbl_803862D8;
                var_f22 = lbl_803862DC;
                break;
            case 1:                                 /* switch 2 */
                var_f23 = lbl_803862E0;
                var_f22 = lbl_803862E4;
                break;
            }
            sp8 = sp28Arr[1];
            spC = M2C_FIELD(var_r17, f32 *, 0x20);
            sp10 = M2C_FIELD(var_r17, f32 *, 0x24);
            sp14 = M2C_FIELD(var_r17, f32 *, 0x28);
            sp18 = M2C_FIELD(var_r17, f32 *, 0x2C);
            fn_800FAE3C((M2C_FIELD(var_r17, f32 *, 0) + (var_f23 + *(sp58 + temp_r24_2))) - var_f20, (M2C_FIELD(var_r17, f32 *, 4) + (var_f21 + (var_f22 + *(sp54 + temp_r24_2)))) - var_f19, M2C_FIELD(var_r17, f32 *, 8), M2C_FIELD(var_r17, f32 *, 0x10), var_f25, var_f26, lbl_80389E84, sp28Arr[0]);
            temp_r0_3 = M2C_FIELD(var_r17, u32 *, 0x30);
            switch (temp_r0_3) {                    /* switch 3 */
            case 1:                                 /* switch 3 */
                if (sp20 != -1) {
                    fn_800FB378(temp_r23);
                }
                break;
            case 0:                                 /* switch 3 */
            case 2:                                 /* switch 3 */
            case 3:                                 /* switch 3 */
            case 5:                                 /* switch 3 */
            case 6:                                 /* switch 3 */
            case 7:                                 /* switch 3 */
                fn_800FB6B8((u32) temp_r23, (u32) sp20, var_r16, var_f24);
                break;
            case 4:                                 /* switch 3 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x14D) != 0) {
                    if (temp_r18 != 1) {
                        if (temp_r18 < 1) {

                        }
                    } else {
                        fn_800FB6B8((u32) temp_r23, (u32) sp20, var_r16, var_f24);
                    }
                } else if ((temp_r18 != 2) && (temp_r18 < 2)) {
                    if (temp_r18 < 0) {

                    } else {
                        fn_800FB6B8((u32) temp_r23, (u32) sp20, var_r16, var_f24);
                    }
                }
                break;
            case 8:                                 /* switch 3 */
                if ((u8) M2C_FIELD(arg0, u8 *, 0x94) != 0) {
                    fn_800FB6B8((u32) temp_r23, (u32) sp20, var_r16, var_f24);
                }
                break;
            case 11:                                /* switch 3 */
            case 12:                                /* switch 3 */
            case 14:                                /* switch 3 */
            case 20:                                /* switch 3 */
            case 22:                                /* switch 3 */
            case 23:                                /* switch 3 */
            case 24:                                /* switch 3 */
            case 25:                                /* switch 3 */
            case 26:                                /* switch 3 */
            case 27:                                /* switch 3 */
            case 28:                                /* switch 3 */
            case 30:                                /* switch 3 */
                fn_8016F89C((u32) temp_r23);
                break;
            case 9:                                 /* switch 3 */
            case 10:                                /* switch 3 */
            case 21:                                /* switch 3 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x14D) != 0) {
                    if (temp_r18 != 1) {
                        if (temp_r18 < 1) {

                        }
                    } else {
                        fn_8016F89C((u32) temp_r23);
                    }
                } else if ((temp_r18 != 2) && (temp_r18 < 2)) {
                    if (temp_r18 < 0) {

                    } else {
                        fn_8016F89C((u32) temp_r23);
                    }
                }
                break;
            case 29:                                /* switch 3 */
                if ((u8) M2C_FIELD(arg0, u8 *, 0x94) != 0) {
                    fn_8016F89C((u32) temp_r23);
                }
                break;
            case 19:                                /* switch 3 */
                if ((s32) M2C_FIELD(arg0, s32 *, 0x17C) != 0) {
                    fn_8016F89C((u32) temp_r23);
                }
                break;
            case 31:                                /* switch 3 */
            case 32:                                /* switch 3 */
                if ((fn_8001E398 != 0) && ((u8) M2C_FIELD(&lbl_802A2E54, u8 *, 7) != (u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153)) && ((u8) M2C_FIELD((u32) temp_r5_2, u8 *, 0x14) < 3U)) {
                    fn_8016F89C((u32) temp_r23);
                }
                break;
            case 33:                                /* switch 3 */
                if (((u8) M2C_FIELD(&lbl_802A2E54, u8 *, 5) == 7) && (temp_r22 == (s32) M2C_FIELD(arg0, u8 *, 0x95)) && (temp_r22 < 4)) {
                    fn_8016F89C((u32) temp_r23);
                }
                break;
            case 34:                                /* switch 3 */
            case 35:                                /* switch 3 */
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) && ((u8) M2C_FIELD(&lbl_802A2E54, u8 *, 4) != 0x63)) {
                    fn_8016F89C((u32) temp_r23);
                }
                break;
            case 36:                                /* switch 3 */
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) && ((u8) M2C_FIELD(&lbl_802A2E54, u8 *, 4) != 0x63)) {
                    fn_800FB6B8((u32) temp_r23, (u32) sp20, var_r16, var_f24);
                }
                break;
            }
            var_r17 += 0x40;
            goto loop_179;
        }
        if (M2C_FIELD((arg0 + (temp_r22 * 2)), s16 *, 0x130) != 0) {
            fn_800FADE0(lbl_80389EC4, lbl_80389E98, lbl_80389EC8, lbl_80389EB4, lbl_80389ECC);
            fn_800FAF2C(temp_r23, temp_r23 + 4, temp_r23 + 0x20, temp_r23 + 0x24);
            fn_8016F89C((u32) temp_r23);
        }
    }
}
