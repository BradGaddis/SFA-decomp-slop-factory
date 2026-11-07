#include "types.h"

typedef struct { f32 x, y, z; } Vec;

extern u8 lbl_80223CE8[];
extern Vec lbl_12_rodata_384;
extern const f32 lbl_12_rodata_3FC[];
extern const f32 lbl_12_rodata_3B8[];
extern u8 lbl_802B2900[];
extern void fn_8008E61C(s32, void *);
extern u32 fn_80122B14(u8 *);
extern s32 fn_80031934(s32, s32, s32, s32);
extern void fn_80124060(u8 *, void *, f32, s32);
extern void fn_801227AC(u8 *, Vec *, f32);
extern void fn_80123D9C(void *, u32, s32, s32);
extern void fn_80121C0C(void *, void *, s32);
extern void fn_8003CFD0(void *, void *);

void fn_12_951C(u8 *arg0) {
    Vec v __attribute__((aligned(16)));
    u16 f;

    fn_8008E61C(0x57C, arg0 + 0x40);
    if (fn_80122B14(arg0) != 0) {
        if (*(f32 *) (arg0 + 0x11C) <= lbl_12_rodata_3B8[0]) {
            *(s32 *) (arg0 + 0x200) = fn_80031934(*(s32 *) (arg0 + 0x200), 0, 0xDC, 0);
            *(s32 *) (arg0 + 0x204) = fn_80031934(*(s32 *) (arg0 + 0x204), 0, 0xDC, 0);
            *(s32 *) (arg0 + 0x208) = fn_80031934(*(s32 *) (arg0 + 0x208), 0, 0xDC, 0);
        } else {
            *(s32 *) (arg0 + 0x200) = fn_80031934(*(s32 *) (arg0 + 0x200), 0x105B, 0x44C, 0);
            *(s32 *) (arg0 + 0x204) = fn_80031934(*(s32 *) (arg0 + 0x204), 0xF8E4, 0x44C, 0);
            *(s32 *) (arg0 + 0x208) = fn_80031934(*(s32 *) (arg0 + 0x208), 0xFC72, 0x44C, 0);
        }
        if (*(s8 *) (arg0 + 0xFE) == 1) {
            fn_80124060(arg0, arg0 + 0x80, *(f32 *) (lbl_80223CE8 + 0xEB8), 0x3F);
            v = lbl_12_rodata_384;
            fn_801227AC(arg0, &v, lbl_12_rodata_3FC[0]);
        }
    }
    f = *(u16 *) (arg0 + 0x100);
    if (!(f & 0x4000)) {
        return;
    }
    if (f & 0x2000) {
        fn_80123D9C(arg0 + 0x80, *(u32 *) (arg0 + 0xA8), 0x46, 0x222);
        fn_80121C0C(arg0 + 0x80, arg0 + 0x110, 0);
        *(u16 *) (arg0 + 0x100) &= ~0x2000;
    } else {
        fn_8003CFD0(lbl_802B2900, arg0);
    }
}
