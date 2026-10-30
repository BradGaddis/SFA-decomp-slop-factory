#include "types.h"

extern u8 lbl_802FBAE0[];

void fn_80177F18(u32 index, u32 value) {
    if (index >= 8) {
        return;
    }
    *(u32*) (lbl_802FBAE0 + index * 0xC0 + 0x7C) = value;
}
