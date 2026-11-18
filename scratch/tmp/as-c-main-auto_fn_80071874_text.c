#include "types.h"

M2C_UNK fn_80014854(void *);                        /* extern */
M2C_UNK fn_80067EA4();                              /* extern */
M2C_UNK fn_80071F6C(void *);                        /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8029B2F0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B8A00;
extern s32 lbl_80385194;
extern const f32 lbl_80385B00;
extern s32 lbl_80385C00;
extern f32 lbl_80385D94;
extern s16 lbl_80385D98;
extern s16 lbl_80385DC8;
extern s32 lbl_80385DCC;
extern u8 *lbl_80385DD0;
extern f32 lbl_80385DD4;
extern f32 lbl_80385DD8;
extern const f32 lbl_80385DE0;
extern f32 lbl_80385DE8;
extern s32 lbl_80385E3C;
extern s32 lbl_80385E40;
extern s16 lbl_80385E68;
extern f32 lbl_80387DE8;
extern const f32 lbl_80387DEC;
extern const f32 lbl_80387DFC;
extern const f32 lbl_80387E14;
extern f32 lbl_80387E28;
extern const f64 lbl_80387E30;
extern const f64 lbl_80387E38;
extern f32 lbl_80387E44;
extern f32 lbl_80387EB8;
extern const f32 lbl_80387F4C;
extern f32 lbl_80387FBC;
extern const f32 lbl_80387FC0;
extern const f32 lbl_80387FC4;

