#include "types.h"

extern const f32 lbl_12_rodata_D58[];
extern s32 fn_80091020(s32, f32);

void fn_12_212A0(u8 *p) {
    *(s16 *) (p + 0x1CC) = fn_80091020(*(s16 *) (p + 0x1CC), lbl_12_rodata_D58[0]);
    *(s16 *) (p + 0x1CE) = fn_80091020(*(s16 *) (p + 0x1CE), lbl_12_rodata_D58[0]);
}
