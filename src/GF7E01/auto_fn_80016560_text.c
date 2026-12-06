#include "types.h"

extern u8 lbl_80299748[];
extern s16 lbl_80385BB4;
extern s16 lbl_80385BBC;
extern s16 lbl_80385BC2;
extern f32 lbl_80385BC8;
extern u32 lbl_80385BA8;
extern u64 fn_80135BAC(void *, s32);

s32 fn_80016560(s32 a0, s32 a1, s16 a2) {
    u8 *base;
    u8 *p;
    s16 *t;
    s32 idx;
    s32 v25;
    s32 v6;
    s32 v30;
    s32 dt;
    s32 v;
    s32 ret;
    u32 q;
    f32 f1;
    f32 f0;

    ret = 0;
    base = lbl_80299748;
    if (lbl_80385BC2 == 0)
        goto end;
    if (*(s16 *)(base + 0xEF0 + a0 * 2) == 0)
        goto end;
    idx = a1 * 2;
    v25 = *(s16 *)((u8 *)&lbl_80385BB4 + idx);
    if (v25 >= 0xF)
        goto end;
    v6 = *(s16 *)((u8 *)&lbl_80385BBC + idx);
    t = (s16 *)(base + 0x290 + a1 * 0x20);
    v30 = t[v25];

    if (v6 < 0x100) {
        p = (u8 *)(base + 0x2F0) + (a1 * 0x400 + v6 * 4 - 4);
        dt = (s32)((u32)fn_80135BAC(base + 0x260, a1) - lbl_80385BA8);
        q = (*(u32 *)0x800000F8 >> 2) / 60;
        f1 = (f32)dt;
        f0 = lbl_80385BC8 / (f32)q;
        v = (s32)(f1 * f0);
        if (v > *(s16 *)(p + 0)) {
            *(s16 *)(p + 4) = (s16)v;
            *(s16 *)((u8 *)&lbl_80385BBC + idx) = (s16)(v6 + 1);
            *(s16 *)(p + 6) = (s16)v30;
        }
    } else {
        p = (u8 *)(base + 0x2F0) + (a1 * 0x400 + 0x3FC);
        dt = (s32)((u32)fn_80135BAC(base + 0x260, a1) - lbl_80385BA8);
        q = (*(u32 *)0x800000F8 >> 2) / 60;
        f1 = (f32)dt;
        f0 = lbl_80385BC8 / (f32)q;
        v = (s32)(f1 * f0);
        *(s16 *)(p + 0) = (s16)v;
        *(s16 *)(p + 2) = -0x1000;
    }

    v25 = v25 + 1;
    *(s16 *)((u8 *)&lbl_80385BB4 + idx) = (s16)v25;
    t[v25] = a2;
    ret = dt;
end:
    return ret;
}
