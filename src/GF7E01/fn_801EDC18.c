#include "types.h"

M2C_UNK TRK_flush_cache(u32, M2C_UNK);
M2C_UNK fn_80003488(u32, void *, M2C_UNK);
__declspec(section ".data") extern M2C_UNK gTRKCPUState;
__declspec(section ".data") extern M2C_UNK gTRKInterruptVectorTable;
__declspec(section ".data") extern u32 lbl_80298430[];
__declspec(section ".data") extern u32 lbl_80383F60;

void fn_801EDC18(void) {
    s32 *var_r5;
    u32 temp_r29;
    s32 var_r30;
    u32 temp_r6;
    u32 var_r27;

    if ((lbl_80383F60 <= 0x44U) && (lbl_80383F60 + 0x4000 > 0x44U) && (M2C_FIELD(&gTRKCPUState, s32 *, 0x238) & 3)) {
        var_r5 = (s32 *)0x44;
    } else {
        var_r5 = (s32 *)0x80000044;
    }
    temp_r29 = *var_r5;
    var_r30 = 0;
    do {
        if ((temp_r29 & (1 << var_r30)) && (var_r30 != 4)) {
            temp_r6 = lbl_80298430[var_r30];
            if ((temp_r6 >= lbl_80383F60) && (temp_r6 < lbl_80383F60 + 0x4000) && (M2C_FIELD(&gTRKCPUState, s32 *, 0x238) & 3)) {
                var_r27 = temp_r6;
            } else if ((temp_r6 >= 0x7E000000U) && (temp_r6 <= 0x80000000U)) {
                var_r27 = temp_r6;
            } else {
                var_r27 = (temp_r6 & 0x3FFFFFFF) | 0x80000000;
            }
            fn_80003488(var_r27, (u8 *)&gTRKInterruptVectorTable + temp_r6, 0x100);
            TRK_flush_cache(var_r27, 0x100);
        }
        var_r30 += 1;
    } while (var_r30 <= 0xE);
}
