#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern u8 *lbl_803863A8;
extern const f32 lbl_8038A030;

void fn_801091AC(void) {
    lbl_803863A8 = NULL;
    return;
}

u32 fn_801091B8(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
    s32 temp_r4;
    s32 temp_r7;
    s32 var_ctr;
    s32 var_r5;
    s32 var_r7;
    s32 var_r9;
    u32 temp_r0;
    u32 var_ctr_2;
    u32 var_ctr_3;
    u32 var_r4_2;
    u32 var_r6;
    u32 var_r6_2;
    u8 *temp_r8;
    void *temp_r8_2;
    u8 *var_r4;
    u8 *var_r5_2;

    if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1) {
        goto block_37;
    }
    var_r9 = 0;
    var_r6 = arg0;
loop_2:
    temp_r7 = M2C_FIELD(var_r6, s32 *, 0x38);
    if (!(temp_r7 <= -1)) {
        return arg0;
    }
        goto block_8;
        }
        temp_r8 = (unsigned char *) (M2C_FIELD(arg0 + ((temp_r7 * 4) + 0x2BC), M2C_UNK *, 0));
        if (temp_r8 == NULL) {
        goto block_8;
        }
        var_r4 = temp_r8;
        var_r5 = 0;
        var_ctr = 3;
        loop_5:
        if ((s32) M2C_FIELD(var_r4, s32 *, 0x1E0) != -1) {
        goto block_7;
        }
        temp_r8_2 = temp_r8 + (var_r5 * 0x50);
        M2C_FIELD(temp_r8_2, s32 *, 0x1E0) = temp_r7;
        M2C_FIELD(temp_r8_2, s32 *, 0x1E4) = (s32) M2C_FIELD(var_r6, s32 *, 0x3C);
        M2C_FIELD(temp_r8_2, s32 *, 0x1E8) = 0;
        M2C_FIELD(temp_r8_2, f32 *, 0x1EC) = (f32) lbl_8038A030;
        M2C_FIELD(temp_r8_2, s32 *, 0x1F0) = 0;
        M2C_FIELD(var_r6, s32 *, 0x38) = -1;
        M2C_FIELD(var_r6, s32 *, 0x3C) = -1;
        goto block_8;
        block_7:
        var_r4 += 0x50;
        var_r5 += 1;
        var_ctr -= 1;
        if (var_ctr != 0) {
        goto loop_5;
        }
        block_8:
        var_r9 += 1;
        var_r6 += 0x50;
        if ((var_r9 < 8) != 0) {
        goto loop_2;
        }
        var_r7 = 0;
        var_r6_2 = arg0;
        loop_10:
        if ((s32) M2C_FIELD(var_r6_2, s32 *, 0x38) != -1) {
        goto block_19;
        }
        if (var_r7 == 7) {
        goto block_19;
        }
        temp_r4 = var_r7 + 1;
        var_r4_2 = 8 - temp_r4;
        var_r5_2 = (unsigned char *) (arg0 + (temp_r4 * 0x50));
        if (temp_r4 >= 8) {
        goto block_18;
        }
        temp_r0 = var_r4_2 >> 3U;
        var_ctr_2 = temp_r0;
        if (temp_r0 == 0) {
        goto block_16;
        }
        loop_14:
        M2C_FIELD(var_r5_2, s32 *, -0x18) = (s32) M2C_FIELD(var_r5_2, s32 *, 0x38);
        M2C_FIELD(var_r5_2, s32 *, -0x14) = (s32) M2C_FIELD(var_r5_2, s32 *, 0x3C);
        M2C_FIELD(var_r5_2, s32 *, 0x38) = (s32) M2C_FIELD(var_r5_2, s32 *, 0x88);
        M2C_FIELD(var_r5_2, s32 *, 0x3C) = (s32) M2C_FIELD(var_r5_2, s32 *, 0x8C);
        M2C_FIELD(var_r5_2, s32 *, 0x88) = (s32) M2C_FIELD(var_r5_2, s32 *, 0xD8);
        M2C_FIELD(var_r5_2, s32 *, 0x8C) = (s32) M2C_FIELD(var_r5_2, s32 *, 0xDC);
        M2C_FIELD(var_r5_2, s32 *, 0xD8) = (s32) M2C_FIELD(var_r5_2, s32 *, 0x128);
        M2C_FIELD(var_r5_2, s32 *, 0xDC) = (s32) M2C_FIELD(var_r5_2, s32 *, 0x12C);
        M2C_FIELD(var_r5_2, s32 *, 0x128) = (s32) M2C_FIELD(var_r5_2, s32 *, 0x178);
        M2C_FIELD(var_r5_2, s32 *, 0x12C) = (s32) M2C_FIELD(var_r5_2, s32 *, 0x17C);
        M2C_FIELD(var_r5_2, s32 *, 0x178) = (s32) M2C_FIELD(var_r5_2, s32 *, 0x1C8);
        M2C_FIELD(var_r5_2, s32 *, 0x17C) = (s32) M2C_FIELD(var_r5_2, s32 *, 0x1CC);
        M2C_FIELD(var_r5_2, s32 *, 0x1C8) = (s32) M2C_FIELD(var_r5_2, s32 *, 0x218);
        M2C_FIELD(var_r5_2, s32 *, 0x1CC) = (s32) M2C_FIELD(var_r5_2, s32 *, 0x21C);
        M2C_FIELD(var_r5_2, s32 *, 0x218) = (s32) M2C_FIELD(var_r5_2, s32 *, 0x268);
        M2C_FIELD(var_r5_2, s32 *, 0x21C) = (s32) M2C_FIELD(var_r5_2, s32 *, 0x26C);
        var_r5_2 += 0x280;
        var_ctr_2 -= 1;
        if (var_ctr_2 != 0) {
        goto loop_14;
        }
        var_r4_2 &= 7;
        if (var_r4_2 == 0) {
        goto block_18;
        }
        block_16:
        var_ctr_3 = var_r4_2;
        loop_17:
        M2C_FIELD(var_r5_2, s32 *, -0x18) = (s32) M2C_FIELD(var_r5_2, s32 *, 0x38);
        M2C_FIELD(var_r5_2, s32 *, -0x14) = (s32) M2C_FIELD(var_r5_2, s32 *, 0x3C);
        var_r5_2 += 0x50;
        var_ctr_3 -= 1;
        if (var_ctr_3 != 0) {
        goto loop_17;
        }
        block_18:
        M2C_FIELD(arg0, s32 *, 0x268) = -1;
        M2C_FIELD(arg0, s32 *, 0x26C) = -1;
        block_19:
        var_r7 += 1;
        var_r6_2 += 0x50;
        if (var_r7 < 8) {
        goto loop_10;
        }
        if ((s32) M2C_FIELD(arg0, s32 *, 0x38) != -1) {
        goto block_22;
        }
        M2C_FIELD(arg0, s32 *, 0x2B8) = 0;
        return arg0;
        block_22:
        if ((s32) M2C_FIELD(arg0, s32 *, 0x88) != -1) {
        goto block_24;
        }
        M2C_FIELD(arg0, s32 *, 0x2B8) = 1;
        return arg0;
        block_24:
        if ((s32) M2C_FIELD(arg0, s32 *, 0xD8) != -1) {
        goto block_26;
        }
        M2C_FIELD(arg0, s32 *, 0x2B8) = 2;
        return arg0;
        block_26:
        if ((s32) M2C_FIELD(arg0, s32 *, 0x128) != -1) {
        goto block_28;
        }
        M2C_FIELD(arg0, s32 *, 0x2B8) = 3;
        return arg0;
        block_28:
        if ((s32) M2C_FIELD(arg0, s32 *, 0x178) != -1) {
        goto block_30;
        }
        M2C_FIELD(arg0, s32 *, 0x2B8) = 4;
        return arg0;
        block_30:
        if ((s32) M2C_FIELD(arg0, s32 *, 0x1C8) != -1) {
        goto block_32;
        }
        M2C_FIELD(arg0, s32 *, 0x2B8) = 5;
        return arg0;
        block_32:
        if ((s32) M2C_FIELD(arg0, s32 *, 0x218) != -1) {
        goto block_34;
        }
        M2C_FIELD(arg0, s32 *, 0x2B8) = 6;
        return arg0;
        block_34:
        if ((s32) M2C_FIELD(arg0, s32 *, 0x268) != -1) {
        goto block_37;
        }
        M2C_FIELD(arg0, s32 *, 0x2B8) = 7;
        return arg0;
        block_37:
        return arg0;
        }
        s32 fn_8010942C(s32 arg0) {
        s32 temp_r5;
        s32 var_r7;
        var_r7 = 0;
        if ((void *) lbl_803863A8 != NULL) {
        goto block_2;
        }
        return -1;
        block_2:
        if (arg0 < 0) {
        goto block_4;
        }
        if (arg0 < 4) {
        goto block_5;
        }
        block_4:
        return -1;
        block_5:
        if (M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 << arg0)) {
        goto block_7;
        }
        return -1;
        block_7:
        temp_r5 = (arg0 * 4) + 0x2BC;
        if ((s32) M2C_FIELD(*(lbl_803863A8 + temp_r5), s32 *, 0x1E0) != arg0) {
        goto block_9;
        }
        var_r7 = 1;
        block_9:
        if ((s32) M2C_FIELD(*(lbl_803863A8 + temp_r5), s32 *, 0x230) != arg0) {
        goto block_11;
        }
        var_r7 = 1;
        block_11:
        if ((s32) M2C_FIELD(*(lbl_803863A8 + temp_r5), s32 *, 0x280) != arg0) {
        goto block_13;
        }
        var_r7 = 1;
        block_13:
        return var_r7;
        }
        u32 fn_801094CC(u32 arg0, u32 arg1) {
        s32 temp_r0;
        s32 temp_r3;
        if ((void *) lbl_803863A8 == NULL) {
        goto block_7;
        }
        if ((s32) arg0 >= 4) {
        goto block_7;
        }
        if ((s32) arg1 < 4) {
        goto block_4;
block_4:
    temp_r0 = M2C_FIELD(lbl_803863A8, s32 *, 0x2B8);
    if (temp_r0 >= 8) {
        goto block_7;
    }
    M2C_FIELD((lbl_803863A8 + (temp_r0 * 0x50)), u32 *, 0x38) = arg1;
    M2C_FIELD((lbl_803863A8 + (M2C_FIELD(lbl_803863A8, s32 *, 0x2B8) * 0x50)), u32 *, 0x3C) = arg0;
    temp_r3 = M2C_FIELD(lbl_803863A8, s32 *, 0x2B8);
    M2C_FIELD(lbl_803863A8, s32 *, 0x2B8) = (s32) (temp_r3 + 1);
    return (u32) temp_r3;
block_7:
    return arg0;
}