extern M2C_UNK fn_800139B8(...);
extern M2C_UNK fn_80067DF4(...);
extern M2C_UNK fabs(...);
extern M2C_UNK fn_8015F068(...);
extern M2C_UNK fn_80076DC0(...);
extern M2C_UNK fn_80077084(...);
extern M2C_UNK fn_80074800(...);
u32 fn_80071874(f32 farg0, f32 farg1) {
    M2C_UNK *var_r21_3;
    f32 *var_r22_3;
    f32 *var_r23_3;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f23;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    s32 var_r22;
    f64 temp_f24;
    f64 temp_f25;
    s16 *var_r28;
    s16 *var_r4_2;
    s16 temp_r3;
    s32 temp_r3_2;
    s16 var_r26;
    s32 temp_r0;
    s32 var_ctr;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r20_2;
    f32 var_f0;
    s32 var_r22_2;
    s32 var_r23;
    s32 var_r23_2;
    s32 var_r24;
    s32 var_r24_2;
    s32 var_r27;
    s32 var_r30;
    s32 var_r4;
    s32 var_r5;
    u32 temp_ret;
    void *temp_r29;
    void *temp_r3_3;
    u8 *var_r20;
    u8 *var_r21;
    u8 *var_r25;
    u8 *var_r21_2;

    if (((s32) lbl_80385DCC < 0) || ((s32) lbl_80385DCC > 0x20)) {
        return -1U;
    }
    temp_r29 = lbl_80385DD0;
    if (temp_r29 == NULL) {
        return -1U;
    }
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E) == 8) {
        var_r5 = 2;
        var_r4 = 4;
    } else {
        var_r5 = 1;
        var_r4 = 3;
    }
    var_r0 = 0x200;
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) <= var_r5) {
        var_r0 = 0x100;
    }
    *((s32 *) &var_r30) = var_r0;
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) >= var_r4) {
        var_r30 = var_r0 | 0x40;
    }
    var_r28 = (short *) ((int)((short *)((u8 *)&lbl_802B8A00 + 0x45E0)));
    var_r4_2 = var_r28;
    var_ctr = 2;
    do {
        M2C_FIELD(var_r4_2, s16 *, 0) = 0;
        M2C_FIELD(var_r4_2, s16 *, 2) = 0;
        M2C_FIELD(var_r4_2, s16 *, 4) = 0;
        M2C_FIELD(var_r4_2, s16 *, 6) = 0;
        if (M2C_FIELD(var_r4_2, s16 *, 6)) M2C_FIELD(var_r4_2, s16 *, 8) = 0;
        M2C_FIELD(var_r4_2, s16 *, 0xA) = 0;
        if (M2C_FIELD(var_r4_2, s16 *, 0xA)) M2C_FIELD(var_r4_2, s16 *, 0xC) = 0;
        M2C_FIELD(var_r4_2, s16 *, 0xE) = 0;
        if (M2C_FIELD(var_r4_2, s16 *, 0xE)) M2C_FIELD(var_r4_2, s16 *, 0x10) = 0;
        M2C_FIELD(var_r4_2, s16 *, 0x12) = 0;
        if (M2C_FIELD(var_r4_2, s16 *, 0x12)) M2C_FIELD(var_r4_2, s16 *, 0x14) = 0;
        M2C_FIELD(var_r4_2, s16 *, 0x16) = 0;
        if (M2C_FIELD(var_r4_2, s16 *, 0x16)) M2C_FIELD(var_r4_2, s16 *, 0x18) = 0;
        M2C_FIELD(var_r4_2, s16 *, 0x1A) = 0;
        M2C_FIELD(var_r4_2, s16 *, 0x1C) = 0;
        M2C_FIELD(var_r4_2, s16 *, 0x1E) = 0;
        M2C_FIELD(var_r4_2, s16 *, 0x20) = 0;
        M2C_FIELD(var_r4_2, s16 *, 0x22) = 0;
        M2C_FIELD(var_r4_2, s16 *, 0x24) = 0;
        M2C_FIELD(var_r4_2, s16 *, 0x26) = 0;
        M2C_FIELD(var_r4_2, s16 *, 0x28) = 0;
        M2C_FIELD(var_r4_2, s16 *, 0x2A) = 0;
        M2C_FIELD(var_r4_2, s16 *, 0x2C) = 0;
        M2C_FIELD(var_r4_2, s16 *, 0x2E) = 0;
        M2C_FIELD(var_r4_2, s16 *, 0x30) = 0;
        M2C_FIELD(var_r4_2, s16 *, 0x32) = 0;
        M2C_FIELD(var_r4_2, s16 *, 0x34) = 0;
        M2C_FIELD(var_r4_2, s16 *, 0x36) = 0;
        M2C_FIELD(var_r4_2, s16 *, 0x38) = 0;
        M2C_FIELD(var_r4_2, s16 *, 0x3A) = 0;
        M2C_FIELD(var_r4_2, s16 *, 0x3C) = 0;
        M2C_FIELD(var_r4_2, s16 *, 0x3E) = 0;
        var_r4_2 += 0x40;
        var_ctr -= 1;
    } while (var_ctr);
    lbl_80385E3C = 0;
    fn_80067EA4();
    lbl_80385D94 = M2C_FIELD(temp_r29, f32 *, 0x34);
    lbl_80385D98 = M2C_FIELD(temp_r29, s16 *, 0x3C);
    temp_r3 = M2C_FIELD(temp_r29, s16 *, 0x3E);
    if (temp_r3 >= 0) {
        fn_80067DF4((u32) temp_r3, 0U, 0x400U, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    }
    var_r20 = (unsigned char *) (M2C_FIELD(temp_r29, void **, 0x10));
loop_20:
    temp_r3_2 = M2C_FIELD(var_r20, s16 *, 0);
    if (temp_r3_2 >= 0) {
        if (!(M2C_FIELD(var_r20, s16 *, 4) & var_r30)) {
            fn_80067DF4((u32) temp_r3_2, 0U, (u32) M2C_FIELD(var_r20, s16 *, 2), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        }
        var_r20 += 6;
        goto loop_20;
    }
    var_r27 = 0;
    var_r25 = (unsigned char *) (M2C_FIELD(temp_r29, void **, 8));
    var_r24 = 0;
    var_r26 = 0;
loop_38:
    if (((s16) M2C_FIELD(var_r25, s16 *, 0) >= 0) && (var_r27 < 0x40)) {
        *var_r28 = var_r26;
        if (!(M2C_FIELD(var_r25, s16 *, 8) & var_r30) && (M2C_FIELD(var_r25, s16 *, 0xA) >= 0) && ((u32) M2C_FIELD(var_r25, u32 *, 0x14) != 0U)) {
            if ((u32) M2C_FIELD(var_r25, u32 *, 0x18) != 0U) {
                var_r23 = 0;
                var_r22 = 0;
                var_r20_2 = 0;
                var_r21 = (u8 *)&lbl_802B8A00 + 0x260 + var_r24;
loop_30:
                if (var_r20_2 < (s16) M2C_FIELD(var_r25, s16 *, 0x12)) {
                    if (0x168 <= var_r26) {

                    } else {
                        fn_800139B8((u32) var_r21, M2C_FIELD(var_r25, u32 *, 0x18) + var_r22, 2U, M2C_FIELD(var_r25, u32 *, 0x14) + var_r23);
                        if (!(M2C_FIELD(var_r25, s16 *, 8) & 0x1000)) {
                            fn_80067DF4((u32) M2C_FIELD(var_r25, s16 *, 0xA), (u32) var_r21, (u32) M2C_FIELD(var_r25, s16 *, 0xC), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                        }
                        var_r23 += 0xC;
                        var_r22 += 6;
                        var_r20_2 += 1;
                        var_r21 += 0x30;
                        var_r26 += 1;
                        var_r24 += 0x30;
                        goto loop_30;
                    }
                }
            } else {
                var_r23_2 = 0;
                var_r22_2 = 0;
                var_r21_2 = (u8 *)&lbl_802B8A00 + 0x260 + var_r24;
loop_35:
                if ((var_r23_2 < (s16) M2C_FIELD(var_r25, s16 *, 0x12)) && (var_r26 < 0x168)) {
                    fn_80014854(var_r21_2);
                    M2C_FIELD(var_r21_2, f32 *, 0x24) = (f32) M2C_FIELD(M2C_FIELD(var_r25, u32 *, 0x14) + var_r22_2, M2C_UNK *, 0);
                    M2C_FIELD(var_r21_2, f32 *, 0x28) = (f32) M2C_FIELD(M2C_FIELD(var_r25, u32 *, 0x14) + (var_r22_2 + 4), M2C_UNK *, 0);
                    M2C_FIELD(var_r21_2, f32 *, 0x2C) = (f32) M2C_FIELD(M2C_FIELD(var_r25, u32 *, 0x14) + (var_r22_2 + 8), M2C_UNK *, 0);
                    fn_80067DF4((u32) M2C_FIELD(var_r25, s16 *, 0xA), (u32) var_r21_2, (u32) M2C_FIELD(var_r25, s16 *, 0xC), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    var_r22_2 += 0xC;
                    var_r23_2 += 1;
                    var_r21_2 += 0x30;
                    var_r26 += 1;
                    var_r24 += 0x30;
                    goto loop_35;
                }
            }
        }
        var_r28 += 2;
        var_r27 += 1;
        var_r25 += 0x30;
        goto loop_38;
    }
    lbl_80385DC8 = var_r26;
    temp_f30 = lbl_80387E28;
    var_r21_3 = &lbl_8029B2F0;
    temp_f31 = lbl_80387DE8;
    var_r22_3 = (float *) ((u8 *)&lbl_802B8A00 + 0x4660);
    temp_f24 = lbl_80387E38;
    var_r23_3 = (float *) ((u8 *)&lbl_802B8A00 + 0x4680);
    temp_f25 = lbl_80387E30;
    var_r24_2 = 0;
    temp_f26 = lbl_80387E14;
    temp_f27 = lbl_80387DFC;
    temp_f28 = lbl_80387DEC;
    do {
        if ((var_r24_2 >= 0) && (var_r24_2 < 4)) {
            var_r0_2 = lbl_80385194 - 1;
        } else {
            var_r0_2 = 0;
        }
        temp_f1 = (temp_f30 * (lbl_80385B00 - temp_f31)) + temp_f31;
        temp_f29 = M2C_FIELD(lbl_80385DD0, f32 *, 0x2C) * *(lbl_80385DD0 + (((var_r0_2 * 4) & 0xC) + 0x40)) * temp_f1 * lbl_80385DE0;
        temp_ret = fn_8015F068((u32) ((s16) M2C_FIELD(var_r21_3, s16 *, 0x14) >> 1), (u32) lbl_80385DD0, temp_f1);
        temp_f1_2 = M2C_BITWISE(f32, temp_ret);
        temp_f23 = __fres((f32) ((temp_f24 * fabs(temp_f1_2)) + temp_f25));
        *var_r22_3 = temp_f29 * (temp_f23 * ((temp_f26 * M2C_BITWISE(f32, fn_8015F068(0xE38U, (u32) (u64) temp_ret, temp_f1_2))) + temp_f27));
        if ((var_r24_2 >= 0) && (var_r24_2 < 4)) {
            var_r0_3 = lbl_80385194 - 1;
        } else {
            var_r0_3 = 0;
        }
        var_f0 = M2C_FIELD(var_r21_3, f32 *, 4) - M2C_FIELD(lbl_80385DD0, f32 *, 0x38);
        if (var_f0 < temp_f28) {
            var_f0 = temp_f28;
        }
        var_r24_2 += 1;
        var_r21_3 += 0xBC;
        var_r22_3 += 4;
        *var_r23_3 = var_f0 * M2C_FIELD(lbl_80385DD0, f32 *, 0x30) * *(lbl_80385DD0 + (((var_r0_3 * 4) & 0xC) + 0x40)) * lbl_80385DE0;
        var_r23_3 += 4;
    } while (var_r24_2 < 8);
  lbl_80385DD4 = *((u8 *)&lbl_802B8A00 + 0x4660 + temp_r0);
   temp_r0 = lbl_80385C00 * 4;
    lbl_80385DD8 = *((u8 *)&lbl_802B8A00 + 0x4680 + temp_r0);
    lbl_80385DE0 = lbl_80387DE8;
    fn_80074800((u32) lbl_80385DCC);
    switch ((s32) lbl_80385DCC) {                   /* irregular */
    case 8:
        fn_80077084(lbl_80387FBC, lbl_80387FBC, lbl_80387DE8, lbl_80387F4C, lbl_80387EB8, ((s32)0), ((s32)0));
        break;
    case 7:
        fn_80076DC0(8U, 4U, ((s32)0), ((s32)0), lbl_80387FC0, lbl_80387FC4, lbl_80387E44, lbl_80387EB8);
        break;
    }
    temp_r3_3 = M2C_FIELD(temp_r29, void **, 0x1C);
    lbl_80385E40 = 0;
    lbl_80385DE8 = -M2C_FIELD(temp_r3_3, f32 *, 0x30);
    fn_80071F6C(temp_r3_3);
    lbl_80385E68 = M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) == 0;
    return 0U;
}
