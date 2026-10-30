#include "types.h"

typedef struct {
    u8 bit7 : 1;
    u8 bit6 : 1;
    u8 bit5 : 1;
    u8 bit4 : 1;
    u8 bit3 : 1;
    u8 bit2 : 1;
    u8 bit1 : 1;
    u8 bit0 : 1;
} Bits;

typedef struct {
    u8 pad000[0xA8];
    u8 a0A8;
    u8 pad0A9[0x142 - 0xA9];
    u8 type;
    u8 pad143[0x14A - 0x143];
    u16 flags;
    u8 pad14C[0x16F - 0x14C];
    u8 raw16F;
} State;

extern State lbl_802A2B60;
extern State lbl_802A2D20;

s32 fn_8001CE78(void) {
    lbl_802A2B60.flags |= 0x20;
    lbl_802A2B60.flags |= 0x40;
    lbl_802A2B60.flags |= 0x400;
    return 0;
}

s32 fn_8001CEAC(void) {
    ((Bits *) &lbl_802A2B60.raw16F)->bit1 = 0;
    return 0;
}

s32 fn_8001CECC(void) {
    ((Bits *) &lbl_802A2B60.raw16F)->bit1 = 0;
    return 0;
}

s32 fn_8001CEEC(void) {
    lbl_802A2B60.flags |= 0x4;
    lbl_802A2B60.flags |= 0x8;
    lbl_802A2B60.flags |= 0x20;
    lbl_802A2B60.flags |= 0x40;
    lbl_802A2B60.flags |= 0x80;
    lbl_802A2B60.flags |= 0x200;
    return 0;
}

s32 fn_8001CF44(void) {
    if (lbl_802A2B60.type != 5) {
        return -1;
    }
    lbl_802A2B60.flags &= ~0x8;
    lbl_802A2B60.flags &= ~0x20;
    lbl_802A2B60.flags &= ~0x40;
    lbl_802A2B60.flags &= ~0x80;
    return 0;
}

s32 fn_8001CF98(void) {
    if (lbl_802A2B60.type != 5) {
        return -1;
    }
    lbl_802A2B60.flags |= 0x8;
    lbl_802A2B60.flags |= 0x20;
    lbl_802A2B60.flags |= 0x40;
    lbl_802A2B60.flags |= 0x80;
    return 0;
}

s32 fn_8001CFEC(void) {
    if (lbl_802A2B60.type >= 6 && lbl_802A2D20.a0A8 != 0) {
        return 1;
    }
    return 0;
}
