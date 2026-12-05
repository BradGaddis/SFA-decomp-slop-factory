#include "types.h"

extern f32 lbl_80385B08;
extern f32 lbl_803855A0;
extern const f32 lbl_80389790;
extern const f32 lbl_8038972C;
extern const f32 lbl_8038974C;
extern const f32 lbl_80389794;
extern const f32 lbl_80389798;
extern u32 lbl_8038B6C8;
extern u16 lbl_8038B6CC;
extern u8 lbl_802B2900[];

typedef struct {
    u32 p;
    u32 key;
} Handle;

typedef struct {
    u16 r;
    u16 g;
    u16 b;
} Col;

typedef struct {
    u32 p;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    u8 h20;
} Hit;

extern int fn_80025774(u8* a, Hit* out);
extern f64 fn_801FFC80(f32 x);
extern s32 fn_8015F1BC(f32 a, f32 b);
extern void fn_800D335C(u32* out, f32 a, Handle* h, u32 b, u32 c, f32* d, Col* col, u32 e, u32 f);
extern void fn_800D22B4(Handle* h, f32 a, f32 b);
extern void fn_800D1E94(Handle* h, u32 a);
extern void fn_800D1700(Handle* h, u32 a, s32 b);
extern void fn_8003CFD0(u8* a, u8* b);

void fn_800E98B4(void* self_) {
    u8* self = self_;
    Hit hit;
    Col col;
    Handle h;
    u32 out[2];
    Handle h1;
    Handle h2;
    Handle h3;
    s32 flag;
    u8 ok;
    f32 f0;
    f32 f1;
    f32 f2;

    *(f32*)(self + 0xC0) = *(f32*)(self + 0xC0) + lbl_80385B08;
    if (*(f32*)(self + 0xC0) < lbl_803855A0) {
        return;
    }
    {
        f0 = *(f32*)(self + 0x80);
        *(f32*)(self + 0xDC) = f0;
        flag = 0;
        *(f32*)(self + 0xE0) = *(f32*)(self + 0x84);
        *(f32*)(self + 0xE4) = *(f32*)(self + 0x88);
        *(f32*)(self + 0xC4) += lbl_80389790 * lbl_80385B08;
        *(f32*)(self + 0x84) -= *(f32*)(self + 0xC4) * lbl_80385B08;
        *(f32*)(self + 0x70) = *(f32*)(self + 0x80);
        *(f32*)(self + 0x74) = *(f32*)(self + 0x84);
        *(f32*)(self + 0x78) = *(f32*)(self + 0x88);
        *(f32*)(self + 0xE8) = *(f32*)(self + 0x80);
        *(f32*)(self + 0xEC) = *(f32*)(self + 0x84);
        *(f32*)(self + 0xF0) = *(f32*)(self + 0x88);
        if (fn_80025774(self + 0xD8, &hit)) {
            f0 = hit.fC;
            *(f32*)(self + 0x84) = f0;
            *(f32*)(self + 0x74) = f0;
            *(u32*)(self + 0x104) = 0x17C;
            flag = 1;
            *(f32*)(self + 0xCC) = hit.f14;
            *(f32*)(self + 0xD0) = hit.f18;
            *(f32*)(self + 0xD4) = hit.f1C;
        } else if (*(f32*)(self + 0x84) < *(f32*)(self + 0xC8)) {
            f1 = *(f32*)(self + 0xC8);
            *(f32*)(self + 0x84) = f1;
            flag = 1;
            *(f32*)(self + 0x74) = f1;
        }
        if (flag) {
            *(u32*)&col = lbl_8038B6C8;
            *(u16*)((u8*)&col + 4) = lbl_8038B6CC;
            *(u16*)&col = (u16)(s32)(lbl_8038974C * (f32)fn_801FFC80(*(f32*)(self + 0xD0)) / lbl_80389794);
            col.g = (u16)fn_8015F1BC(*(f32*)(self + 0xCC), *(f32*)(self + 0xD4));
            h.p = 0;
            h.key = -1;
            fn_800D335C(out, lbl_8038972C, &h, 0, *(u32*)(self + 0x104), (f32*)(self + 0x80), &col, 4, 1);
            ok = 0;
            if (h.p != 0 && *(u32*)h.p == h.key) ok = 1;
            if (ok) {
                h1 = h;
                fn_800D22B4(&h1, lbl_8038972C, lbl_80389798);
                h2 = h;
                fn_800D1E94(&h2, 1);
                h3 = h;
                fn_800D1700(&h3, 1, -1);
            }
            fn_8003CFD0(lbl_802B2900, self);
        }
    }
}
