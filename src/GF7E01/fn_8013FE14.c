#include "types.h"

__declspec(section ".data") extern u8 lbl_80264888;
extern u32 lbl_803866BC;

u32 fn_8013FE14(u32 idx) {
    u8 *base = &lbl_80264888;

    switch (idx) {
    case 0:
        return (u32) (base + 0x44);
    case 1:
        return (u32) (base + 0x6A);
    case 4:
        return (u32) (base + 0x90);
    case 5:
        return (u32) (base + 0xB6);
    case 20:
        return (u32) (base + 0x44);
    case 21:
        return (u32) (base + 0x6A);
    case 8:
        return (u32) (base + 0xDC);
    case 9:
        return (u32) (base + 0x102);
    case 2:
        return (u32) (base + 0x128);
    case 3:
        return (u32) (base + 0x14E);
    case 16:
        return (u32) (base + 0x90);
    case 17:
        return (u32) (base + 0xB6);
    case 24:
        return (u32) (base + 0x174);
    case 26:
        return (u32) (base + 0x19A);
    case 28:
    case 29:
    case 30:
        return lbl_803866BC;
    }
    return 0;
}
