#include "types.h"

extern f32 lbl_803899B0;
extern f32 lbl_803899B4;
extern u32 lbl_8038628C;

BOOL fn_800F1918(u8* p) {
    return *(f32*)(p + 0x10) >= lbl_803899B0;
}

u32 fn_800F1934(void) {
    return lbl_8038628C;
}

void fn_800F193C(void) {
}

void fn_800F1940(u8* p) {
    *(f32*)(p + 0x10) = lbl_803899B4;
}
