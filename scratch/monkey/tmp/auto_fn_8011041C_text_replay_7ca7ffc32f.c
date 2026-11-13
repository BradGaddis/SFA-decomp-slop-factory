#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2D20;
extern void *lbl_803863F8;

u32 fn_8011041C(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    s32 var_r5;
    u16 var_r4;
    u32 var_r3;
    void *temp_r31;
    u8 *temp_r4;
    void *var_r7;

    var_r3 = arg0;
    if (((void *) lbl_803863F8 != NULL) && ((u8) var_r3 < 8U)) {
        temp_r4 = (u8 *)&lbl_802A2D20 + ((var_r3 * 0x10) & 0xFF0);
        temp_r31 = temp_r4 + 0x24;
        M2C_FIELD(temp_r4, s8 *, 0x24) = 0;
        var_r3 = fn_8010E49C(arg2);
        if ((s32) var_r3 == 0) {
            M2C_FIELD(temp_r31, s8 *, 1) = 0;
            M2C_FIELD(temp_r31, s8 *, 2) = 0;
            return var_r3;
        }
        if ((s16) M2C_FIELD(temp_r31, s16 *, 4) <= 0) {
            M2C_FIELD(temp_r31, s8 *, 1) = 1;
            M2C_FIELD(temp_r31, s8 *, 2) = 1;
            return var_r3;
        }
        var_r5 = 0;
        if ((void *) lbl_803863F8 == NULL) {
            var_r5 = -1;
        } else {
            var_r4 = M2C_FIELD(lbl_803863F8, u16 *, 8);
            var_r7 = M2C_FIELD(lbl_803863F8, void **, 0x18);
            if ((s32) var_r4 > 0) {
loop_15:
                if ((s32) var_r4 > 0) {
                    if ((void *) lbl_803863F8 == (u32) (void *) M2C_FIELD(var_r7, u32 *, 0x10)) {
                        var_r3 = M2C_FIELD(arg1, M2C_UNK *, 0);
                        if (var_r3 == (u32) M2C_FIELD(var_r7, u32 *, 0x1F4)) {
                            var_r5 += 1;
                        }
                        var_r4 -= 1;
                    }
                    var_r7 = M2C_FIELD(var_r7, void **, 0x18);
                    goto loop_15;
                }
            }
        }
        if (var_r5 != 0) {
            M2C_FIELD(temp_r31, s8 *, 1) = 0;
            M2C_FIELD(temp_r31, s8 *, 2) = 1;
            return 0U;
        }
        M2C_FIELD(temp_r31, s8 *, 1) = 0;
        M2C_FIELD(temp_r31, s8 *, 2) = 0;
        /* Duplicate return node #19. Try simplifying control flow for better match */
        return var_r3;
    }
    return var_r3;
}
