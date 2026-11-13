#include "types.h"

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8010942C(M2C_UNK);

extern "C" u32 saved_reg_lr;

s32 fn_8010942C(u32);                               /* extern */
extern "C" void fn_8001E398();
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2E54;
extern "C" f32 lbl_80385B00;
extern "C" f32 lbl_80385B08;
extern "C" const f32 lbl_8038A21C;
extern "C" const f32 lbl_8038A220;
extern "C" const f32 lbl_8038A224;
extern "C" f32 lbl_8038A22C;
extern "C" f32 lbl_8038A240;
extern "C" const f32 lbl_8038A258;
extern "C" const f32 lbl_8038A25C;
extern "C" const f32 lbl_8038A260;
extern "C" const f32 lbl_8038A264;
extern "C" f32 lbl_8038A268;
extern "C" f32 lbl_8038A26C;
extern "C" f32 lbl_8038A270;
extern "C" const f32 lbl_8038A274;
extern "C" const f32 lbl_8038A278;
extern "C" const f32 lbl_8038A27C;
extern "C" const f32 lbl_8038A280;

extern "C" M2C_UNK fn_80031848(...);
extern "C" M2C_UNK fn_80091A44(...);
extern "C" M2C_UNK fn_800317AC(...);
extern "C" u32 fn_8010CF7C(u32 arg0) {
    M2C_UNK *var_r27;
    M2C_UNK *var_r30;
    M2C_UNK *var_r31;
    f32 var_f1;
    f32 var_f1_10;
    f32 var_f1_11;
    f32 var_f1_12;
    f32 var_f1_2;
    f32 var_f1_3;
    f32 var_f1_4;
    f32 var_f1_5;
    f32 var_f1_6;
    f32 var_f1_7;
    f32 var_f1_8;
    f32 var_f1_9;
    s32 var_r25;
    u32 temp_r24;
    u32 temp_r3;
    u32 temp_ret;
    u32 var_r22;
    u32 var_r26;
    u32 var_r29;
    u32 var_r3;
    u8 temp_r0;
    void *temp_r27;
    u8 *temp_r5;

    var_r3 = arg0;
    temp_r24 = var_r3;
    var_r25 = 0;
    var_r31 = &lbl_802A2B60;
    var_r26 = 0;
    var_r30 = &lbl_802A2E54;
    var_r29 = temp_r24;
    do {
        if ((s8) M2C_FIELD(var_r31, u8 *, 0x17) != 0) {
            if (&fn_8001E398 != NULL) {
                var_r27 = &lbl_802A2E54;
                var_r22 = 0;
                do {
                    var_r3 = (u32) M2C_FIELD(var_r30, u8 *, 0x14);
                    if (var_r3 == (u8) M2C_FIELD(var_r27, u8 *, 0x14)) {
                        var_r3 = fn_8010942C(var_r22);
                        if ((s32) var_r3 == 1) {
                            var_r25 += 1;
                        }
                    }
                    var_r22 += 1;
                    var_r27 += 1;
                } while ((s32) var_r22 < 4);
                if (var_r25 == 0) {
                    if (((u8) M2C_FIELD(var_r30, u8 *, 0x14) == (u8) M2C_FIELD(&lbl_802A2E54, u8 *, 0x14)) && ((s8) M2C_FIELD(temp_r24, u8 *, 0x90) == 0)) {
                        M2C_FIELD(temp_r24, u8 *, 0x90) = 1U;
                    }
                    temp_r5 = (u8 *)&lbl_802A2E54 + 1;
                    if (((u8) M2C_FIELD(var_r30, u8 *, 0x14) == (u8) M2C_FIELD(&lbl_802A2E54, u8 *, 0x15)) && ((s8) M2C_FIELD(temp_r24, u8 *, 0x91) == 0)) {
                        M2C_FIELD(temp_r24, u8 *, 0x91) = 1U;
                    }
                    if (((u8) M2C_FIELD(var_r30, u8 *, 0x14) == (u8) M2C_FIELD(temp_r5, u8 *, 0x15)) && ((s8) M2C_FIELD(temp_r24, u8 *, 0x92) == 0)) {
                        M2C_FIELD(temp_r24, u8 *, 0x92) = 1U;
                    }
                    var_r3 = (u32) M2C_FIELD((temp_r5 + 1), u8 *, 0x15);
                    if ((u8) M2C_FIELD(var_r30, u8 *, 0x14) == var_r3) {
                        var_r3 = (u32) (s8) M2C_FIELD(temp_r24, u8 *, 0x93);
                        if (var_r3 == 0) {
                            M2C_FIELD(temp_r24, u8 *, 0x93) = 1U;
                        }
                    }
                }
            } else {
                var_r3 = fn_8010942C(var_r26);
                if ((s32) var_r3 == 0) {
                    var_r3 = var_r26 + 0x90;
                    if ((s8) M2C_FIELD(temp_r24 + var_r3, M2C_UNK *, 0) == 0) {
                        M2C_FIELD(temp_r24 + var_r3, M2C_UNK *, 0) = 1;
                    }
                }
            }
        }
  temp_r0 = M2C_FIELD(temp_r27, u8 *, 0x90);
         temp_r27 = (void *) (temp_r24 + var_r26);
        switch ((s8) temp_r0) {                     /* irregular */
        case 1:
            M2C_FIELD(var_r29, f32 *, 0xB4) = (f32) lbl_8038A21C;
            M2C_FIELD(var_r29, f32 *, 0xC4) = (f32) lbl_8038A258;
            M2C_FIELD(var_r29, f32 *, 0xD4) = (f32) lbl_8038A21C;
            M2C_FIELD(var_r29, f32 *, 0xE4) = (f32) lbl_8038A224;
            M2C_FIELD(var_r29, f32 *, 0xF4) = (f32) lbl_8038A22C;
            M2C_FIELD(var_r29, f32 *, 0x104) = (f32) lbl_8038A21C;
            M2C_FIELD(var_r29, f32 *, 0x114) = (f32) lbl_8038A21C;
            M2C_FIELD(var_r29, f32 *, 0x124) = (f32) lbl_8038A224;
            M2C_FIELD(var_r29, f32 *, 0x134) = (f32) lbl_8038A21C;
            M2C_FIELD(var_r29, f32 *, 0x144) = (f32) lbl_8038A25C;
            M2C_FIELD(var_r29, f32 *, 0x154) = (f32) lbl_8038A260;
            M2C_FIELD(var_r29, f32 *, 0x164) = (f32) lbl_8038A220;
            M2C_FIELD(var_r29, f32 *, 0x174) = (f32) lbl_8038A264;
            M2C_FIELD(var_r29, f32 *, 0x184) = (f32) lbl_8038A268;
            M2C_FIELD(temp_r27, u8 *, 0x1A4) = 0U;
            M2C_FIELD(var_r29, f32 *, 0x194) = (f32) lbl_8038A21C;
            M2C_FIELD(temp_r27, u8 *, 0x90) = (u8) (M2C_FIELD(temp_r27, u8 *, 0x90) + 1);
            /* fallthrough */
        case 2:
            M2C_FIELD(var_r29, f32 *, 0xB4) = M2C_BITWISE(f32, fn_800317AC(0x898U, M2C_FIELD(var_r29, f32 *, 0xB4), lbl_8038A21C, lbl_8038A220, ((s32)0), ((s32)0), ((s32)0)));
            M2C_FIELD(var_r29, f32 *, 0xC4) = M2C_BITWISE(f32, fn_800317AC(0x898U, M2C_FIELD(var_r29, f32 *, 0xC4), lbl_8038A21C, lbl_8038A220, ((s32)0), ((s32)0), ((s32)0)));
            M2C_FIELD(var_r29, f32 *, 0xD4) = M2C_BITWISE(f32, fn_800317AC(0x898U, M2C_FIELD(var_r29, f32 *, 0xD4), lbl_8038A21C, lbl_8038A220, ((s32)0), ((s32)0), ((s32)0)));
            temp_ret = fn_800317AC(0x898U, M2C_FIELD(var_r29, f32 *, 0xE4), lbl_8038A26C, lbl_8038A220, ((s32)0), ((s32)0), ((s32)0));
            var_r3 = temp_ret;
            M2C_FIELD(var_r29, f32 *, 0xE4) = M2C_BITWISE(f32, temp_ret);
            if ((lbl_8038A21C == M2C_FIELD(var_r29, f32 *, 0xB4)) && (lbl_8038A21C == M2C_FIELD(var_r29, f32 *, 0xC4)) && (lbl_8038A21C == M2C_FIELD(var_r29, f32 *, 0xD4)) && (lbl_8038A26C == M2C_FIELD(var_r29, f32 *, 0xE4))) {
                fn_80091A44(var_r26, 0x9FU, 0U, 0U, 0U, lbl_8038A220, lbl_8038A21C, ((s32)0), ((s32)0));
                var_r3 = (u32) M2C_FIELD(temp_r27, u8 *, 0x90);
                M2C_FIELD(temp_r27, u8 *, 0x90) = (u8) (var_r3 + 1);
            }
            break;
        case 3:
            M2C_FIELD(var_r29, f32 *, 0x194) = (f32) (M2C_FIELD(var_r29, f32 *, 0x194) + lbl_80385B08);
            ((s32)0);
            if (M2C_FIELD(var_r29, f32 *, 0x194) == lbl_8038A270) {
                M2C_FIELD(var_r29, f32 *, 0x134) = (f32) ((lbl_8038A274 * lbl_80385B08) + M2C_FIELD(var_r29, f32 *, 0x134));
                M2C_FIELD(var_r29, f32 *, 0x144) = (f32) ((lbl_8038A274 * lbl_80385B08) + M2C_FIELD(var_r29, f32 *, 0x144));
                M2C_FIELD(var_r29, f32 *, 0x154) = (f32) ((lbl_8038A274 * lbl_80385B08) + M2C_FIELD(var_r29, f32 *, 0x154));
                M2C_FIELD(var_r29, f32 *, 0x164) = (f32) -((lbl_8038A274 * lbl_80385B08) - M2C_FIELD(var_r29, f32 *, 0x164));
                M2C_FIELD(var_r29, f32 *, 0x174) = (f32) -((lbl_8038A274 * lbl_80385B08) - M2C_FIELD(var_r29, f32 *, 0x174));
                M2C_FIELD(var_r29, f32 *, 0x184) = (f32) -((lbl_8038A274 * lbl_80385B08) - M2C_FIELD(var_r29, f32 *, 0x184));
                var_f1 = M2C_FIELD(var_r29, f32 *, 0x134);
                ((s32)0);
                if (var_f1 == lbl_8038A220) {
                    var_f1 -= lbl_8038A220;
                }
                M2C_FIELD(var_r29, f32 *, 0x134) = var_f1;
                var_f1_2 = M2C_FIELD(var_r29, f32 *, 0x144);
                ((s32)0);
                if (var_f1_2 == lbl_8038A220) {
                    var_f1_2 -= lbl_8038A220;
                }
                M2C_FIELD(var_r29, f32 *, 0x144) = var_f1_2;
                var_f1_3 = M2C_FIELD(var_r29, f32 *, 0x154);
                ((s32)0);
                if (var_f1_3 == lbl_8038A220) {
                    var_f1_3 -= lbl_8038A220;
                }
                M2C_FIELD(var_r29, f32 *, 0x154) = var_f1_3;
                var_f1_4 = M2C_FIELD(var_r29, f32 *, 0x164);
                ((s32)0);
                if (var_f1_4 == lbl_8038A21C) {
                    var_f1_4 += lbl_8038A220;
                }
                M2C_FIELD(var_r29, f32 *, 0x164) = var_f1_4;
                var_f1_5 = M2C_FIELD(var_r29, f32 *, 0x174);
                ((s32)0);
                if (var_f1_5 == lbl_8038A21C) {
                    var_f1_5 += lbl_8038A220;
                }
                M2C_FIELD(var_r29, f32 *, 0x174) = var_f1_5;
                var_f1_6 = M2C_FIELD(var_r29, f32 *, 0x184);
                ((s32)0);
                if (var_f1_6 == lbl_8038A21C) {
                    var_f1_6 += lbl_8038A220;
                }
                M2C_FIELD(var_r29, f32 *, 0x184) = var_f1_6;
            }
            M2C_FIELD(var_r29, f32 *, 0xF4) = (f32) fn_80031848((u32) (s32) M2C_FIELD(var_r29, f32 *, 0xF4), 4U, 0x44CU, 1U);
            M2C_FIELD(var_r29, f32 *, 0x104) = (f32) fn_80031848((u32) (s32) M2C_FIELD(var_r29, f32 *, 0x104), 0U, 0x44CU, 1U);
            M2C_FIELD(var_r29, f32 *, 0x114) = (f32) fn_80031848((u32) (s32) M2C_FIELD(var_r29, f32 *, 0x114), 0x13CU, 0x44CU, 1U);
            /* add `extern f32 fn_80031848(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_r3 = fn_80031848((u32) (s32) M2C_FIELD(var_r29, f32 *, 0x124), 0xE0U, 0x44CU, 1U);
            var_r3 = temp_r3 ^ 0x80000000;
            M2C_FIELD(var_r29, f32 *, 0x124) = (f32) temp_r3;
            if ((lbl_8038A278 == M2C_FIELD(var_r29, f32 *, 0xF4)) && (lbl_8038A21C == M2C_FIELD(var_r29, f32 *, 0x104)) && (lbl_8038A27C == M2C_FIELD(var_r29, f32 *, 0x114)) && (lbl_8038A224 == M2C_FIELD(var_r29, f32 *, 0x124))) {
                var_r3 = (u32) M2C_FIELD(temp_r27, u8 *, 0x90);
                M2C_FIELD(temp_r27, u8 *, 0x90) = (u8) (var_r3 + 1);
            }
            break;
        case 4:
            M2C_FIELD(var_r29, f32 *, 0x134) = (f32) ((lbl_8038A274 * lbl_80385B08) + M2C_FIELD(var_r29, f32 *, 0x134));
            M2C_FIELD(var_r29, f32 *, 0x144) = (f32) ((lbl_8038A274 * lbl_80385B08) + M2C_FIELD(var_r29, f32 *, 0x144));
            M2C_FIELD(var_r29, f32 *, 0x154) = (f32) ((lbl_8038A274 * lbl_80385B08) + M2C_FIELD(var_r29, f32 *, 0x154));
            M2C_FIELD(var_r29, f32 *, 0x164) = (f32) -((lbl_8038A274 * lbl_80385B08) - M2C_FIELD(var_r29, f32 *, 0x164));
            M2C_FIELD(var_r29, f32 *, 0x174) = (f32) -((lbl_8038A274 * lbl_80385B08) - M2C_FIELD(var_r29, f32 *, 0x174));
            M2C_FIELD(var_r29, f32 *, 0x184) = (f32) -((lbl_8038A274 * lbl_80385B08) - M2C_FIELD(var_r29, f32 *, 0x184));
            M2C_FIELD(var_r29, f32 *, 0x194) = (f32) (M2C_FIELD(var_r29, f32 *, 0x194) + lbl_80385B08);
            ((s32)0);
            if (M2C_FIELD(var_r29, f32 *, 0x194) == lbl_8038A274) {
                ((s32)0);
                if (M2C_FIELD(var_r29, f32 *, 0x134) == lbl_8038A220) {
                    var_r3 = (u32) M2C_FIELD(temp_r27, u8 *, 0x1A4);
                    M2C_FIELD(temp_r27, u8 *, 0x1A4) = (u8) (var_r3 + 1);
                    M2C_FIELD(var_r29, f32 *, 0x134) = (f32) lbl_8038A21C;
                }
                ((s32)0);
                if (M2C_FIELD(var_r29, f32 *, 0x144) == lbl_8038A220) {
                    var_r3 = (u32) M2C_FIELD(temp_r27, u8 *, 0x1A4);
                    M2C_FIELD(temp_r27, u8 *, 0x1A4) = (u8) (var_r3 + 1);
                    M2C_FIELD(var_r29, f32 *, 0x144) = (f32) lbl_8038A21C;
                }
                ((s32)0);
                if (M2C_FIELD(var_r29, f32 *, 0x154) == lbl_8038A220) {
                    var_r3 = (u32) M2C_FIELD(temp_r27, u8 *, 0x1A4);
                    M2C_FIELD(temp_r27, u8 *, 0x1A4) = (u8) (var_r3 + 1);
                    M2C_FIELD(var_r29, f32 *, 0x154) = (f32) lbl_8038A21C;
                }
                if ((s8) M2C_FIELD(temp_r27, u8 *, 0x1A4) >= 3) {
                    var_r3 = (u32) M2C_FIELD(temp_r27, u8 *, 0x90);
                    M2C_FIELD(temp_r27, u8 *, 0x90) = (u8) (var_r3 + 1);
                }
            } else {
                var_f1_7 = M2C_FIELD(var_r29, f32 *, 0x134);
                ((s32)0);
                if (var_f1_7 == lbl_8038A220) {
                    var_f1_7 -= lbl_8038A220;
                }
                M2C_FIELD(var_r29, f32 *, 0x134) = var_f1_7;
                var_f1_8 = M2C_FIELD(var_r29, f32 *, 0x144);
                ((s32)0);
                if (var_f1_8 == lbl_8038A220) {
                    var_f1_8 -= lbl_8038A220;
                }
                M2C_FIELD(var_r29, f32 *, 0x144) = var_f1_8;
                var_f1_9 = M2C_FIELD(var_r29, f32 *, 0x154);
                ((s32)0);
                if (var_f1_9 == lbl_8038A220) {
                    var_f1_9 -= lbl_8038A220;
                }
                M2C_FIELD(var_r29, f32 *, 0x154) = var_f1_9;
                var_f1_10 = M2C_FIELD(var_r29, f32 *, 0x164);
                ((s32)0);
                if (var_f1_10 == lbl_8038A21C) {
                    var_f1_10 += lbl_8038A220;
                }
                M2C_FIELD(var_r29, f32 *, 0x164) = var_f1_10;
                var_f1_11 = M2C_FIELD(var_r29, f32 *, 0x174);
                ((s32)0);
                if (var_f1_11 == lbl_8038A21C) {
                    var_f1_11 += lbl_8038A220;
                }
                M2C_FIELD(var_r29, f32 *, 0x174) = var_f1_11;
                var_f1_12 = M2C_FIELD(var_r29, f32 *, 0x184);
                ((s32)0);
                if (var_f1_12 == lbl_8038A21C) {
                    var_f1_12 += lbl_8038A220;
                }
                M2C_FIELD(var_r29, f32 *, 0x184) = var_f1_12;
            }
            break;
        case 5:
            M2C_FIELD(var_r29, f32 *, 0xF4) = (f32) -((lbl_8038A240 * lbl_80385B00) - M2C_FIELD(var_r29, f32 *, 0xF4));
            M2C_FIELD(var_r29, f32 *, 0x114) = (f32) ((lbl_8038A240 * lbl_80385B00) + M2C_FIELD(var_r29, f32 *, 0x114));
            M2C_FIELD(var_r29, f32 *, 0xC4) = (f32) -((lbl_8038A280 * lbl_80385B00) - M2C_FIELD(var_r29, f32 *, 0xC4));
            M2C_FIELD(var_r29, f32 *, 0xE4) = (f32) ((lbl_8038A280 * lbl_80385B00) + M2C_FIELD(var_r29, f32 *, 0xE4));
            ((s32)0);
            if (M2C_FIELD(var_r29, f32 *, 0xB4) == lbl_8038A258) {
                M2C_FIELD(temp_r27, u8 *, 0x90) = 0U;
            }
            break;
        }
        var_r26 += 1;
        var_r30 += 1;
        var_r29 += 4;
        var_r31 += 0x48;
    } while ((s32) var_r26 < 4);
    return var_r3;
}
