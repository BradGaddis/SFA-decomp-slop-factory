#include "types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

extern u8 lbl_80223CE8[];
extern Vec lbl_12_rodata_530;
extern u8 lbl_802B2900[];
extern u32 fn_80122B14(u8 *);
extern void fn_80124060(u8 *, void *, f32, s32);
extern void fn_8012270C(u8 *, Vec *);
extern void fn_80123D9C(void *, u32, s32, s32);
extern void fn_80121C0C(void *, void *, s32);
extern void fn_8003CFD0(void *, void *);

void fn_12_B448(u8 *arg0) {
    Vec v __attribute__((aligned(16)));
    u16 f;

    if (fn_80122B14(arg0) != 0 && *(s8 *) (arg0 + 0xFE) == 1) {
        fn_80124060(arg0, arg0 + 0x80, *(f32 *) (lbl_80223CE8 + 0xC38), 0x3F);
        v = lbl_12_rodata_530;
        fn_8012270C(arg0, &v);
    }
    f = *(u16 *) (arg0 + 0x100);
    if (!(f & 0x4000)) {
        return;
    }
    if (f & 0x2000) {
        fn_80123D9C(arg0 + 0x80, *(u32 *) (arg0 + 0xA8), 0x39, 0x230);
        fn_80121C0C(arg0 + 0x80, arg0 + 0x110, 2);
        *(u16 *) (arg0 + 0x100) &= ~0x2000;
    } else {
        fn_8003CFD0(lbl_802B2900, arg0);
    }
}
