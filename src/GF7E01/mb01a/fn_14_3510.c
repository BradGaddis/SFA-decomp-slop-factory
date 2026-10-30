#include "types.h"

extern void fn_8003CFD0(void *, void *);
extern const f32 lbl_14_rodata_A8;
extern const f32 lbl_14_rodata_B4;
extern const f32 lbl_14_rodata_E8;
extern f32 lbl_80385B00;
extern u8 lbl_802B2900[0x80];

void fn_14_3510(u8 *self) {
    if (*(s32 *)(self + 0xF0) > 0) {
        *(s32 *)(self + 0xF0) = *(s32 *)(self + 0xF0) - 1;
        if (*(s32 *)(self + 0xF0) <= 0) {
            *(f32 *)(self + 0xEC) = lbl_14_rodata_E8;
        }
    } else {
        *(f32 *)(self + 0xEC) = *(f32 *)(self + 0xEC) - lbl_14_rodata_B4 * lbl_80385B00;
        if (*(f32 *)(self + 0xEC) <= lbl_14_rodata_A8) {
            fn_8003CFD0(lbl_802B2900, self);
        }
    }
}
