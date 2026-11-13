#include "types.h"

extern M2C_UNK memset(); /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern s32 lbl_802A2E40[];
__declspec(section ".data") extern M2C_UNK lbl_802A2E54;
extern const f32 lbl_80386EE8;
extern const f32 lbl_80386EEC;
extern const f32 lbl_80386EF0;
extern const f32 lbl_80386EF4;

void fn_8001E508(u32 arg3, u32 arg4, u32 arg5) {
    M2C_UNK *var_r10;
    M2C_UNK *var_r6_2;
    M2C_UNK *var_r7;
    s32 *var_r8;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r3_3;
    s32 temp_r7_2;
    s32 temp_r8;
    s32 temp_r9;
    s32 temp_ret;
    s32 var_ctr;
    s32 var_r0;
    s8 temp_r7;
    s8 var_r6;
    u32 temp_r29;
    u32 temp_r30;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 var_r28;
    u32 var_r5;
    u8 temp_r12;
    u8 var_r0_2;
    u8 var_r0_3;
    u8 var_r12;
    u8 var_r4;
    u8 *temp_r6;
    u8 *temp_r8_2;

    u8 *sp8;
    temp_r3 = fn_8001ED0C(1U, (u32) M2C_FIELD(lbl_802A2E40, u8 *, 0), (u32) M2C_FIELD(lbl_802A2E40, u8 *, 6), arg3, arg4, arg5);
    var_r28 = temp_r3;
    if (var_r28 < 0) {
        var_r28 = -1U;
    } else {
        temp_r29 = fn_8001ECC4(temp_r3, 0U);
        temp_r30 = fn_8001ECC4(var_r28, 2U);
        temp_r3_2 = fn_8001ECC4(var_r28, 1U);
        var_r0 = M2C_FIELD(lbl_802A2E40, u8 *, 6) & 0xF;
        if ((s32) temp_r30 == 0) {
            var_r0 &= 0xFFFFFFF3;
        }
        if ((s32) temp_r3_2 == 0) {
            var_r0 &= 0xFFFFFFFD;
        }
        if ((s32) !temp_r29) {
            var_r0 &= 0xFFFFFFFE;
        }
        if (var_r0 == 0) {
            var_r28 = -1U;
        }
    }
    if (((s32) var_r28 < 0) || ((s32) var_r28 != (s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C))) {
        memset((s32 (*)[]) lbl_802A2E40, 0, 0x14);
        M2C_FIELD(lbl_802A2E40, u8 *, 3) = 0U;
        M2C_FIELD(lbl_802A2E40, u8 *, 4) = 3U;
        M2C_FIELD(lbl_802A2E40, s8 *, 5) = 4;
        M2C_FIELD(lbl_802A2E40, u8 *, 6) = 0xFU;
        M2C_FIELD(lbl_802A2E40, s8 *, 8) = 1;
        M2C_FIELD(lbl_802A2E40, s8 *, 9) = 0;
        M2C_FIELD(lbl_802A2E40, u8 *, 0xA) = 1U;
        M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) = 0x2BU;
    }
    temp_r7 = M2C_FIELD(lbl_802A2E40, u8 *, 6) & 1;
    var_r6 = 0;
    M2C_FIELD(&lbl_802A2E54, s8 *, 2) = 0;
    M2C_FIELD(&lbl_802A2E54, s8 *, 9) = 6;
    M2C_FIELD(&lbl_802A2E54, u8 *, 5) = (u8) M2C_FIELD(lbl_802A2E40, u8 *, 1);
    M2C_FIELD(&lbl_802A2E54, s8 *, 8) = 6;
    M2C_FIELD(&lbl_802A2E54, u8 *, 0) = (u8) (M2C_FIELD(lbl_802A2E40, u8 *, 6) & 0xF);
    M2C_FIELD(&lbl_802A2B60, s8 *, 0x154) = temp_r7;
    if (temp_r7 != 0) {

    } else {
        /* add `extern f32 fn_800203E4(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_ret = fn_800203E4(2);
        *((s32 *) &temp_r3_3) = temp_ret;
        temp_r7_2 = M2C_FIELD(&lbl_802A2E54, u8 *, 0) & 2;
        temp_r8 = M2C_FIELD(&lbl_802A2E54, u8 *, 0) & 4;
        temp_r9 = M2C_FIELD(&lbl_802A2E54, u8 *, 0) & 8;
        temp_r0 = temp_ret % 3;
        switch (temp_r0) {                          /* switch 1; irregular */
        case 0:                                     /* switch 1 */
            if (temp_r7_2 != 0) {
                var_r6 = 1;
            } else {
block_25:
                temp_r0_2 = (temp_r3_3 + 1) % 3;
                switch (temp_r0_2) {                /* switch 2; irregular */
                case 0:                             /* switch 2 */
                    if (temp_r7_2 != 0) {
                        var_r6 = 1;
                    } else {
block_35:
                        temp_r0_3 = (temp_r3_3 + 2) % 3;
                        switch (temp_r0_3) {        /* switch 3; irregular */
                        case 0:                     /* switch 3 */
                            if (temp_r7_2 != 0) {
                                var_r6 = 1;
                            } else {
block_45:
                                var_r6 = 2;
                            }
                            break;
                        case 1:                     /* switch 3 */
                            if (temp_r8 != 0) {
                                var_r6 = 2;
                            } else {
                                goto block_45;
                            }
                            break;
                        default:                    /* switch 3 */
                            if (temp_r9 != 0) {
                                var_r6 = 3;
                            } else {
                                goto block_45;
                            }
                            break;
                        }
                    }
                    break;
                case 1:                             /* switch 2 */
                    if (temp_r8 != 0) {
                        var_r6 = 2;
                    } else {
                        goto block_35;
                    }
                    break;
                default:                            /* switch 2 */
                    if (temp_r9 != 0) {
                        var_r6 = 3;
                    } else {
                        goto block_35;
                    }
                    break;
                }
            }
            break;
        case 1:                                     /* switch 1 */
            if (temp_r8 != 0) {
                var_r6 = 2;
            } else {
                goto block_25;
            }
            break;
        default:                                    /* switch 1 */
            if (temp_r9 != 0) {
                var_r6 = 3;
            } else {
                goto block_25;
            }
            break;
        }
    }
    M2C_FIELD(&lbl_802A2B60, s8 *, 0x14D) = var_r6;
    switch ((s32) M2C_FIELD(lbl_802A2E40, u8 *, 3)) { /* switch 4; irregular */
    case 0:                                         /* switch 4 */
        M2C_FIELD(&lbl_802A2E54, s8 *, 3) = 3;
        break;
    case 1:                                         /* switch 4 */
        M2C_FIELD(&lbl_802A2E54, s8 *, 3) = 5;
        break;
    case 2:                                         /* switch 4 */
        M2C_FIELD(&lbl_802A2E54, s8 *, 3) = 0xA;
        break;
    case 3:                                         /* switch 4 */
        M2C_FIELD(&lbl_802A2E54, s8 *, 3) = 0x14;
        break;
    default:                                        /* switch 4 */
        M2C_FIELD(&lbl_802A2E54, s8 *, 3) = 0x1E;
        break;
    }
    M2C_FIELD(&lbl_802A2E54, u8 *, 4) = (u8) M2C_FIELD(lbl_802A2E40, u8 *, 4);
    switch ((s32) M2C_FIELD(lbl_802A2E40, u8 *, 0xF)) { /* switch 5; irregular */
    case 0:                                         /* switch 5 */
        M2C_FIELD(&lbl_802A2E54, f32 *, 0xC) = (f32) lbl_80386EE8;
        break;
    case 1:                                         /* switch 5 */
        M2C_FIELD(&lbl_802A2E54, f32 *, 0xC) = (f32) lbl_80386EEC;
        break;
    default:                                        /* switch 5 */
        M2C_FIELD(&lbl_802A2E54, f32 *, 0xC) = (f32) lbl_80386EF0;
        break;
    }
    M2C_FIELD(&lbl_802A2B60, f32 *, 0x164) = (f32) M2C_FIELD(&lbl_802A2E54, f32 *, 0xC);
    switch ((s32) M2C_FIELD(lbl_802A2E40, u8 *, 2)) { /* switch 6; irregular */
    case 0:                                         /* switch 6 */
        M2C_FIELD(&lbl_802A2E54, s8 *, 1) = 1;
        M2C_FIELD(&lbl_802A2E54, u8 *, 4) = 0x63U;
        break;
    case 1:                                         /* switch 6 */
        M2C_FIELD(&lbl_802A2E54, s8 *, 1) = 2;
        M2C_FIELD(&lbl_802A2E54, u8 *, 4) = 0x63U;
        break;
    default:                                        /* switch 6 */
        M2C_FIELD(&lbl_802A2E54, s8 *, 1) = 4;
        break;
    }
    if ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 5) != 7) {

    } else {
        M2C_FIELD(&lbl_802A2E54, s8 *, 1) = 2;
        M2C_FIELD(&lbl_802A2E54, u8 *, 4) = 0x63U;
    }
    M2C_FIELD(&lbl_802A2E54, u8 *, 6) = (u8) M2C_FIELD(lbl_802A2E40, u8 *, 0xA);
    memset((s32 (*)[]) &sp8[0], 0, 0x10, &lbl_802A2E54);
    var_r8 = lbl_802A2E40;
    var_r6_2 = &lbl_802A2E54;
    var_r7 = &lbl_802A2E54;
    var_r10 = &lbl_802A2B60;
    M2C_FIELD(&lbl_802A2E54, u8 *, 7) = 0U;
    var_r12 = 0;
    var_ctr = 2;
    do {
        M2C_FIELD(var_r6_2, s8 *, 0x10) = 0;
        M2C_FIELD(var_r10, u8 *, 0x143) = (u8) M2C_FIELD(var_r8, u8 *, 0xB);
        M2C_FIELD(var_r7, f32 *, 0x18) = (f32) lbl_80386EF4;
        if (M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 << var_r12)) {
            var_r0_2 = M2C_FIELD(var_r8, u8 *, 0x10);
            M2C_FIELD(var_r6_2, u8 *, 0x14) = var_r0_2;
            if ((s32) var_r0_2 >= 4) {
                var_r0_2 = var_r12;
            }
            if ((s32) (&sp8[4])[var_r0_2] == 0) {
                M2C_FIELD(&lbl_802A2E54, u8 *, 7) = (u8) (M2C_FIELD(&lbl_802A2E54, u8 *, 7) + 1);
            }
            (&sp8[0])[var_r0_2] += 1;
        } else {
            M2C_FIELD(var_r6_2, u8 *, 0x14) = 3U;
        }
        var_r5 = 0;
        M2C_FIELD(var_r6_2, s8 *, 0x11) = 0;
        temp_r12 = var_r12 + 1;
        temp_r8_2 = (unsigned char *) (var_r8 + 1);
        M2C_FIELD(var_r10, u8 *, 0x144) = (u8) M2C_FIELD(var_r8, u8 *, 0xC);
        temp_r6 = (unsigned char *) (var_r6_2 + 1);
        var_r4 = M2C_FIELD(&lbl_802A2B60, u8 *, 0x152);
        M2C_FIELD(var_r7, f32 *, 0x1C) = (f32) lbl_80386EF4;
        if (var_r4 & (1 << temp_r12)) {
            var_r0_3 = M2C_FIELD(temp_r8_2, u8 *, 0x10);
            M2C_FIELD(temp_r6, u8 *, 0x14) = var_r0_3;
            if ((s32) var_r0_3 >= 4) {
                var_r0_3 = temp_r12;
            }
            var_r5 = var_r0_3 * 4;
            if ((s32) (&sp8[0])[var_r0_3] == 0) {
                M2C_FIELD(&lbl_802A2E54, u8 *, 7) = (u8) (M2C_FIELD(&lbl_802A2E54, u8 *, 7) + 1);
            }
            var_r4 = (u8) (&sp8[0])[var_r0_3];
            (&sp8[0])[var_r0_3] = var_r4 + 1;
        } else {
            M2C_FIELD(temp_r6, u8 *, 0x14) = 3U;
        }
        var_r6_2 = (int *) (temp_r6 + 1);
        var_r7 = var_r7 + 4 + 4;
        var_r8 = (int *) (temp_r8_2 + 1);
        var_r10 = var_r10 + 1 + 1;
        var_r12 = temp_r12 + 1;
        var_ctr -= 1;
    } while (var_ctr != 0);
    if ((u8) M2C_FIELD(&lbl_802A2E54, u8 *, 7) <= 1U) {
        var_r6_2 = &lbl_802A2E54;
        var_r4 = (u8) &lbl_802A2B60;
        var_r5 = 1;
        M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) = 3U;
        M2C_FIELD(&lbl_802A2E54, s8 *, 0x14) = 0;
        M2C_FIELD(&lbl_802A2E54, s8 *, 0x15) = 1;
        M2C_FIELD(&lbl_802A2E54, s8 *, 0x16) = 3;
        M2C_FIELD(&lbl_802A2E54, s8 *, 0x17) = 3;
        M2C_FIELD((u8) &lbl_802A2B60, s8 *, 0x153) = 2;
        M2C_FIELD(&lbl_802A2E54, u8 *, 7) = 2U;
    }
    fn_800219F8((u32) &lbl_802A2E54, (u32) var_r4, var_r5, (u32) var_r6_2);
}
