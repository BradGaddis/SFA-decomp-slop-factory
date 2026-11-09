#include "types.h"

extern const f32 lbl_80385B08;
extern const f32 lbl_16_rodata_23C;
extern const f32 lbl_16_rodata_250;
extern const f32 lbl_16_rodata_298;
extern const f32 lbl_16_rodata_240;
extern void fn_8015E8A8(void *, void *, void *);
extern void fn_8015E904(void *, void *);
extern void fn_80026CA0(void *, void *, void *, s32, s32);
extern void fn_8003CFD0(void *, void *);
extern u8 lbl_802B2900[];

void fn_16_12B8(u8 *self) {
    u8 v[0x10] __attribute__((aligned(16)));
    u8 *child = *(u8 **)(self + 0x10);

    *(f32 *)(self + 0xC0) -= lbl_80385B08;
    if (*(f32 *)(self + 0xC0) > lbl_16_rodata_23C) {
        if (*(f32 *)(self + 0xC0) - (f32)(s32)*(f32 *)(self + 0xC0) >= lbl_16_rodata_298)
            *(u16 *)(self + 6) |= 1;
        else
            *(u16 *)(self + 6) &= ~1;
    } else {
        fn_8015E8A8(v, self + 0x70, child + 0x70);
        *(f32 *)(v + 4) += lbl_16_rodata_240;
        fn_8015E904(v, v);
        fn_80026CA0(*(u8 **)(self + 0x10), self + 0x70, v, 0x64, 0);
        fn_80026CA0(*(u8 **)(self + 0x10), self + 0x70, v, 0x64, 0);
        fn_8003CFD0(lbl_802B2900, self);
    }
}
