#include "types.h"

extern u8 lbl_802A2B60[];
extern f32 lbl_802A2B50[];
extern f32 lbl_13_rodata_188;
extern void fn_8005520C(s32, s32, s32, f32, s32, void *, void *, void *);

void fn_13_2488(s32 unused, u8 *arg1) {
    s32 v = *(s32 *)(lbl_802A2B60 + 0x188);
    s16 a = *(s16 *)(arg1 + 0x16);
    s16 b = *(s16 *)(arg1 + 0x14);
    s16 c = *(s16 *)(arg1 + 0x18);

    fn_8005520C(v, a, b, lbl_13_rodata_188, c, lbl_802A2B50, lbl_802A2B50, arg1);
}
