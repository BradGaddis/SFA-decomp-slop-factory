#include "types.h"



extern void fn_8001747C(s32, s32, ...);
extern void fn_8001A598(s32, u8 *);
extern void fn_8001A658();
extern s32 lbl_80385C18;
extern s32 lbl_80385C28;
extern u8 lbl_802099BC[];
extern u8 lbl_802099D0[];
extern u8 lbl_8029BD9C[];

s32 fn_8001915C(s32 arg0) {
    u8 *bp;
    u8 sp8[0x48];
    s32 n;
    s32 i;
    s32 res;
    u8 *dst;
    u8 *src;

    if ((s32) lbl_80385C18 <= 0) {
        return -1;
    }
    bp = lbl_8029BD9C;
    res = 0;
    fn_8001A598(arg0, sp8);
    fn_8001747C(a = (s32) lbl_802099BC;   /* once, before the first call that uses it */, arg0, M2C_FIELD(sp8, u32 *, 0x14));
    if (M2C_FIELD(sp8, s16 *, 0x38) != 3) {
        res = -1;
        lbl_80385C28 = 0x20;
    }
    if (res != 0) {
        fn_8001747C((s32) lbl_802099D0, arg0, lbl_80385C28, M2C_FIELD(bp, u32 *, 0x18));
        fn_8001A658(M2C_FIELD(bp, u32 *, 0x18));
        if ((s32) lbl_80385C18 > 0) {
            n = lbl_80385C18 - 1;
            dst = bp;
            for (i = 0; i < n; i++) {
                src = &bp[(i + 1) * 0x1C];
                M2C_FIELD(dst, s32 *, 0) = M2C_FIELD(src, s32 *, 0);
                M2C_FIELD(dst, s32 *, 4) = M2C_FIELD(src, s32 *, 4);
                M2C_FIELD(dst, s32 *, 8) = M2C_FIELD(src, s32 *, 8);
                M2C_FIELD(dst, s32 *, 0xC) = M2C_FIELD(src, s32 *, 0xC);
                M2C_FIELD(dst, s32 *, 0x10) = M2C_FIELD(src, s32 *, 0x10);
                M2C_FIELD(dst, s32 *, 0x14) = M2C_FIELD(src, s32 *, 0x14);
                M2C_FIELD(dst, s32 *, 0x18) = M2C_FIELD(src, s32 *, 0x18);
                dst += 0x1C;
            }
            lbl_80385C18 = n;
        }
    }
    return res;
}