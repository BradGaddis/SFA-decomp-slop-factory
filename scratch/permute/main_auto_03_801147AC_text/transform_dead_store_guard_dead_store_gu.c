#include "types.h"

extern u8 *lbl_80386420;

u32 fn_801147AC(u32 arg0) {
    if (((s16) arg0 < 0x100) && ((s16) arg0 >= 0) && ((void *) lbl_80386420 != NULL) && ((s8) M2C_FIELD((lbl_80386420 + ((s16) arg0 * 2)), u8 *, 0x60) == -2)) {
        return 1U;
    }
    return 0U;
}

s8 fn_801147F4(void) {
    s8 var_r3;
    u8 var_r0;
    u8 var_r0_2;
    u8 var_r0_3;
    u8 var_r0_4;

    var_r3 = 0;
    if (((void *) lbl_80386420 != NULL) && (0 >= 0) && (0 < 4)) {
        var_r0 = M2C_FIELD(lbl_80386420, u8 *, 0x2BC);
    } else {
        var_r0 = -1U;
    }
    if ((s8) var_r0 > 0) {
        var_r3 = 1;
    }
    if (((void *) lbl_80386420 != NULL) && (1 >= 0) && (1 < 4)) {
        var_r0_2 = M2C_FIELD(lbl_80386420, u8 *, 0x2BD);
    } else {
        var_r0_2 = -1U;
    }
    if ((s8) var_r0_2 > 0) {
        var_r3 += 1;
    }
    if (((void *) lbl_80386420 != NULL) && (2 >= 0) && (2 < 4)) {
        var_r0_3 = M2C_FIELD(lbl_80386420, u8 *, 0x2BE);
    } else {
        var_r0_3 = -1U;
    }
    if ((s8) var_r0_3 > 0) {
        var_r3 += 1;
    }
    if (((void *) lbl_80386420 != NULL) && (3 >= 0) && (3 < 4)) {
        var_r0_4 = M2C_FIELD(lbl_80386420, u8 *, 0x2BF);
    } else {
        var_r0_4 = -1U;
    }
    if ((s8) var_r0_4 > 0) {
        return (s8) (var_r3 + 1);
    }
    return var_r3;
}

u32 fn_801148EC(u32 arg0) {
    void *temp_r3;

    if (((void *) lbl_80386420 != NULL) && ((s8) arg0 >= 0) && ((s8) arg0 < 4)) {
        temp_r3 = lbl_80386420 + (s8) arg0;
        M2C_FIELD(temp_r3, s8 *, 0x2BC) = (s8) M2C_ERROR(/* Read from unset register $r4 */);
        return (u32) temp_r3;
    }
    return arg0;
}

s32 fn_80114918(void) {
    if ((void *) lbl_80386420 != NULL) {
        if ((s8) M2C_FIELD(lbl_80386420, u8 *, 0x2BC) == 0) {
            return 0;
        }
        if ((s8) M2C_FIELD(lbl_80386420, u8 *, 0x2BD) == 0) {
            return 1;
        }
        if ((s8) M2C_FIELD(lbl_80386420, u8 *, 0x2BE) == 0) {
            return 2;
        }
        if ((s8) M2C_FIELD(lbl_80386420, u8 *, 0x2BF) == 0) {
            return 3;
        }
        /* Duplicate return node #9. Try simplifying control flow for better match */
        return -1;
    }
    return -1;
}

void *fn_8011497C(void) {
    if ((void *) lbl_80386420 != NULL) {
        return lbl_80386420 + 0x2B0;
    }
    return NULL;
}

s16 fn_80114998(void) {
    if ((void *) lbl_80386420 == NULL) {
        return -1;
    }
    return M2C_FIELD(lbl_80386420, s16 *, 0x3C);
}

void fn_801149B4(s16 arg0) {
    if ((void *) lbl_80386420 != NULL) {
        M2C_FIELD(lbl_80386420, s16 *, 0x3C) = (s16) (arg0 & ((s32) (-arg0 & ~arg0) >> 0x1F));
    }
}

void fn_801149DC(void *arg0) {
    if (((void *) lbl_80386420 != NULL) && ((u32) M2C_FIELD(lbl_80386420, u32 *, 0x5C) != 1U)) {
        M2C_FIELD(lbl_80386420, f32 *, 0x50) = (f32) M2C_FIELD(arg0, f32 *, 0);
        M2C_FIELD(lbl_80386420, f32 *, 0x54) = (f32) M2C_FIELD(arg0, f32 *, 4);
        if (M2C_FIELD(lbl_80386420, f32 *, 0x54)) M2C_FIELD(lbl_80386420, f32 *, 0x58) = (f32) M2C_FIELD(arg0, f32 *, 8);
        M2C_FIELD(lbl_80386420, u32 *, 0x5C) = 1U;
    }
}
