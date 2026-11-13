#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80249D7C;
extern u32 lbl_80386120;
extern u8 lbl_80386148;

u32 fn_800B15AC(u32 arg0) {
extern void fn_800B16CC(void);
    s32 temp_r3;
    s32 temp_ret;
    s32 var_r29;
    s32 var_r30;
    u32 temp_r3_2;

    if ((arg0 < 0) || ((s32) arg0 >= 0xA)) {
        return -1U;
    }
    if ((s8) lbl_80386148 != 0) {
        var_r29 = (fn_800C54D8() + 0x1F) & 0xFFFFFFE0;
    } else {
        temp_r3 = fn_80194654(*((u8 *)&lbl_80249D7C + (arg0 * 4)), 1U, 0U, 3U, 0U);
        if ((temp_r3 < 0) != 0) {
            var_r30 = 0;
        } else {
            temp_ret = fn_801952E4(temp_r3);
            var_r30 = temp_ret;
            fn_80194930((u32) temp_r3, (u32) (u64) temp_ret, 0);
        }
        var_r29 = (var_r30 + 0x1F) & 0xFFFFFFE0;
    }
    if ((u32) lbl_80386120 != 0) {
        fn_80160030((s32) lbl_80386120);
    }
    temp_r3_2 = fn_8015FFD4(var_r29);
    lbl_80386120 = temp_r3_2;
    if (temp_r3_2 == 0) {
        return -1U;
    }
    if ((s8) lbl_80386148 != 0) {
        fn_800C53EC((s32) temp_r3_2, (s32) fn_800B16CC);
    } else {
        fn_8001A884((s32) temp_r3_2, *((u8 *)&lbl_80249D7C + (arg0 * 4)), var_r29, (s32) fn_800B16CC);
    }
    return 0U;
}
