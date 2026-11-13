#include "types.h"

extern u8 lbl_802B2900[];
extern u8 lbl_11_bss_60[];
extern u8 lbl_802A2B60[];
extern const f32 lbl_11_rodata_1310[];
extern u8 lbl_11_data_10C0[];
extern void *fn_8003D1D4(void *, s32, s32, s32);
extern void fn_11_3C9B4(s32, f32 *);
extern void fn_11_3C948(s32, f32 *, f32 *, f32 *);
extern u32 fn_80030E00(f32);
extern u32 fn_8001DBB8(s32);
extern void fn_8003E14C(s32, u8 *, u32 *, s32, f32);

u32 fn_11_2B458(u32 arg0, s32 arg1) {
    struct { f32 a[3]; } vv __attribute__((aligned(16)));
#define v vv.a
    f32 s;
    f32 t;

    void *p;
    volatile f32 *vp = v;
    fn_11_3C9B4(arg1, v);
    *(f32 *) (lbl_11_bss_60 + 0) = v[0];
    *(f32 *) (lbl_11_bss_60 + 4) = v[1];
    *(f32 *) (lbl_11_bss_60 + 8) = v[2];
    fn_11_3C948(arg1, v, &s, &t);
    *(u32 *) (lbl_11_bss_60 + 0x10) = fn_80030E00(v[0]);
    *(u32 *) (lbl_11_bss_60 + 0x14) = fn_80030E00(v[1]);
    *(u32 *) (lbl_11_bss_60 + 0x18) = fn_80030E00(v[2]);
    *(f32 *) (lbl_11_bss_60 + 0x1C) = s;
    *(f32 *) (lbl_11_bss_60 + 0x20) = t;
    if (*(u16 *) (lbl_802A2B60 + 0x148) == 0) {
        u32 q = fn_8001DBB8(0);
        if (q != 0) {
            u32 a[3];
            a[0] = q;
            a[1] = q + 0x80;
            a[2] = q + 0x90;
            fn_8003E14C(4, lbl_11_data_10C0, a, 1, lbl_11_rodata_1310[0]);
        }
    }
    p = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);
    if (p != 0) {
        return (u32) p;
    }
    return 0;
}