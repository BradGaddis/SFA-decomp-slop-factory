#include "types.h"

extern u8 lbl_80386148;

s32 fn_800C54D8(void);
s32 fn_80194654(u32, u32, u32, u32, u32);
s32 fn_801952E4(s32);
void fn_80194930(s32);
u32 fn_8015FFD4(s32);
void fn_800C53EC(s32, s32);
void fn_8001A884(s32, s32, s32, s32);
void fn_80057CE0(void);

u32 fn_80057D18(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    u32 var_r31;
    u32 var_r27;
    u32 temp_r28;
    s32 var_r3;
    u32 var_r28;
    s32 temp_ret;
    s32 temp_r3;

    var_r31 = arg1;
    var_r27 = arg3;
    if ((s8) lbl_80386148 != 0) {
        var_r3 = (s32) fn_800C54D8();
    } else {
        var_r28 = 0;
        temp_r3 = fn_80194654(arg0, 1U, 0U, 3U, 0U);
        if (temp_r3 >= 0) {
            temp_ret = fn_801952E4(temp_r3);
            if (temp_ret > 0) {
                var_r28 = (u32) temp_ret;
            }
            fn_80194930(temp_r3);
        }
        var_r3 = (s32) var_r28;
    }
    if (var_r3 <= 0) {
        return 0U;
    }
    temp_r28 = (var_r3 + 0x1F) & 0xFFFFFFE0;
    if ((temp_r28 > arg2) && (arg2 != 0)) {
        return 0U;
    }
    if (var_r31 == 0) {
        var_r31 = fn_8015FFD4((s32) temp_r28);
        if (var_r31 == 0) {
            return 0U;
        }
    }
    if (var_r27 == 0) {
        var_r27 = (u32) fn_80057CE0;
    }
    if ((s8) lbl_80386148 != 0) {
        fn_800C53EC((s32) var_r31, (s32) var_r27);
    } else {
        fn_8001A884((s32) var_r31, (s32) arg0, (s32) temp_r28, (s32) var_r27);
    }
    return var_r31;
}
