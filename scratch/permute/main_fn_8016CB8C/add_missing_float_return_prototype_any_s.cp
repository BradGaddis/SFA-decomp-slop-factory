#include "types.h"

f32 fn_8015D214(M2C_UNK *);                         /* extern */
f32 fn_8015EAE8(M2C_UNK *, f32 *);                  /* extern */
M2C_UNK fn_80189934();                              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802FA0B0;
__declspec(section ".data") extern M2C_UNK lbl_802FA2B0;
__declspec(section ".data") extern M2C_UNK lbl_802FA330;
__declspec(section ".data") extern M2C_UNK lbl_802FA358;
extern u32 lbl_8038593C;
extern u32 lbl_80386974;
extern const f32 lbl_8038ACC8;
extern const f32 lbl_8038ACCC;
extern const f64 lbl_8038ACD0;
extern const f32 lbl_8038ACDC;
extern const f32 lbl_8038ACE0;
extern const f32 lbl_8038ACE4;
extern const f32 lbl_8038ACE8;
extern const f32 lbl_8038ACEC;
extern f32 lbl_8038ACF0;
extern f32 lbl_8038ACF4;

    extern M2C_UNK fn_8015CDF8();
extern M2C_UNK fn_8015DE64(...);
extern M2C_UNK fn_8015D25C(...);
extern M2C_UNK fn_801FFCC0(...);
extern M2C_UNK fn_8013B2C8(...);
extern M2C_UNK fn_8015EA1C(...);
extern M2C_UNK fn_8012F134(...);
extern M2C_UNK fn_8013ADD0(...);
extern M2C_UNK fn_8013AE04(...);
extern M2C_UNK fn_8013B38C(...);
extern M2C_UNK fn_801EFB1C(...);
    extern M2C_UNK fn_8016BC80;
