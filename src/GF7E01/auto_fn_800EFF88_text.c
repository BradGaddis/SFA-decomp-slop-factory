#include "types.h"

extern const f32 lbl_80389944;
extern const f32 lbl_80389940;
extern void fn_800D31D8(void* p, u32 flags, f32 v);

void fn_800EFF88(void* s) {
    *(f32*)((u8*)s + 0x10) = lbl_80389944;
    fn_800D31D8((u8*)s + 0x1B4, 1, lbl_80389940);
    fn_800D31D8((u8*)s + 0x1BC, 1, lbl_80389940);
}
