#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec;

extern void fn_8003CFD0(void *, void *);
extern u8 *fn_8003D1D4(void *, void *, s32, s32);
extern u8 *fn_8001F194(s32);
extern void fn_8015E8A8(Vec *, const Vec *, const Vec *);
extern void fn_8015E8DC(Vec *, const Vec *, f32);
extern u32 fn_8015E904(Vec *, const Vec *);
extern void fn_800319F0(void *, void *, void *, f32);
extern void fn_8015D1C4(void);
extern void fn_8015D484(u32);
extern void fn_8015D2A4(u32);
extern void fn_8015D25C(void *);
extern void fn_80020318(void *);
extern void fn_800D12C0(void *, s32, void *, void *, s32);
extern void fn_16_640(u8 *);
extern const f32 lbl_16_rodata_23C;
extern const f32 lbl_16_rodata_270;
extern const f32 lbl_16_rodata_274;
extern const f32 lbl_16_rodata_278;
extern f32 lbl_80385B08;
extern u8 lbl_802B2900[0x80];

void fn_16_6EC(u8 *self) {
    Vec v __attribute__((aligned(16)));
    u8 *p;
    u8 *obj;
    u8 *base;
    u8 *r31;
    f32 scale;
    f32 q;
    f32 z;
    u32 res;

    p = *(u8 **)(self + 0xC8);
    if (p != NULL)
        p = (*(u32 *)p == *(u32 *)(self + 0xCC)) ? p : NULL;
    if (p == NULL || !(*(u8 *)(p + 5) & 1) || *(f32 *)(self + 0xC0) <= *(f32 *)(self + 0xC4)) {
        fn_8003CFD0(lbl_802B2900, self);
        return;
    }

    *(f32 *)(self + 0xC0) = *(f32 *)(self + 0xC0) - lbl_80385B08;
    *(f32 *)(self + 0xC4) = *(f32 *)(self + 0xC4) - lbl_80385B08;
    if (*(f32 *)(self + 0xC4) <= lbl_16_rodata_23C) {
        fn_8015E8A8(&v, (const Vec *)(p + 0x80), (const Vec *)(self + 0x70));
        fn_8015E904(&v, &v);
        r31 = fn_8001F194(0x66);
        scale = (f32) * (s16 *)(r31 + 0x20) / lbl_16_rodata_270;
        res = (u32)fn_8003D1D4(lbl_802B2900, self, -1, 0x400);
        if (res != 0) {
            obj = (u8 *)res;
            *(void **)(obj + 0x20) = (void *)fn_16_640;
            *(f32 *)(obj + 0x80) = *(f32 *)(self + 0x70);
            *(f32 *)(obj + 0x84) = *(f32 *)(self + 0x74);
            *(f32 *)(obj + 0x88) = *(f32 *)(self + 0x78);
            fn_8015E8DC((Vec *)(obj + 0xC0), &v,
                        ((f32) * (s16 *)r31 / lbl_16_rodata_274) * lbl_80385B08);
            q = (f32) * (s16 *)r31 / lbl_16_rodata_274;
            z = (f32) * (s16 *)(r31 + 2);
            *(f32 *)(obj + 0xCC) = z / q;
            fn_800319F0(obj + 0x90, obj + 0x94, obj + 0xC0, z);
            base = obj + 0x40;
            fn_8015D1C4();
            fn_80020318(base + 0x40);
            fn_8015D484(*(u32 *)(base + 0x54));
            fn_8015D2A4(*(u32 *)(base + 0x50));
            fn_8015D25C(base);
            fn_800D12C0(obj, 0x66, base, obj + 0x80, 1);
            *(f32 *)(obj + 0xD0) = lbl_16_rodata_278 * lbl_80385B08;
        }
        *(f32 *)(self + 0xC4) = scale;
    }
}
