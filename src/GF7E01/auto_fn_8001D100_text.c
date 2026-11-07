#include "types.h"

extern u8 lbl_802A2B60[];
extern u8 lbl_802A2D20[];
extern s32 lbl_80385C88;
extern void fn_8001D2E4(void);

typedef struct {
    u8 f0 : 1;
    u8 f1 : 1;
    u8 f2 : 1;
    u8 f3 : 1;
    u8 f4 : 1;
    u8 f5 : 1;
    u8 f6 : 1;
    u8 f7 : 1;
} Bits;

s32 fn_8001D100(f32 f1) {
    u8 *a;
    u8 *b;
    u8 *c;

    a = lbl_802A2B60;
    if (a[0x142] != 5) {
        return -1;
    }
    b = lbl_802A2D20;
    b[0xA8] = 1;
    *(f32 *)(b + 0xB4) = f1;
    lbl_80385C88 = 6;
    fn_8001D2E4();
    c = lbl_802A2B60;
    switch (c[0x13F]) {
    case 0:
        ((Bits *)(c + 0x16F))->f6 = 0;
        break;
    case 1:
        ((Bits *)(c + 0x177))->f7 = 1;
        break;
    case 2:
        ((Bits *)(c + 0x173))->f7 = 1;
        break;
    }
    return 0;
}
