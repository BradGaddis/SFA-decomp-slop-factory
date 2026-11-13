#include "types.h"

extern const f32 lbl_16_rodata_23C;
extern const f32 lbl_16_rodata_26C;
extern const f32 lbl_16_rodata_2AC;
extern const f32 lbl_16_rodata_2B0;
extern f32 fn_800317AC(f32, s32, f32, f32);
void fn_16_1E78(u8 *self) {
    u8 *p = *(u8 **)(self + 0xE0);
    u8 *q;
    f32 v;
    if (p != NULL && *(u32 *)p == *(u32 *)(self + 0xE4))
        q = p;
    else
        q = NULL;
    if (q != NULL && *(s16 *)(q + 0xDE) > 0) {
        if (*(f32 *)(q + 0x328) <= lbl_16_rodata_23C)
            v = lbl_16_rodata_2AC;
        else
            v = lbl_16_rodata_2B0;
        *(f32 *)(self + 0x84) = fn_800317AC(*(f32 *)(self + 0x84), 0x44C, v, lbl_16_rodata_26C);
    }
}
