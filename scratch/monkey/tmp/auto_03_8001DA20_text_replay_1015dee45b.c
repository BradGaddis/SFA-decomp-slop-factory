#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;

u32 fn_8001DA20(u32 arg0, u32 arg1) {
    s32 temp_r0;
    u32 *temp_r3;
    u32 *var_r7;

    if ((s32) arg0 >= 0) {
        if ((s32) arg0 >= 4) {
            goto block_2;
        }
        if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 << arg0))) {
            var_r7 = NULL;
        } else {
            temp_r0 = arg0 * 0x48;
            var_r7 = (unsigned int *) (*((u8 *)&lbl_802A2B60 + temp_r0));
            if (var_r7 != NULL) {
                if ((u32) *var_r7 == (u32) M2C_FIELD(((u8 *)&lbl_802A2B60 + temp_r0), u32 *, 4)) {

                } else {
                    goto block_8;
                }
            } else {
block_8:
                var_r7 = NULL;
            }
            if (var_r7 != NULL) {
                if (M2C_FIELD(var_r7, u8 *, 5) & 8) {

                } else {
                    goto block_12;
                }
            } else {
block_12:
                var_r7 = NULL;
            }
        }
    } else {
block_2:
        var_r7 = NULL;
    }
    if (var_r7 == NULL) {
        var_r7 = NULL;
    } else {
        temp_r3 = M2C_FIELD(var_r7, u32 **, 0xF0);
        if (temp_r3 == NULL) {

        } else if (M2C_FIELD(temp_r3, u8 *, 5) & 8) {
            var_r7 = temp_r3;
        }
    }
    if (var_r7 != NULL) {
        M2C_FIELD(arg1, f32 *, 0) = (f32) M2C_FIELD(var_r7, f32 *, 0x80);
        M2C_FIELD(arg1, f32 *, 4) = (f32) M2C_FIELD(var_r7, f32 *, 0x84);
        M2C_FIELD(arg1, f32 *, 8) = (f32) M2C_FIELD(var_r7, f32 *, 0x88);
        return arg1;
    }
    return 0U;
}

u32 fn_8001DB04(u32 arg0) {
    s32 temp_r0;
    u32 *var_r3;
    void *temp_r4;

    if ((s32) arg0 >= 0) {
        if ((s32) arg0 >= 4) {
            goto block_2;
        }
        if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 << arg0))) {
            var_r3 = NULL;
        } else {
            temp_r0 = arg0 * 0x48;
            var_r3 = (unsigned int *) (*((u8 *)&lbl_802A2B60 + temp_r0));
            if (var_r3 != NULL) {
                if ((u32) *var_r3 == (u32) M2C_FIELD(((u8 *)&lbl_802A2B60 + temp_r0), u32 *, 4)) {

                } else {
                    goto block_8;
                }
            } else {
block_8:
                var_r3 = NULL;
            }
            if (var_r3 != NULL) {
                if (M2C_FIELD(var_r3, u8 *, 5) & 8) {

                } else {
                    goto block_12;
                }
            } else {
block_12:
                var_r3 = NULL;
            }
        }
    } else {
block_2:
        var_r3 = NULL;
    }
    if (var_r3 == NULL) {
        return 0U;
    }
    temp_r4 = M2C_FIELD(var_r3, void **, 0xF0);
    if (temp_r4 != NULL) {
        if (M2C_FIELD(temp_r4, u8 *, 5) & 8) {
            return (u32) temp_r4;
        }
        /* Duplicate return node #19. Try simplifying control flow for better match */
        return (u32) var_r3;
    }
    return (u32) var_r3;
}

u32 fn_8001DBB8(u32 arg0) {
    s32 temp_r0;
    u32 *var_r3;

    if ((s32) arg0 >= 0) {
        if ((s32) arg0 >= 4) {
            /* Duplicate return node #2. Try simplifying control flow for better match */
            return 0U;
        }
        if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 << arg0))) {
            return 0U;
        }
        temp_r0 = arg0 * 0x48;
        var_r3 = (unsigned int *) (*((u8 *)&lbl_802A2B60 + temp_r0));
        if (var_r3 != NULL) {
            if ((u32) *var_r3 == (u32) M2C_FIELD(((u8 *)&lbl_802A2B60 + temp_r0), u32 *, 4)) {

            } else {
                goto block_8;
            }
        } else {
block_8:
            var_r3 = NULL;
        }
        if (var_r3 != NULL) {
            if (!(M2C_FIELD(var_r3, u8 *, 5) & 8)) {
                /* Duplicate return node #11. Try simplifying control flow for better match */
                return 0U;
            }
            return (u32) var_r3;
        }
        return 0U;
    }
    return 0U;
}
