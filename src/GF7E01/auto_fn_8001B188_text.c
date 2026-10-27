#include "types.h"

extern void fn_8001B2B8();
extern s32 lbl_80385C78;

u32 fn_8001B188(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6) {
    u8 sp8[0x28];
    u32 var_r3;

    DCInvalidateRange(arg1, arg2, arg2);
    lbl_80385C78 = 0;
    var_r3 = fn_80145DD8((u32) sp8, 0U, 1U, 1U, arg0, arg1, (arg2 + 0x1F) & 0xFFFFFFE0, (u32) &fn_8001B2B8);
    while ((s32) lbl_80385C78 == 0) {
        var_r3 = fn_80136388(var_r3);
    }
    return 0U;
}
