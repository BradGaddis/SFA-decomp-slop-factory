#include "types.h"

extern const f32 lbl_803898F0;
extern const f32 lbl_803898F4;
extern const u32 lbl_80386260;

s32 fn_800EE208(u8 *p) {
    return *(f32 *)(p + 0x10) >= lbl_803898F0;
}

u32 fn_800EE224(void) {
    return lbl_80386260;
}

void fn_800EE22C(void) {
}

void fn_800EE230(u8 *p) {
    *(f32 *)(p + 0x10) = lbl_803898F4;
}
