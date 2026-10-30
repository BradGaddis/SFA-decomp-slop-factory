#include "types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

extern u8 lbl_80223CE8[];
extern Vec lbl_12_rodata_318;
extern const f32 lbl_12_rodata_3FC[];
extern u8 lbl_802B2900[];
extern void fn_8008E61C(s32, void *);
extern u32 fn_80122B14(u8 *);
extern void fn_80124060(u8 *, void *, f32, s32);
extern void fn_801227AC(u8 *, Vec *, f32);
extern void fn_80123D9C(void *, u32, s32, s32);
extern void fn_80121C0C(void *, void *, s32);
extern void fn_8003CFD0(void *, void *);

void fn_12_AAD0(u8 *arg0) {
    Vec v __attribute__((aligned(16)));
    u16 f;

    fn_8008E61C(0x572, arg0 + 0x40);
    if (fn_80122B14(arg0) != 0 && *(s8 *) (arg0 + 0xFE) == 1) {
        fn_80124060(arg0, arg0 + 0x80, *(f32 *) (lbl_80223CE8 + 0xE58), 0x3F);
        v = lbl_12_rodata_318;
        fn_801227AC(arg0, &v, lbl_12_rodata_3FC[0]);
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
