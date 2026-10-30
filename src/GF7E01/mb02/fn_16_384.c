#include "types.h"

extern u32 fn_80040EE0(void *);
extern void fn_80040BC0(void *, s32);

void fn_16_384(u8 *self) {
    if (fn_80040EE0(self) != 0) {
        fn_80040BC0(self + 0x110, 0);
        *(f32 *)(self + 0x5C) = *(f32 *)(self + 0x128);
        *(f32 *)(self + 0x60) = *(f32 *)(self + 0x12C);
    }
}
