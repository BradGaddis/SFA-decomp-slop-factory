#include "types.h"

typedef struct S_fn_11_3D610_0 {
    u8 pad_000[0x8];
    s16 f_008;
    s16 f_00A;
    u8 pad_00C[0x2];
    u8 f_00E;
    u8 pad_00F[0x1];
    u8 * f_010;
    u8 pad_014[0x3];
    u8 f_017;
} S_fn_11_3D610_0;
extern s32 fn_11_346C0(s32);
extern void * fn_11_342D8(u32);
extern u8 lbl_80386450[];

s32 fn_11_3D610(S_fn_11_3D610_0 *arg0) {
    s16 *var_r5;
    s16 temp_r0;
    s16 temp_r3_5;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 temp_r3_7;
    s32 var_r0;
    s32 var_r3;
    s8 var_ctr;
    u8 temp_r4;
    u8 temp_r5;
    u8 temp_r6;
    u8 *temp_r3_6;
    void *temp_r5_2;

    if ((void *) *lbl_80386450 == NULL) {
        return 0;
    }
    if (arg0 == NULL) {
        return 0;
    }
    temp_r3_5 = arg0->f_008;
    switch (temp_r3_5) {                            /* switch 1; irregular */
    case 0x56:                                      /* switch 1 */
        return 0x14;
    case 0x57:                                      /* switch 1 */
        return 0x14;
    case 0x38:                                      /* switch 1 */
        return 0x13;
    default:                                        /* switch 1 */
        if ((s32) M2C_FIELD(*lbl_80386450, s32 *, 0x11C) == 1) {
            if ((s8) arg0->f_017 == 0) {
                temp_r3_4 = fn_11_346C0((s32) temp_r3_5);
                return 2 & ((s32) (-temp_r3_4 | temp_r3_4) >> 0x1F);
            }
            var_r0 = 1;
            if (fn_11_346C0((s32) temp_r3_5) != 0) {
                var_r0 = 3;
            }
            if (var_r0 == 1) {
                return 1;
            }
            return 2;
        }
        temp_r5 = arg0->f_00E;
        temp_r6 = M2C_FIELD(lbl_80386450[0], u8 *, 0xC4);
        if (temp_r5 != temp_r6) {
            temp_r3_3 = fn_11_346C0((s32) temp_r3_5);
            return 2 & ((s32) (-temp_r3_3 | temp_r3_3) >> 0x1F);
        }
        temp_r0 = M2C_FIELD(*lbl_80386450, s16 *, 0xD0);
        switch (temp_r0) {                          /* switch 2; irregular */
        default:                                    /* switch 2 */
            temp_r3 = fn_11_346C0((s32) temp_r3_5);
            return 2 & ((s32) (-temp_r3 | temp_r3) >> 0x1F);
        case 0:                                     /* switch 2 */
            var_r3 = 1;
            if (fn_11_346C0((s32) temp_r3_5) != 0) {
                return 3;
            }
            return var_r3;
        case 1:                                     /* switch 2 */
            if (temp_r6 == temp_r5) {
                var_r3 = 1;
                if (fn_11_346C0((s32) temp_r3_5) != 0) {
                    return 3;
                }
                /* Duplicate return node #37. Try simplifying control flow for better match */
                return var_r3;
            }
            temp_r3_2 = fn_11_346C0((s32) temp_r3_5);
            return 2 & ((s32) (-temp_r3_2 | temp_r3_2) >> 0x1F);
        case 2:                                     /* switch 2 */
            temp_r3_6 = fn_11_342D8((u32) temp_r5);
            temp_r5_2 = temp_r3_6 + M2C_FIELD(temp_r3_6, s32 *, 0x10) + 0x10 + (M2C_FIELD(lbl_80386450[0], s16 *, 0xD2) * 8);
            temp_r4 = M2C_FIELD(temp_r5_2, u8 *, 4);
            var_r5 = (short *) (temp_r3_6 + M2C_FIELD(temp_r5_2, s32 *, 0));
            var_ctr = (s8) temp_r4;
            if ((s8) temp_r4 > 0) {
loop_32:
                if ((s16) *var_r5 == (s16) arg0->f_00A) {
                    var_r3 = 1;
                    if (fn_11_346C0((s32) arg0->f_008) != 0) {
                        return 3;
                    }
                    /* Duplicate return node #37. Try simplifying control flow for better match */
                    return var_r3;
                }
                var_r5 += 2;
                var_ctr -= 1;
                if (var_ctr == 0) {
                    goto block_36;
                }
                goto loop_32;
            }
block_36:
            temp_r3_7 = fn_11_346C0((s32) arg0->f_008);
            var_r3 = 2 & ((s32) (-temp_r3_7 | temp_r3_7) >> 0x1F);
            /* Duplicate return node #37. Try simplifying control flow for better match */
            return var_r3;
        }
        break;
    }
}
