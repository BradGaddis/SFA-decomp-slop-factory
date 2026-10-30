#include "types.h"

extern const f32 lbl_12_rodata_D58[];
extern s16 fn_80091020(s16, f32);

void fn_12_25A2C(u8 *p) {
    *(u32 *)(*(u32 *)(p + 0x1b0)) = 0;
    *(s16 *)(p + 0x1d4) = fn_80091020(*(s16 *)(p + 0x1d4), lbl_12_rodata_D58[0]);
}
