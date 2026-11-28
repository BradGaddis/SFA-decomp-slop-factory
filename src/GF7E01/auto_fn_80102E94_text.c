#include "types.h"

extern void fn_800FAF2C(void *a, void *b, void *c, void *d);
extern void fn_80104118(void *a, f32 *b, f32 *c, s32 *d);
extern void fn_800FAE3C(void *a, s32 b, s32 c, s32 d, s32 e,
                        f32, f32, f32, f32, f32, f32, f32, f32,
                        f32, f32, f32, f32, f32);
extern void fn_800FADE0(void *a, s32 b, u32 c, f32, f32, f32, f32, f32);
extern void fn_800FB378(void *a, s32 b, s32 c, s32 d, f32 e);
extern void fn_800FB6B8(void *a, s32 b, s32 c, f32 d);
extern void fn_8016F89C(void *a);
extern void fn_8001E398();
extern f32 fn_8015EFD0(s32 x);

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

void fn_80102E94(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    void *temp_r5_2;
    u8 *cfg;
    void *temp_r27;
    void *temp_r27_2;
    void *temp_r27_3;
    void *temp_r26;
    void *temp_r26_2;
    void *temp_r26_3;
    u8 temp_r24;
    s32 temp_r23;
    s32 temp_r22;
    s32 temp_r21;
    s32 var_r20;
    s32 temp_r19;
    s32 temp_r18;
    u8 temp_r17;
    M2C_UNK *var_r17;
    u32 var_r16;
    void *temp_r14;
    f32 *sp58;
    f32 *sp54;
    M2C_UNK *sp50;
    s32 sp4C;
    u8 *sp48;
    s32 sp44;
    s32 sp40;
    f32 sp28;
    f32 sp24;
    s32 sp20;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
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
    void *temp_r3_3;
    s32 temp_r5;
    s32 temp_r7;
    s8 temp_188;
    u32 temp_r0;
    u32 temp_r0_3;
    u32 temp_r4;
    u8 temp_r3_4;
    void *temp_r25;
    void *temp_r3;
    u32 ml;
    void *temp_r3_2;
    s32 temp_r24_2;
    void *temp_r4_2;
    void *temp_r4_3;
    void *temp_r4_4;
    void *temp_r4_5;
    void *temp_r4_6;
    void *temp_r4_7;
    void *temp_r6;

  var_f30 = lbl_80389E88;
     temp_r22 = lbl_80385B14;
    temp_188 = (s8) M2C_FIELD((u8 *) arg0, u8 *, temp_r22 + 0x188);
    temp_r23 = arg0 + 0x40;
    cfg = (u8 *) &lbl_802A2B60;
    var_f29 = var_f30;
    temp_r17 = cfg[0x13C];
    sp40 = (s32) cfg[0x13D];
    temp_r3 = (u8 *) cfg + (temp_r22 * 0x48);
    temp_r21 = (s32) M2C_FIELD(temp_r3, s8 *, 0x15);
    var_f28 = var_f30;
    var_r20 = (s32) M2C_FIELD(temp_r3, s8 *, 0xB);
    temp_r19 = (s32) M2C_FIELD(temp_r3, s8 *, 0xE);
    var_f27 = var_f30;
    temp_r18 = (s32) M2C_FIELD(temp_r3, s8 *, 0x13);
    temp_r7 = (s32) M2C_FIELD(temp_r3, s8 *, 0x17);
    temp_r24 = cfg[0x13F];
    ml = (u32) &lbl_8025D620;
    temp_r25 = (void *) ml;
    if ((temp_188 != 0) && ((sp40 != 1) || (M2C_FIELD(cfg, u8 *, 0x168) == 0)) && !(M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 0x10) && (temp_r22 < 4)) {
        if (sp40 == 1) {
            temp_r5 = temp_r22 * 4;
            temp_r6 = (void *) (arg0 + temp_r5);
            temp_r4 = M2C_FIELD(temp_r6, u32 *, 0xA8);
            if (temp_r4 != 0U) {
                M2C_FIELD(temp_r6, s32 *, 0xB8) = (s32) (M2C_FIELD(temp_r6, s32 *, 0xB8) + temp_r4);
                M2C_FIELD(temp_r6, u32 *, 0xA8) = 0U;
            }
            if (temp_r7 != 0) {
                if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1)) {
                    temp_r4_2 = (void *) (arg0 + temp_r5);
                    M2C_FIELD(temp_r4_2, s32 *, 0xDC) = (s32) (M2C_FIELD(temp_r4_2, s32 *, 0xDC) + (lbl_80385AFC * 5));
                }
                { u8 *p = (u8 *) arg0; p += temp_r5; var_f30 = ((lbl_80389E88 + fn_8015EFD0(M2C_FIELD(p, s32 *, 0xDC))) * lbl_80389E94) + lbl_80389E88; }
            } else {
                temp_r4_2 = (void *) (arg0 + temp_r5);
                M2C_FIELD(temp_r4_2, s32 *, 0xDC) = -0x8000;
            }
        }
        if ((u8) cfg[0x13D] == 1) {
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
        if ((u8) cfg[0x13D] == 1) {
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
                temp_f1_3 = (lbl_80389E88 + fn_8015EFD0(M2C_FIELD(temp_r26_2, s32 *, 0xFC))) * lbl_80389E94;
                var_f29 = lbl_80389E88 + temp_f1_3;
                if ((s32) M2C_FIELD(temp_r26_2, s32 *, 0xFC) >= 0x8000) {
                    M2C_FIELD(temp_r26_2, s32 *, 0xFC) = -0x8000;
                    M2C_FIELD(temp_r27_2, u8 *, 0xF8) = (u8) (M2C_FIELD(temp_r27_2, u8 *, 0xF8) - 1);
                }
            }
            if ((u8) M2C_FIELD(arg0, u8 *, 0x120) != 0) {
                if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1)) {
                    M2C_FIELD(arg0, s32 *, 0x124) = (s32) (M2C_FIELD(arg0, s32 *, 0x124) + (lbl_80385AFC * 6));
                }
                temp_f1_4 = (lbl_80389E88 + fn_8015EFD0(M2C_FIELD(arg0, s32 *, 0x124))) * lbl_80389E94;
                var_f28 = lbl_80389E88 + temp_f1_4;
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
        M2C_FIELD(temp_r14, u8 *, 0xF4) = temp_r21;
        if (sp40 == 1) {
            var_r17 = (int *) ((u8 *) temp_r25 + 0xB80);
        } else if (temp_r24 == 1) {
            var_r17 = (int *) ((u8 *) temp_r25 + 0x8C0);
        } else if (temp_r24 == 2) {
            var_r17 = (int *) ((u8 *) temp_r25 + 0x4C0);
        } else if (((u32) (temp_r17 - 0x18) <= 2U) || ((s32) temp_r17 == 0x1E)) {
            var_r17 = (int *) ((u8 *) temp_r25 + 0x4C0);
        } else {
            var_r17 = (int *) ((u8 *) ml + 0);
        }
        { u8 *p = (u8 *) ml; p += temp_r22 * 0x10; p += 0x1140; ml = (u32) p; }
        temp_f31 = lbl_80389E88;
        sp44 = temp_r18 * 0x30;
        temp_r24_2 = temp_r22 * 4;
        sp50 = &lbl_802A2D20;
        sp4C = temp_r24_2 + 0xB8;
        sp48 = (u8 *)&lbl_802A2B60 + temp_r22 + 0x143;
         temp_r5_2 = (u8 *)&lbl_802A2E54 + temp_r22;
        sp54 = (f32 *)&lbl_802D7E38;
        sp58 = (f32 *)&lbl_802D7E28;
        while ((s32) M2C_FIELD(var_r17, s32 *, 0x38) != 0) {
            var_f26 = lbl_80389E84;
            sp28 = temp_f31;
            var_f21 = var_f26;
            var_f20 = var_f26;
            sp24 = temp_f31;
            var_f19 = var_f26;
            var_f25 = M2C_FIELD(var_r17, f32 *, 0x14);
            if ((sp40 == 1) && ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) == 2)) {
                var_f21 = lbl_80389E98;
            }
            temp_r0 = M2C_FIELD(var_r17, u32 *, 0x30);
            switch (temp_r0) {                      /* switch 1 */
            case 1:                                 /* switch 1 */
                fn_80104118(var_r17, &sp28, &sp24, &sp20);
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
                sp24 = var_f29;
                sp28 = var_f29;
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
                sp24 = var_f28;
                sp28 = var_f28;
                temp_f1_2 = M2C_FIELD(var_r17, f32 *, 0x14);
                temp_f3_2 = M2C_FIELD(var_r17, f32 *, 0x10);
                var_f19 = (((var_f28 * temp_f1_2) - temp_f1_2) * lbl_80389E80) / lbl_80389EB0;
                var_f20 = (((temp_f3_2 * var_f28) - temp_f3_2) * lbl_80389E80) / lbl_80389EB0;
                break;
            case 14:                                /* switch 1 */
                sp28 = ((f32 *)&lbl_802234D0)[*(u8 *)sp48];
                break;
            case 19:                                /* switch 1 */
                var_f25 = lbl_80389EB4 * ((f32) (s32) M2C_FIELD(sp50, f32 *, 0x10) / lbl_80389EB8);
                break;
            case 24:                                /* switch 1 */
                M2C_FIELD(var_r17, f32 *, 0x20) = (f32) M2C_FIELD(ml, f32 *, 0);
                M2C_FIELD(var_r17, f32 *, 0x24) = (f32) M2C_FIELD(ml, f32 *, 4);
                M2C_FIELD(var_r17, f32 *, 0x28) = (f32) M2C_FIELD(ml, f32 *, 8);
                M2C_FIELD(var_r17, f32 *, 0x2C) = (f32) M2C_FIELD(ml, f32 *, 0xC);
                break;
            case 25:                                /* switch 1 */
                M2C_FIELD(var_r17, f32 *, 0x20) = (f32) M2C_FIELD(ml, f32 *, 0);
                M2C_FIELD(var_r17, f32 *, 0x24) = (f32) M2C_FIELD(ml, f32 *, 4);
                M2C_FIELD(var_r17, f32 *, 0x28) = (f32) M2C_FIELD(ml, f32 *, 8);
                M2C_FIELD(var_r17, f32 *, 0x2C) = (f32) M2C_FIELD(ml, f32 *, 0xC);
                sp24 = var_f30;
                sp28 = var_f30;
                break;
            case 26:                                /* switch 1 */
                sp24 = var_f30;
                sp28 = var_f30;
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
                sp24 = var_f29;
                sp28 = var_f29;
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
                sp24 = var_f27;
                sp28 = var_f27;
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
                sp24 = var_f27;
                sp28 = var_f27;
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
            fn_800FAE3C((void *) temp_r23, (s32) M2C_FIELD(var_r17, s32 *, 0x18), (s32) M2C_FIELD(var_r17, s32 *, 0x38), (s32) M2C_FIELD(var_r17, s32 *, 0xC), 0x1020004,
                (M2C_FIELD(var_r17, f32 *, 0) + (var_f23 + sp58[temp_r22])) - var_f20,
                (M2C_FIELD(var_r17, f32 *, 4) + (var_f21 + (var_f22 + sp54[temp_r22]))) - var_f19,
                M2C_FIELD(var_r17, f32 *, 8), M2C_FIELD(var_r17, f32 *, 0x10),
                var_f25, var_f26, lbl_80389E84, sp28,
                sp24, M2C_FIELD(var_r17, f32 *, 0x20), M2C_FIELD(var_r17, f32 *, 0x24),
                M2C_FIELD(var_r17, f32 *, 0x28), M2C_FIELD(var_r17, f32 *, 0x2C));
            temp_r0_3 = M2C_FIELD(var_r17, u32 *, 0x30);
            switch (temp_r0_3) {                    /* switch 3 */
            case 1:                                 /* switch 3 */
                if (sp20 != -1) {
                    fn_800FB378((void *) temp_r23, sp20, var_r16, M2C_FIELD(var_r17, s32 *, 0xC), var_f24);
                }
                break;
            case 0:                                 /* switch 3 */
            case 2:                                 /* switch 3 */
            case 3:                                 /* switch 3 */
            case 5:                                 /* switch 3 */
            case 6:                                 /* switch 3 */
            case 7:                                 /* switch 3 */
                fn_800FB6B8((void *) temp_r23, sp20, var_r16, var_f24);
                break;
            case 4:                                 /* switch 3 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x14D) != 0) {
                    switch (temp_r18) {
                    case 0: break;
                    case 1:
                        fn_800FB6B8((void *) temp_r23, sp20, var_r16, var_f24);
                        break;
                    case 2: break;
                    }
                } else {
                    switch (temp_r18) {
                    case 2: break;
                    case 0:
                    case 1:
                        fn_800FB6B8((void *) temp_r23, sp20, var_r16, var_f24);
                        break;
                    }
                }
                break;
            case 8:                                 /* switch 3 */
                if ((u8) M2C_FIELD(arg0, u8 *, 0x94) != 0) {
                    fn_800FB6B8((void *) temp_r23, sp20, var_r16, var_f24);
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
                fn_8016F89C((void *) temp_r23);
                break;
            case 9:                                 /* switch 3 */
            case 10:                                /* switch 3 */
            case 21:                                /* switch 3 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x14D) != 0) {
                    switch (temp_r18) {
                    case 0: break;
                    case 1:
                        fn_8016F89C((void *) temp_r23);
                        break;
                    case 2: break;
                    }
                } else {
                    switch (temp_r18) {
                    case 2: break;
                    case 0:
                    case 1:
                        fn_8016F89C((void *) temp_r23);
                        break;
                    }
                }
                break;
            case 29:                                /* switch 3 */
                if ((u8) M2C_FIELD(arg0, u8 *, 0x94) != 0) {
                    fn_8016F89C((void *) temp_r23);
                }
                break;
            case 19:                                /* switch 3 */
                if ((s32) M2C_FIELD(arg0, s32 *, 0x17C) != 0) {
                    fn_8016F89C((void *) temp_r23);
                }
                break;
            case 31:                                /* switch 3 */
            case 32:                                /* switch 3 */
                if ((fn_8001E398 != 0) && ((u8) M2C_FIELD(&lbl_802A2E54, u8 *, 7) != (u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153)) && ((u8) M2C_FIELD((u32) temp_r5_2, u8 *, 0x14) < 3U)) {
                    fn_8016F89C((void *) temp_r23);
                }
                break;
            case 33:                                /* switch 3 */
                if (((u8) M2C_FIELD(&lbl_802A2E54, u8 *, 5) == 7) && (temp_r22 == (s32) M2C_FIELD(arg0, u8 *, 0x95)) && (temp_r22 < 4)) {
                    fn_8016F89C((void *) temp_r23);
                }
                break;
            case 34:                                /* switch 3 */
            case 35:                                /* switch 3 */
                if ((cfg[0x13D] == 1) && ((u8) M2C_FIELD(&lbl_802A2E54, u8 *, 4) != 0x63)) {
                    fn_8016F89C((void *) temp_r23);
                }
                break;
            case 36:                                /* switch 3 */
                if ((cfg[0x13D] == 1) && ((u8) M2C_FIELD(&lbl_802A2E54, u8 *, 4) != 0x63)) {
                    fn_800FB6B8((void *) temp_r23, sp20, var_r16, var_f24);
                }
                break;
            }
            var_r17 = (M2C_UNK *) ((u8 *) var_r17 + 0x40);
        }
        if (((s16 *) ((u8 *) arg0 + 0x130))[temp_r22] != 0) {
            fn_800FADE0((void *) temp_r23, 4, 0x10002F86, lbl_80389EC4, lbl_80389E98, lbl_80389EC8, lbl_80389EB4, lbl_80389ECC);
            fn_800FAF2C((void *) temp_r23, (void *)(temp_r23 + 4), (void *)(temp_r23 + 0x20), (void *)(temp_r23 + 0x24));
            fn_8016F89C((void *) temp_r23);
        }
    }
}
