#include "types.h"

extern "C" {
extern u32 lbl_802D2878[];
extern void fn_801818A4(void *);
extern s32 fn_8017528C(void);
extern void fn_80176A14(void *, f32);
}

void fn_800D6B68(void *arg0, f32 arg1) {
    u32 *g;
    s32 idx;
    s32 off;
    s32 n;
    s32 idx2;
    s32 m;

    g = lbl_802D2878;
    fn_801818A4(arg0);
    idx = (s32)g[1];
    off = idx * 8;
    n = fn_8017528C();
    *(u32 *)((u8 *)g + off + 0xC) = (u32)(n - (s32)*(u32 *)((u8 *)g + off + 8));
    idx2 = (s32)g[1];
    g[1] = idx2 + 1;
    g[0] |= 1 << idx2;
    fn_80176A14((u8 *)g + 8, arg1);
    m = (s32)g[1] - 1;
    g[1] = m;
    g[0] &= ~(1 << m);
}
