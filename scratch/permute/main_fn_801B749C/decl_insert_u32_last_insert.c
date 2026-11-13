#include "types.h"

__declspec(section ".data") extern u32 lbl_8036AAA0;
__declspec(section ".data") extern M2C_UNK lbl_8036AAAC;

    extern M2C_UNK fn_801B7580;
void fn_801B749C(u32 arg0, u32 arg1, u32 arg2) {
    M2C_UNK *var_r6_2;
    s32 temp_cr0_eq;
    s32 var_ctr;
    s32 var_r0;
    u32 var_r5;
    u8 *var_r6;
    u32 b0;

    var_r5 = arg2;
    if (((s32) arg1 == 8) && ((s32) var_r5 == 0)) {
        var_r5 = (u32) fn_801B7580;
    }
    temp_cr0_eq = arg0 == 0;
    if (temp_cr0_eq != 0) {
        var_r6 = M2C_FIELD(&lbl_8036AAAC, void **, 0x58);
        var_ctr = M2C_FIELD(&lbl_8036AAAC, s32 *, 0x54);
        if ((s32) M2C_FIELD(&lbl_8036AAAC, s32 *, 0x54) > 0) {
            do {
                if ((s32) M2C_FIELD(var_r6, s32 *, 0x188) == 2) {
                    *((arg1 * 4) + (var_r6 + 0x190)) = var_r5;
                }
                var_r6 += 0x1380;
                var_ctr -= 1;
            } while (var_ctr != 0);
        }
        var_r6_2 = &lbl_8036AAAC;
        goto block_17;
    }
    lbl_8036AAA0 = arg0;
    if (temp_cr0_eq != 0) {
        var_r0 = -1;
    } else if ((s32) M2C_FIELD(arg0, s32 *, 0x188) != 2) {
        var_r0 = -1;
    } else {
        var_r0 = 0;
    }
    if (var_r0 != 0) {
        fn_801B4FC4(0, -0xFCFDFE);
        return;
    }
    var_r6_2 = (int *) (arg0 + 0x190);
block_17:
    *(var_r6_2 + (arg1 * 4)) = var_r5;
    fn_801BE2E4();
}
