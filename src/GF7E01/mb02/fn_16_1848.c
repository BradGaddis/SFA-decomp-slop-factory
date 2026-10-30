#include "types.h"

extern void fn_8003CFD0(void *, void *);
extern const f32 lbl_16_rodata_23C;
extern f32 lbl_80385B08;
extern u8 lbl_802B2900[0x80];

void fn_16_1848(u8 *self) {
    *(f32 *)(self + 0xE0) = *(f32 *)(self + 0xE0) - lbl_80385B08;
    if (*(f32 *)(self + 0xE0) <= lbl_16_rodata_23C) {
        fn_8003CFD0(lbl_802B2900, self);
    }
}
