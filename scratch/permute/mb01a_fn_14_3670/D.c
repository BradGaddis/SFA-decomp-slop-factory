#include "types.h"

extern const f32 lbl_14_rodata_A8;
extern const f32 lbl_14_rodata_B8;
extern const f32 lbl_14_rodata_E8;
extern const f32 lbl_14_rodata_1B4;
extern f32 lbl_80385B08;

u32 fn_8003BF68(u32, u32, u32, f32);

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) > (b) ? (b) : (a))
void fn_14_3670(u8 *self) {
    u8 *p;
    p = *(u8 **)(*(u8 **)(self + 0x10) + 0x10);
    if ((*(s16 *)(p + 0xC4) == 4 || *(s16 *)(p + 0xC4) == 5) &&
        *(f32 *)(p + 0xCC) < lbl_14_rodata_1B4) {
        *(f32 *)(self + 0xC4) = *(f32 *)(self + 0xC4) + lbl_80385B08 / lbl_14_rodata_E8;
    } else {
        *(f32 *)(self + 0xC4) = *(f32 *)(self + 0xC4) - lbl_80385B08 / lbl_14_rodata_E8;
    }
    {
        f32 v = *(f32 *)(self + 0xC4);
        f32 lo = lbl_14_rodata_A8;
        f32 m;
        if (lo > v) m = lo; else m = v;
        if (m > lbl_14_rodata_B8) {
            v = lbl_14_rodata_B8;
        } else {
            if (lo > v) m = lo; else m = v;
            v = m;
        }
        *(f32 *)(self + 0xC4) = v;
    }
    *(s32 *)(self + 0x90) = fn_8003BF68(0x31C7, 0xE38, 0, *(f32 *)(self + 0xC4));
}
