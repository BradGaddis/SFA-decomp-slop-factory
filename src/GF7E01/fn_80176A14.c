#include "types.h"

extern u32 fn_8012D470();
__declspec(section ".data") extern u8 lbl_802FBAC0[];
extern u32 lbl_80386A44;
extern s32 fn_80175658(void *, u32, void *);
extern void DCFlushRangeNoSync(void *, u32);

typedef struct {
    f32 f;
    u32 u;
} Pair;

u32 fn_80176A14(u8 *arg0, u32 arg1, u32 arg2, f32 farg0) {
    f32 sp8;
    s32 bits;
    s32 cls;
    s32 mask;
    u32 i;
    u32 orig;
    u8 *p;
    u8 *base;
    u32 idx;

    orig = arg2;
    sp8 = farg0;
    bits = *(s32 *)(void *)&sp8;
    mask = bits & 0x7F800000;
    switch (mask) {
    case 0x7F800000:
        if (bits & 0x7FFFFF) {
            cls = 1;
        } else {
            cls = 2;
        }
        break;
    case 0:
        if (bits & 0x7FFFFF) {
            cls = 5;
        } else {
            cls = 3;
        }
        break;
    default:
        cls = 4;
        break;
    }
    if (cls == 1) {
        return -1U;
    }
    if (*(u32 *)lbl_802FBAC0 >= lbl_80386A44) {
        return -1U;
    }
    p = arg0;
    i = 0;
    while (i < arg1) {
        if (arg2 & 1) {
            DCFlushRangeNoSync(*(void **)p, *(u32 *)(p + 4));
        }
        arg2 >>= 1;
        i += 1;
        p += 8;
    }
    if (orig != 0) {
        fn_8012D470();
    }
    idx = *(u32 *)lbl_802FBAC0;
    base = *(u8 **)(lbl_802FBAC0 + 0x1C);
    ((f32 *) base)[idx * 2] = farg0;
    ((Pair *)(*(u8 **)(lbl_802FBAC0 + 0x1C)))[*(u32 *)lbl_802FBAC0].u =
        fn_80175658(arg0, arg1, base);
    *(u32 *)lbl_802FBAC0 = *(u32 *)lbl_802FBAC0 + 1;
    return 0U;
}
