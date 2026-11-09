#include "types.h"

extern s32 lbl_8038605C;
extern s32 lbl_80386060;
extern s32 lbl_80386064;
extern u32 lbl_802D1D60[][2];
extern u8 lbl_802D1E88[];

typedef struct Item { u32 f0; u32 f4; u32 f8; u32 fC; u32 f10; } Item;

extern void fn_8001A598(u32 a, void *out);
extern void fn_8001B220(u32 a, u32 b, u32 c);

s32 fn_800A96F4(u32 arg0) {
    u8 buf[0x50];
    s32 ret;
    s32 n;
    Item *it;
    if (lbl_8038605C <= 0) return -1;
    ret = 0;
    fn_8001A598(arg0, buf);
    if (*(s16 *) (buf + 0x38) == 3) {
        n = lbl_80386060;
        it = (Item *) (lbl_802D1E88 + n * 0x14);
        lbl_802D1D60[it->f0][0] = it->f8;
        lbl_802D1D60[it->f0][1] = it->fC;
        lbl_80386060 = n + 1;
        fn_8001B220(lbl_802D1D60[it->f0][0], it->f4, lbl_802D1D60[it->f0][1]);
    } else {
        ret = -1;
        lbl_80386064 |= 0x80;
    }
    return ret;
}
