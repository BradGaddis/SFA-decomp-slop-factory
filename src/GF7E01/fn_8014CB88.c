#include "types.h"

extern u8 lbl_802F8020[];

void fn_8014CB88(u8* p) {
    *(u32*)(lbl_802F8020 + *(u32*)(p + 0x18) * 0x60) = 0;
}
