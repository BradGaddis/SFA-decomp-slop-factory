#include "types.h"

extern u8 lbl_802A2B60[];
extern u32 lbl_80385C88;

u8 fn_8001D2E4(void) {
    u8 v = lbl_80385C88;
    u8* p = lbl_802A2B60;

    p[0x142] = v;
    switch (v) {
    case 0:
        *(u16*)(lbl_802A2B60 + 0x14A) = 0x7FC;
        break;
    case 2:
    case 3:
        *(u16*)(lbl_802A2B60 + 0x14A) = 0x7FC;
        break;
    case 4:
        *(u16*)(lbl_802A2B60 + 0x14A) = 0x460;
        break;
    case 5:
        *(u16*)(lbl_802A2B60 + 0x14A) = 0;
        break;
    case 6:
        *(u16*)(lbl_802A2B60 + 0x14A) = 0x40;
        break;
    case 1:
    case 7:
        *(u16*)(lbl_802A2B60 + 0x14A) |= 0x440;
        break;
    case 8:
    case 9:
        *(u16*)(lbl_802A2B60 + 0x14A) = 0x7FF;
        break;
    case 10:
        *(u16*)(lbl_802A2B60 + 0x14A) = 0x7FF;
        break;
    }
    return p[0x142];
}
