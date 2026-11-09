extern "C" {
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

extern u32 lbl_80386360;
extern const f32 lbl_80389F64;
extern const f32 lbl_80389F70;
extern u32 fn_800FA944(u32, void *, void *, void *, void *, u32, f32);
extern u32 fn_800FA9E0(void *, void *, void *, void *, void *, f32);

void fn_80106DE0(u32 a0, u32 a1, f32 fa0) {
    Vec v3 __attribute__((aligned(16)));
    Vec v2 __attribute__((aligned(16)));
    Vec v1 __attribute__((aligned(16)));
    Vec v0 __attribute__((aligned(16)));
    u32 base;
    u32 idx;
    u32 n;
    u8 *p;
    u8 *s;
    f32 fa;

    fa = fa0;
    base = lbl_80386360;
    p = (u8 *) a0;
    idx = a1;
    if (base == 0) {
        return;
    }
    if (fa < lbl_80389F70) {
        fa = lbl_80389F70;
    }
    if (fa > lbl_80389F64) {
        fa = lbl_80389F64;
    }
    n = *(u32 *) (base + 0xE0);
    n = *(u32 *) (n + 0x4);
    if (idx > n - 1) {
        idx = 0;
    }
    s = (u8 *) (*(u32 *) (base + 0xE4) + idx * 108);
    v3 = *(Vec *) (s + 0x0);
    v2 = *(Vec *) (s + 0x24);
    v1 = *(Vec *) (s + 0xC);
    v0 = *(Vec *) (s + 0x18);
    fn_800FA944(a0, &v3, &v1, &v0, &v2, (u32) s, fa);
    fn_800FA9E0(p + 0x20, &v3, &v1, &v0, &v2, fa);
    *(f32 *) (p + 0xC) = *(f32 *) (lbl_80386360 + 0x1D0) * (*(f32 *) (lbl_80386360 + 0x14C) - *(f32 *) (lbl_80386360 + 0x13C)) + *(f32 *) (lbl_80386360 + 0x13C);
    *(f32 *) (p + 0x10) = *(f32 *) (lbl_80386360 + 0x1D0) * (*(f32 *) (lbl_80386360 + 0x150) - *(f32 *) (lbl_80386360 + 0x140)) + *(f32 *) (lbl_80386360 + 0x140);
    *(f32 *) (p + 0x14) = *(f32 *) (lbl_80386360 + 0x1D0) * (*(f32 *) (lbl_80386360 + 0x154) - *(f32 *) (lbl_80386360 + 0x144)) + *(f32 *) (lbl_80386360 + 0x144);
    *(f32 *) (p + 0x18) = *(f32 *) (lbl_80386360 + 0x1D0) * (*(f32 *) (lbl_80386360 + 0x158) - *(f32 *) (lbl_80386360 + 0x148)) + *(f32 *) (lbl_80386360 + 0x148);
    *(u32 *) (p + 0x6C) = idx;
    *(f32 *) (p + 0x70) = fa;
    *(f32 *) (p + 0x64) = *(f32 *) (lbl_80386360 + 0x294);
    *(u16 *) (p + 0x68) = *(s16 *) (lbl_80386360 + 0x298);
    *(u8 *) (p + 0x4C) = *(u8 *) (lbl_80386360 + 0x28A);
}
}
