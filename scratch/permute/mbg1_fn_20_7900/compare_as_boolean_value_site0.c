#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_20_bss_18;
__declspec(section ".data") extern u32 lbl_20_data_B7FC;
__declspec(section ".data") extern s32 lbl_20_data_B800;

s8 fn_20_7900(u32 arg0) {
    u32 temp_r0;
    u32 var_ctr;
    u32 var_r7;
    u8 var_r8;

    if ((s8) M2C_FIELD(&lbl_20_bss_18, u8 *, 0x376) == 0) {
        M2C_FIELD(&lbl_20_bss_18, u8 *, 0x375) = 0U;
        M2C_FIELD(&lbl_20_bss_18, u8 *, 0x376) = 1U;
    }
    temp_r0 = arg0 >> 0x10U;
    var_r7 = lbl_20_data_B7FC;
    var_r8 = M2C_FIELD(&lbl_20_bss_18, u8 *, 0x375);
    var_ctr = temp_r0;
    if ((temp_r0 > 0U) != 0) {
        do {
            var_r8 = var_r7 & 3;
            if ((s32) var_r8 != 3) {
                if ((s32) var_r8 < 3) {
                    if ((s32) var_r8 != 0) {
                        if ((s32) var_r8 < 0) {

                        } else {
                            var_r7 = var_r7 >> 1U;
                        }
                    } else {
                        goto block_9;
                    }
                }
            } else {
block_9:
                var_r7 = (var_r7 >> 1U) | lbl_20_data_B800;
            }
            var_ctr -= 1;
        } while (var_ctr != 0);
    }
    M2C_FIELD(&lbl_20_bss_18, u8 *, 0x375) = var_r8;
    lbl_20_data_B7FC = var_r7;
    if (var_r7 & 1) {
        return (s8) M2C_FIELD(&lbl_20_bss_18, u8 *, 0x374);
    }
    return (s8) -(s8) M2C_FIELD(&lbl_20_bss_18, u8 *, 0x374);
}
