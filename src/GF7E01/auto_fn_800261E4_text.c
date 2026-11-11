#include "types.h"

extern f32 lbl_803870B8;
extern f32 lbl_803870BC;
extern u8 lbl_802A2B50[];
extern u8 lbl_802A2B60[];
extern u8 lbl_802A3050[];

extern u8 *fn_80025BE4(u8 *arg0);
extern f32 fn_80030E34(void *arg0, u32 arg1, u8 *arg2, u8 *arg3, f32 arg4);
extern void fn_8015E8A8(void *arg0, u8 *arg1, u32 arg2);
extern void fn_8015E904(void *arg0, void *arg1);
extern f32 fn_80028884(u32 arg0, u32 arg1, u32 arg2, void *arg3, u8 *arg4, s32 arg5);

f32 fn_800261E4(u32 arg0, u32 arg1, u8 *arg2, s32 arg3) {
    u8 b20[0x10] __attribute__((aligned(16)));
    u8 b10[0x10] __attribute__((aligned(16)));
    u8 *ret;
    s32 off;
    u8 *tbl;

    if (arg3 < 0 || arg3 >= 0xA8 || arg2 == NULL) {
        return lbl_803870B8;
    }
    tbl = lbl_802A3050;
    off = arg3 * 0x28;
    ret = fn_80025BE4(arg2);
    if (ret != NULL) {
        if (fn_80030E34(b20, arg1, ret + 0x90, ret + 0x40,
                        (f32) * (s16 *)(tbl + off) / lbl_803870BC) <=
            lbl_803870B8) {
            return lbl_803870B8;
        }
    } else {
        fn_8015E8A8(b20, arg2 + 0x70, arg1);
    }
    if (arg3 < 0 || arg3 >= 0xA8) {
        return lbl_803870B8;
    }
    fn_8015E904(b10, b20);
    return fn_80028884(*(u32 *)(lbl_802A2B60 + 0x190), arg0, arg1, b10,
                       lbl_802A2B50, arg3);
}
