#include "types.h"

extern const f32 lbl_803871EC;
extern const f32 lbl_80387200;
extern void fn_80032044(void* a, void* b, void* c);

void fn_8002BD38(u8* s) {
    fn_80032044(s + 0x40, s + 0x110, s + 0x100);
    *(f32*)(s + 0x4C) = lbl_803871EC;
    *(f32*)(s + 0x5C) = lbl_803871EC;
    *(f32*)(s + 0x6C) = lbl_803871EC;
    *(f32*)(s + 0x7C) = lbl_80387200;
    *(f32*)(s + 0x70) = *(f32*)(s + 0x80);
    *(f32*)(s + 0x74) = *(f32*)(s + 0x84);
    *(f32*)(s + 0x78) = *(f32*)(s + 0x88);
}
