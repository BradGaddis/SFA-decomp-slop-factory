#include "types.h"

extern void fn_80024194(void *, void *);
extern __declspec(section ".sdata2") const f32 lbl_80386EFC;

void fn_8001F770(u8 *self) {
    f32 tmp[4] __attribute__((aligned(16)));

    if (*(u16 *)(self + 0x6) & 0x2) {
        *(f32 *)(self + 0x80) = *(f32 *)(self + 0x80) + *(f32 *)(self + 0xD0);
        *(f32 *)(self + 0x84) = *(f32 *)(self + 0x84) + *(f32 *)(self + 0xD4);
        *(f32 *)(self + 0x88) = *(f32 *)(self + 0x88) + *(f32 *)(self + 0xD8);
        *(f32 *)(self + 0xD0) = lbl_80386EFC;
        *(f32 *)(self + 0xD4) = lbl_80386EFC;
        *(f32 *)(self + 0xD8) = lbl_80386EFC;
        fn_80024194(self, tmp);
        *(f32 *)(self + 0x80) = *(f32 *)(self + 0x80) + tmp[0];
        *(f32 *)(self + 0x84) = *(f32 *)(self + 0x84) + tmp[1];
        *(f32 *)(self + 0x88) = *(f32 *)(self + 0x88) + tmp[2];
    }
}
