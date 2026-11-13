#include "types.h"

extern s32 lbl_80385AF4;

u32 fn_80031934(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    s32 temp_r28;
    s32 temp_r4;
    u16 var_r29_2;
    u32 var_r29;
    u32 b0;

    var_r29_2 = (u16) arg1 - (u16) arg0;
    temp_r28 = (s32) arg3 / (s32) lbl_80385AF4;
    if ((s32) var_r29_2 > 0x8000) {
        var_r29_2 += 0xFFFF0000;
    }
    if (fn_801F6038((s32) var_r29_2, (s32) arg1) <= temp_r28) {
        return (u32) (u16) arg1;
    }
    temp_r4 = var_r29_2 * arg2;
    var_r29 = (temp_r4 / (s32) lbl_80385AF4) / 100;
    if (fn_801F6038((s32) var_r29, temp_r4) < temp_r28) {
        var_r29 = (u32) temp_r28;
        if ((s32) (var_r29_2 >> 0x1FU) != 0) {
            var_r29 = (u32) -temp_r28;
        }
    }
    return (u32) (u16) ((u16) arg0 + var_r29);
}
