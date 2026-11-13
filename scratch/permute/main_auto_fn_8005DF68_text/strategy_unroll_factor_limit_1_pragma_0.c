#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern u8 lbl_802A2B60[];
extern u8 lbl_80227EB0[];
extern u32 lbl_80385B14;
extern f32 lbl_80387AF8;

extern f32 fn_8005AE7C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, void *arg4,
                        void *arg5, void *arg6, u32 arg7);
extern f32 fn_80059348(u32 arg0, u32 arg1, u32 arg2, u32 arg3, void *arg4,
                       void *arg5, void *arg6);
extern s32 fn_80101F3C(u32 arg0);

f32 fn_8005DF68(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    f32 v = lbl_80387AF8;
    u8 *e = lbl_80227EB0;

    if (*(u16 *)(lbl_802A2B60 + 0x14A) & 8) {
        return v;
    }
    if (lbl_80385B14 >= 4) {
        return fn_80059348(arg0, arg1, arg2, arg3, e + 0x10, e + 0x150,
                           e + 0x990);
    }
    if (*(u8 *)(lbl_802A2B60 + 0x13D) == 1) {
        if (fn_80101F3C(lbl_80385B14) == 0) {
            return lbl_80387AF8;
        }
    }
    switch (arg0) {
    case 0:
    case 1:
    case 2:
    case 3:
        if (*(s8 *)(lbl_802A2B60 + arg0 * 0x48 + 0x16) == 0 &&
            lbl_80385B14 != arg0) {
            v = fn_8005AE7C(arg0, arg1, arg2, arg3, e + 0x10, e + 0x150, e + 0x990, arg4);
        }
        break;
    case 6:
        v = fn_8005AE7C(arg0, arg1, arg2, arg3, e + 0x10, e + 0x150, e + 0x990,
                        arg4);
        break;
    }
    return v;
}
