#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802995E0;
__declspec(section ".data") extern M2C_UNK lbl_8029E460;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2D0C;
extern s32 lbl_80385C80;
extern s32 lbl_80385C84;
extern const M2C_UNK lbl_80386E48;
extern const M2C_UNK lbl_80386E50;
extern const M2C_UNK lbl_80386E58;
extern const M2C_UNK lbl_80386E60;
extern const M2C_UNK lbl_80386E68;
extern const M2C_UNK lbl_80386E70;
extern M2C_UNK lbl_80386E78;
extern M2C_UNK lbl_80386E80;
extern M2C_UNK lbl_80386E88;
extern const M2C_UNK lbl_80386E90;
extern const M2C_UNK lbl_80386E98;

M2C_UNK *fn_8001B7E4(void) {
    M2C_UNK *var_r6;
    s32 var_r29;
    s32 var_r10;
    s32 var_ctr;
    s32 var_r3;
    u32 var_r30;
    void *temp_r28;
    u8 *var_r5;

    temp_r28 = (u8 *)&lbl_802995E0 + 0x6E;
    if (strncmp(temp_r28, lbl_80385C84 + 0x1B4, 0x10) == 0) {
        var_r30 = -2U;
    } else {
        var_r30 = 0;
        var_r29 = 0;
        goto test_6;
body_6:
        if (strncmp(temp_r28, lbl_80385C80 + var_r29, 0x10) == 0) {
            goto found_6;
        }
        var_r29 += 0x1B4;
        var_r30 += 1;
test_6:
        if (var_r30 < (u32) M2C_FIELD(&lbl_8029E460, u32 *, 0x88)) {
            goto body_6;
        }
        var_r30 = -2U;
found_6:;
    }
    if (((s32) var_r30 < -2) || ((s32) var_r30 >= 0x14)) {
        var_r5 = NULL;
    } else if ((s32) var_r30 < 0) {
        var_r5 = (unsigned char *) ((lbl_80385C84 - 0x1B4) - (var_r30 * 0x1B4));
    } else {
        var_r5 = (unsigned char *) (lbl_80385C80 + (var_r30 * 0x1B4));
    }
    var_r6 = &lbl_8029E460;
    var_r10 = 0;
    var_ctr = 3;
loop_15:
    if ((s32) (*(var_r5 + (((3 - var_r10) * 2) + 0x1A)) & 0x3FF) == 0x3FF) {
        if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) != 1) {
            if ((var_r10 == 1) && ((s8) M2C_FIELD(&lbl_8029E460, u8 *, 0xC6) == 0)) {
                M2C_FIELD(&lbl_8029E460, u8 *, 0xC6) = 1U;
                return (int *) (&lbl_80386E58);
            }
            goto block_33;
        }
        if (var_r10 == 2) {
            if ((s8) M2C_FIELD(&lbl_8029E460, u8 *, 0x94) == 0) {
                M2C_FIELD(&lbl_8029E460, u8 *, 0x94) = 1U;
                return (int *) (&lbl_80386E48);
            }
            goto block_33;
        }
        if ((s8) M2C_FIELD(var_r6, u8 *, 0xC5) == 0) {
            M2C_FIELD(((u8 *)&lbl_8029E460 + var_r10), s8 *, 0xC5) = 1;
            switch (var_r10) {                      /* switch 1; irregular */
            case 1:                                 /* switch 1 */
                return (int *) (&lbl_80386E58);
            case 0:                                 /* switch 1 */
                return (int *) (&lbl_80386E50);
            default:                                /* switch 1 */
                return (int *) (&lbl_80386E60);
            }
        } else {
            goto block_33;
        }
    } else {
block_33:
        var_r6 += 1;
        var_r10 += 1;
        var_ctr -= 1;
        if (!var_ctr) {
            var_r3 = 0;
            if ((s8) M2C_FIELD(var_r5, u8 *, 0x22) >= 5) {
                var_r3 = 1;
                if ((s8) M2C_FIELD(var_r5, u8 *, 0x23) >= 5) {
                    var_r3 = 2;
                    if ((s8) M2C_FIELD(var_r5, u8 *, 0x24) >= 5) {
                        var_r3 = 3;
                        if ((s8) M2C_FIELD(var_r5, u8 *, 0x25) >= 5) {
                            var_r3 = 4;
                            if ((s8) M2C_FIELD(var_r5, u8 *, 0x26) >= 5) {
                                var_r3 = 5;
                                if ((s8) M2C_FIELD(var_r5, u8 *, 0x27) >= 5) {
                                    var_r3 = 6;
                                    if ((s8) M2C_FIELD(var_r5, u8 *, 0x28) >= 5) {
                                        var_r3 = 7;
                                        if ((s8) M2C_FIELD(var_r5, u8 *, 0x29) >= 5) {
                                            var_r3 = 8;
                                            if ((s8) M2C_FIELD(var_r5, u8 *, 0x2A) >= 5) {
                                                var_r3 = 9;
                                                if ((s8) M2C_FIELD(var_r5, u8 *, 0x2B) >= 5) {
                                                    var_r3 = 0xA;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if ((0xA <= var_r3) != 0) {
                if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) != 1) {
                    if ((s8) M2C_FIELD(&lbl_8029E460, u8 *, 0x94) == 0) {
                        M2C_FIELD(&lbl_8029E460, u8 *, 0x94) = 1U;
                        return (int *) (&lbl_80386E48);
                    }
                    goto block_52;
                }
                if ((s8) M2C_FIELD(&lbl_8029E460, u8 *, 0xC7) == 0) {
                    M2C_FIELD(&lbl_8029E460, u8 *, 0xC7) = 1U;
                    return (int *) (&lbl_80386E60);
                }
                goto block_52;
            }
block_52:
            if (((s32) (M2C_FIELD(var_r5, s16 *, 0x1A) & 0x3FF) == 0x3FF) && ((s8) M2C_FIELD(&lbl_8029E460, u8 *, 0xC3) == 0)) {
                M2C_FIELD(&lbl_8029E460, u8 *, 0xC3) = 1U;
                return (int *) (&lbl_80386E68);
            }
            switch (M2C_FIELD(&lbl_802A2B60, u8 *, 0x140)) { /* switch 2 */
            case 2:                                 /* switch 2 */
                if ((s8) M2C_FIELD(&lbl_8029E460, u8 *, 0xAB) == 0) {
                    M2C_FIELD(&lbl_8029E460, u8 *, 0xAB) = 1U;
                    return (int *) (&lbl_80386E70);
                }
            default:                                /* switch 2 */
block_69:
                return NULL;
            case 3:                                 /* switch 2 */
                if ((s8) M2C_FIELD(&lbl_8029E460, u8 *, 0xAD) == 0) {
                    M2C_FIELD(&lbl_8029E460, u8 *, 0xAD) = 1U;
                    return &lbl_80386E78;
                }
                goto block_69;
            case 5:                                 /* switch 2 */
                if ((s8) M2C_FIELD(&lbl_8029E460, u8 *, 0xAE) == 0) {
                    M2C_FIELD(&lbl_8029E460, u8 *, 0xAE) = 1U;
                    return &lbl_80386E80;
                }
                goto block_69;
            case 6:                                 /* switch 2 */
                if ((s8) M2C_FIELD(&lbl_8029E460, u8 *, 0xAF) == 0) {
                    M2C_FIELD(&lbl_8029E460, u8 *, 0xAF) = 1U;
                    return &lbl_80386E88;
                }
                goto block_69;
            case 7:                                 /* switch 2 */
                if ((s8) M2C_FIELD(&lbl_8029E460, u8 *, 0xB0) == 0) {
                    M2C_FIELD(&lbl_8029E460, u8 *, 0xB0) = 1U;
                    return (int *) (&lbl_80386E90);
                }
                goto block_69;
            case 8:                                 /* switch 2 */
                if ((s8) M2C_FIELD(&lbl_8029E460, u8 *, 0xB1) == 0) {
                    M2C_FIELD(&lbl_8029E460, u8 *, 0xB1) = 1U;
                    return (int *) (&lbl_80386E98);
                }
                goto block_69;
            }
        } else {
            goto loop_15;
        }
    }
}
