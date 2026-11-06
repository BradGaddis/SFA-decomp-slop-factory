#include "types.h"

extern void fn_80024194(void *, void *);

typedef struct {
    u8 f0 : 1;
    u8 rest : 7;
} Bits8;

void fn_16_21BC(u8 *self) {
    u8 *p;
    u8 *b;
    u8 tmp[0x10] __attribute__((aligned(16)));

    switch (*(s32 *)(self + 0xE8)) {
    case 0:
        p = *(u8 **)(self + 0xE0) + *(u32 *)(self + 0xE4) * 0x70 + 0x120;
        *(f32 *)(self + 0x80) = *(f32 *)(p + 0);
        *(f32 *)(self + 0x84) = *(f32 *)(p + 4);
        *(f32 *)(self + 0x88) = *(f32 *)(p + 8);
        b = *(u8 **)(self + 0xE0);
        b += *(u32 *)(self + 0xE4) * 0x70;
        *(u32 *)(self + 0x94) = *(u32 *)(b + 0x174);
        ((Bits8 *)(self + 0xB0))->f0 = 0;
        break;
    case 1:
        b = *(u8 **)(self + 0xE0);
        b += *(u32 *)(self + 0xE4) * 0x70;
        *(u32 *)(self + 0x90) = *(u32 *)(b + 0x16C);
        break;
    case 2:
        b = *(u8 **)(self + 0xE0);
        b += *(u32 *)(self + 0xE4) * 0x70;
        *(u32 *)(self + 0x90) = *(u32 *)(b + 0x170);
        break;
    case 4:
        *(u32 *)(self + 0x90) =
            0x4000 - *(u32 *)(*(u8 **)(self + 0xE0) + *(u32 *)(self + 0xE4) * 0x70 + 0x16C)
                   - *(u32 *)(*(u8 **)(self + 0xE0) + *(u32 *)(self + 0xE4) * 0x70 + 0x170);
        fn_80024194(self, tmp);
        break;
    }
}