extern M2C_UNK fn_80187990(...);
extern M2C_UNK fabs(...);
extern M2C_UNK fn_8013AD04(...);
extern M2C_UNK fn_8016B5B0(...);
extern M2C_UNK fn_8016B1E8(...);
u32 fn_8016CB8C(u32 arg0, f32 farg0, f32 farg1) {
    M2C_UNK sp130;
    M2C_UNK sp120;
    M2C_UNK spF0;
    M2C_UNK spB8;
    M2C_UNK sp88;
    M2C_UNK sp58;
    M2C_UNK sp4C;
    M2C_UNK sp40;
    u8 *var_r30;
    f32 sp28;
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 *var_r24;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f29_3;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f31;
    s32 temp_r4_3;
    s32 var_r26;
    s32 var_r26_2;
    u32 *var_r28;
    u32 *var_r3;
    u32 *var_r5;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r4;
    u32 temp_r4_2;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 var_r0;
    void *temp_r28;
    void *temp_r29;
    void *temp_r3;
    void *temp_r3_2;
    M2C_UNK sp34;
    void *temp_r3_5;

    u32 saved_reg_f29;
    u32 saved_reg_f30;
    u32 saved_reg_f31;
    u32 sp2C;
    u32 saved_reg_lr;
    M2C_FIELD(((u8 *)0), s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(((u8 *)0), f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(((u8 *)0), f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(((u8 *)0), f64 *, -0x30) = (f64) saved_reg_f29;
    temp_r29 = M2C_FIELD(arg0, void **, 0x8C);
    temp_r28 = (void *) (M2C_FIELD(temp_r29, s32 *, 0x1C) + (M2C_FIELD(M2C_FIELD(arg0, void **, 0x88), u8 *, 0x19) * 8));
    fn_8015D25C(farg0);
    if ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) * (M2C_FIELD(&lbl_802FA0B0, f32 *, 0) * M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14))) < lbl_8038ACE8) {
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) = (f32) lbl_8038ACE4;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14) = (f32) lbl_8038ACE4;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0) = (f32) lbl_8038ACE4;
    }
    fn_8015D25C(M2C_BITWISE(f32, fn_8015DE64(fn_8015D214(&lbl_802FA2B0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0))));
    var_f1 = fn_8015D214(&sp130);
    temp_r3 = M2C_FIELD(arg0, void **, 0x88);
    var_r30 = (unsigned char *) (M2C_FIELD(temp_r28, void **, 0));
    if (!(M2C_FIELD(temp_r3, s32 *, 0x10) & 4)) {
        var_r3 = (unsigned int *) (NULL);
    } else {
        var_r3 = M2C_FIELD(temp_r3, u32 **, 0x14);
loop_16:
        temp_r0 = *var_r3;
        if (temp_r0 != 2U) {
            switch ((s32) temp_r0) {                /* switch 1; irregular */
            case 0:                                 /* switch 1 */
                var_r3 += 0x18;
                break;
            case 1:                                 /* switch 1 */
                var_r3 += 0x18;
                break;
            case 2:                                 /* switch 1 */
                var_r3 += 8;
                break;
            case 3:                                 /* switch 1 */
                var_r3 += 8;
                break;
            }
            goto loop_16;
        }
    }
    if (var_r3 != NULL) {
        var_f31 = M2C_FIELD(var_r3, f32 *, 4);
    } else {
        var_f31 = lbl_8038ACC8;
    }
    temp_r3_2 = M2C_FIELD(temp_r29, void **, 0x24);
    if ((temp_r3_2 != NULL) && ((s8) M2C_FIELD(temp_r3_2, u8 *, 0xA) != 0)) {
        ((s32)0);
        fn_8015CDF8();
        temp_f30 = lbl_8038ACEC;
        var_r26 = 0;
        temp_f29 = lbl_8038ACCC;
loop_28:
        if (var_r26 < (s32) M2C_FIELD(temp_r29, u16 *, 0x64)) {
            sp1C = ((s32)0);
            sp20 = ((s32)0);
            sp24 = ((s32)0);
            sp10 = ((s32)0);
            sp14 = ((s32)0);
            sp18 = ((s32)0);
            fn_8015EA1C(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            temp_ret = fn_8013B38C((u32) &sp34, (u32) &sp40, (u32) &sp28, M2C_BITWISE(f32, fn_8013B2C8(fn_8015EAE8(&sp40, &sp10), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0))));
            *((s32 *) &temp_r3_3) = temp_ret;
            temp_r4 = (u32) (u64) temp_ret;
            M2C_FIELD(var_r30, f32 *, 4) = sp2C;
            fn_801FFCC0((s32) temp_r3_3, (s32) temp_r4, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            temp_f0 = temp_f30 * (var_f31 + (f32) ((s32)0));
            M2C_FIELD(var_r30, f32 *, 0) = temp_f0;
            if (temp_f0 > temp_f29) {
                M2C_FIELD(var_r30, f32 *, 0) = (f32) (M2C_FIELD(var_r30, f32 *, 0) - lbl_8038ACF0);
            } else {
                temp_f1 = M2C_FIELD(var_r30, f32 *, 0);
                if (temp_f1 < lbl_8038ACF4) {
                    M2C_FIELD(var_r30, f32 *, 0) = (f32) (temp_f1 + lbl_8038ACF0);
                }
            }
            var_r26 += 1;
            var_r30 += 8;
            goto loop_28;
        }
        ((s32)0);
    } else {
        var_r26_2 = 0;
        var_r24 = M2C_FIELD(temp_r29, f32 **, 0x68);
        temp_f29_2 = lbl_8038ACEC;
        temp_f30_2 = lbl_8038ACCC;
loop_36:
        if (var_r26_2 < (s32) M2C_FIELD(temp_r29, u16 *, 0x64)) {
            fn_8015EA1C(var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            /* add `extern f32 fn_8013B38C(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_ret_2 = fn_8013B38C((u32) &sp34, (u32) &sp40, (u32) &sp28, M2C_BITWISE(f32, fn_8013B2C8(fn_8015EAE8(&sp40, var_r24), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0))));
            temp_r3_4 = temp_ret_2;
            temp_r4_2 = (u32) (u64) temp_ret_2;
            M2C_FIELD(var_r30, f32 *, 4) = sp2C;
            fn_801FFCC0((s32) temp_r3_4, (s32) temp_r4_2, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            temp_f0_2 = temp_f29_2 * (var_f31 + (f32) ((s32)0));
            M2C_FIELD(var_r30, f32 *, 0) = temp_f0_2;
            if (temp_f0_2 > temp_f30_2) {
                var_f1 = M2C_FIELD(var_r30, f32 *, 0);
                M2C_FIELD(var_r30, f32 *, 0) = (f32) (var_f1 - lbl_8038ACF0);
            } else {
                var_f1 = M2C_FIELD(var_r30, f32 *, 0);
                if (var_f1 < lbl_8038ACF4) {
                    M2C_FIELD(var_r30, f32 *, 0) = (f32) (var_f1 + lbl_8038ACF0);
                }
            }
            var_r26_2 += 1;
            var_r24 += 0xC;
            var_r30 += 8;
            goto loop_36;
        }
    }
    fn_8012F134((u32) M2C_FIELD(temp_r28, void **, 0), M2C_FIELD(temp_r28, u16 *, 4) * 8, ((s32)0));
    fn_80189934();
    fn_8013AE04(lbl_8038ACDC, lbl_8038ACE0, lbl_8038ACC8);
    var_f1_2 = M2C_BITWISE(f32, fn_8013AD04(M2C_BITWISE(f32, fn_8013ADD0(lbl_8038ACDC, lbl_8038ACDC, lbl_8038ACCC)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
    temp_r3_5 = M2C_FIELD(arg0, void **, 0x88);
    var_r5 = M2C_FIELD(temp_r3_5, u32 **, 0x14);
    if (var_r5 == NULL) {
        var_r0 = 0U;
    } else {
        temp_r4_3 = M2C_FIELD(temp_r3_5, s32 *, 0x10);
        if (!(temp_r4_3 & 1)) {
            var_r5 = (unsigned int *) (NULL);
        } else {
loop_53:
            temp_r0_2 = *var_r5;
            if (temp_r0_2 != 0U) {
                switch ((s32) temp_r0_2) {          /* switch 2; irregular */
                case 0:                             /* switch 2 */
                    var_r5 += 0x18;
                    break;
                case 1:                             /* switch 2 */
                    var_r5 += 0x18;
                    break;
                case 2:                             /* switch 2 */
                    var_r5 += 8;
                    break;
                case 3:                             /* switch 2 */
                    var_r5 += 8;
                    break;
                }
                goto loop_53;
            }
        }
        if (var_r5 != NULL) {
            M2C_FIELD(var_r5, f32 *, 0xC) = (f32) (M2C_FIELD(var_r5, f32 *, 4) * *((u8 *)&lbl_802FA330 + (M2C_FIELD(var_r5, s32 *, 0x14) * 4)));
            M2C_FIELD(var_r5, f32 *, 0x10) = (f32) (M2C_FIELD(var_r5, f32 *, 8) * *((u8 *)&lbl_802FA358 + (M2C_FIELD(var_r5, s32 *, 0x14) * 4)));
            var_f1_2 = M2C_BITWISE(f32, fn_8013ADD0(M2C_FIELD(var_r5, f32 *, 0xC), M2C_FIELD(var_r5, f32 *, 0x10), lbl_8038ACC8));
            goto block_80;
        }
        if (!(temp_r4_3 & 2)) {
            var_r28 = (unsigned int *) (NULL);
        } else {
            var_r28 = M2C_FIELD(temp_r3_5, u32 **, 0x14);
loop_70:
            temp_r0_3 = *var_r28;
            switch (temp_r0_3) {                    /* switch 3; irregular */
            case 1:                                 /* switch 3 */
                break;
            case 0:                                 /* switch 3 */
                var_r28 += 0x18;
                goto loop_70;
            default:                                /* switch 3 */
                var_r28 += 0x18;
                goto loop_70;
            case 2:                                 /* switch 3 */
                var_r28 += 8;
                goto loop_70;
            case 3:                                 /* switch 3 */
                var_r28 += 8;
                goto loop_70;
            }
        }
        if (var_r28 != NULL) {
            if (((u32) lbl_8038593C != 0U) && ((u32) M2C_FIELD(var_r28, u32 *, 0x14) != (u32) lbl_80386974)) {
                M2C_FIELD(var_r28, u32 *, 0x14) = (u32) lbl_80386974;
                temp_f29_3 = M2C_FIELD(var_r28, f32 *, 4);
                M2C_FIELD(var_r28, f32 *, 0xC) = (f32) ((f32) (lbl_80386974 % fn_801EFB1C(temp_f29_3, ((s32)0))) / temp_f29_3);
                if (M2C_FIELD(var_r28, f32 *, 4) < lbl_8038ACC8) {
                    M2C_FIELD(var_r28, f32 *, 0xC) = (f32) (lbl_8038ACCC + M2C_FIELD(var_r28, f32 *, 0xC));
                }
                M2C_FIELD(var_r28, f32 *, 0x10) = (f32) ((f32) (lbl_80386974 % fn_801EFB1C(fabs(M2C_FIELD(var_r28, f32 *, 8)), (f32) lbl_8038ACD0)) / M2C_FIELD(var_r28, f32 *, 8));
                if (M2C_FIELD(var_r28, f32 *, 8) < lbl_8038ACC8) {
                    M2C_FIELD(var_r28, f32 *, 0x10) = (f32) (lbl_8038ACCC + M2C_FIELD(var_r28, f32 *, 0x10));
                }
            }
            var_f1_2 = M2C_BITWISE(f32, fn_8013ADD0(M2C_FIELD(var_r28, f32 *, 0xC), M2C_FIELD(var_r28, f32 *, 0x10), lbl_8038ACC8));
block_80:
            var_r0 = 1U;
        } else {
            var_r0 = 0U;
        }
    }
    if (var_r0 != 0U) {
        fn_8013AD04(var_f1_2, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    }
    fn_80187990((u32) &sp58, M2C_FIELD(arg0, s32 *, 0x24) + 0x40, 0U, ((s32)0));
    if ((s32) M2C_FIELD(M2C_FIELD(arg0, s32 *, 0x80) + (M2C_FIELD(arg0, s32 *, 0) * 4), M2C_UNK *, 0) != 0xD) {
        return fn_8016B1E8(arg0, (u32) fn_8016BC80);
    }
    return fn_8016B5B0(arg0, (u32) fn_8016BC80);
}
