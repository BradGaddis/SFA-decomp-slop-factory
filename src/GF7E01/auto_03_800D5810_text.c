#include "types.h"

typedef struct Unk800D5810 {
    u8 pad0[0x38];
    u16 **unk38;
    u8 pad3C[0x1D4 - 0x3C];
    u16 unk1D4;
    u8 unk1D6;
    u8 unk1D7;
    u32 unk1D8;
} Unk800D5810;

void fn_800D5810(Unk800D5810 *arg0, s32 mask, f32 value) {
    s32 i;

    for (i = 0; i < arg0->unk1D6; i++) {
        if (mask & 1) {
            *(f32 *) (arg0->unk1D8 + arg0->unk1D4 * i + 0xC) = value;
        }
        mask >>= 1;
    }
}

void fn_800D584C(Unk800D5810 *arg0, u32 value, s32 mask) {
    u32 notValue;
    s32 i;

    if (**arg0->unk38 != 0x2A5) {
        return;
    }
    notValue = ~value;
    for (i = 0; i < arg0->unk1D6; i++) {
        u32 *p = (u32 *) (arg0->unk1D8 + arg0->unk1D4 * i + 0x1C);

        if (mask & 1) {
            *p |= value;
        } else {
            *p &= notValue;
        }
        mask >>= 1;
    }
}

void fn_800D58B8(Unk800D5810 *arg0, u8 value, s32 mask) {
    s32 i;

    if (**arg0->unk38 != 0x2A5) {
        return;
    }
    for (i = 0; i < arg0->unk1D6; i++) {
        if (mask & 1) {
            *(u8 *) (arg0->unk1D8 + arg0->unk1D4 * i + 0x45) = value;
        }
        mask >>= 1;
    }
}
