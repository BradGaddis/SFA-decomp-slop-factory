#include "types.h"

extern f32 lbl_802FA2B0[];

s32 fn_80180BF4(void *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5,
                f32 arg6, f32 arg7, f32 arg8, f32 arg9, f32 arg10) {
    lbl_802FA2B0[0x30 / 4] = lbl_802FA2B0[0x30 / 4] - (lbl_802FA2B0[0x00 / 4] * arg1)
                           - (lbl_802FA2B0[0x10 / 4] * arg2) - (lbl_802FA2B0[0x20 / 4] * arg3);
    lbl_802FA2B0[0x34 / 4] = lbl_802FA2B0[0x34 / 4] - (lbl_802FA2B0[0x04 / 4] * arg1)
                           - (lbl_802FA2B0[0x14 / 4] * arg2) - (lbl_802FA2B0[0x24 / 4] * arg3);
    lbl_802FA2B0[0x38 / 4] = lbl_802FA2B0[0x38 / 4] - (lbl_802FA2B0[0x08 / 4] * arg1)
                           - (lbl_802FA2B0[0x18 / 4] * arg2) - (lbl_802FA2B0[0x28 / 4] * arg3);
    lbl_802FA2B0[0x3C / 4] = lbl_802FA2B0[0x3C / 4] - (lbl_802FA2B0[0x0C / 4] * arg1)
                           - (lbl_802FA2B0[0x1C / 4] * arg2) - (lbl_802FA2B0[0x2C / 4] * arg3);
    return (s32) lbl_802FA2B0;
}
