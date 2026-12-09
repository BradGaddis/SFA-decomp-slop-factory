#include "types.h"

extern u8 lbl_802B2900[];
extern const f32 lbl_8038A870;
extern const f32 lbl_8038A874;
extern const f32 lbl_8038A878;
extern const f32 lbl_8038A87C;

u8 *fn_8003D1D4(u8 *pool, u32 *arg0, s32 arg2, u32 arg3);
void fn_8002010C(void *arg0, s32 arg1, s32 arg2);
u32 fn_80123238(void *arg0, u8 *arg1);
void fn_8001F4C0(void *arg0, u16 arg1);
void fn_8008C92C(void *a, void *b, void *c, void *d, void *e, s32 f, s32 g);
s32 fn_80015AB8(s32 idx);
s32 fn_80015AFC(s32 idx);
void fn_8001295C(void *dst, void *src, u32 n);
void fn_800131C4(void *out, void *v, void *m);
void fn_8003CFD0(void *pool, void *arg1);
void fn_80124664(void);
void fn_80124720(void);

u32 *fn_801243F0(u32 *arg0, u8 *arg1, s8 arg2) {
    u8 *p;
    u8 *q;
    u8 *r;
    u8 sp8[0x28];
    f32 f0;
    f32 f28;
    s32 i;

    p = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x2A0);
    if (p != 0) {
        fn_8002010C(p, 4, 0x5F);
        *(u16 *) (p + 0xC8) = 0x100;
        *(u32 *) (p + 0xC4) = 0;
        *(u16 *) (p + 6) &= ~2;
        *(void **) (p + 0x20) = (void *) fn_80124664;
        *(void **) (p + 0x2C) = (void *) fn_80124720;
        if (fn_80123238(p, arg1) != 0) {
            *(s32 *) (p + 0xA8) = 0x913;
            fn_8001F4C0(p, 0xFFFF);
            *(s16 *) (p + 0xE4) = 0;
            if (arg1[0x33] != 0) {
                f0 = lbl_8038A870 * (f32) arg1[0x33];
            } else {
                f0 = lbl_8038A874;
            }
            *(f32 *) (p + 0x180) = f0;
            r = (u8 *)((u32) p);
            *(s16 *) (p + 0x292) = *(s16 *) (arg1 + 0x2C);
            if (arg2 == 7) {
                *(u8 *) (p + 0x294) = 1;
            }
            *(u32 *) (r + 0x298) = (u32) arg0;
            *(u32 *) (r + 0x29C) = *arg0;
            fn_8008C92C(p + 0x80, p + 0x1A0, p + 0x1B8, p + 0x190, p, 6, 0);

            f28 = lbl_8038A874;
            q = r;
            for (i = 0; i < 9; i++) {
                *(s16 *) (q + 0x25C) = *(s32 *) (p + 0x90);
                *(s16 *) (q + 0x25E) = *(s32 *) (p + 0x94);
                *(s16 *) (q + 0x260) = *(s32 *) (p + 0x98);
                *(s16 *) (q + 0x25C) = *(s16 *) (q + 0x25C) + fn_80015AB8(2);
                *(s16 *) (q + 0x25E) = *(s16 *) (q + 0x25E) + fn_80015AB8(2);
                *(s16 *) (q + 0x260) = *(s16 *) (q + 0x260) + fn_80015AB8(2);
                fn_8001295C(sp8, q + 0x25C, 4);
                *(f32 *) (r + 0x1F0) = f28;
                *(f32 *) (r + 0x1F4) =
                    lbl_8038A87C * (f32) (s32) (fn_80015AFC(2) - 0x7F) + lbl_8038A878;
                *(f32 *) (r + 0x1F8) = f28;
                fn_800131C4(r + 0x1F0, r + 0x1F0, sp8);
                q += 6;
                r += 0xC;
            }
        } else {
            fn_8003CFD0(lbl_802B2900, p);
        }
    }
    return (u32 *) p;
}
