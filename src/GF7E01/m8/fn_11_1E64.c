#include "types.h"

extern const f32 lbl_11_rodata_3CC[];
extern const f32 lbl_11_rodata_400[];

extern s32 fn_800203E4(u32);
extern f32 fn_8015EFD0(void);
extern f32 fn_8015F068(s32);

void fn_11_1E64(u8 *self) {
    s32 a = fn_800203E4(0xFFFF);

    *(f32 *) (self + 0x0) = lbl_11_rodata_3CC[0] * fn_8015EFD0();
    *(f32 *) (self + 0x4) = lbl_11_rodata_400[0] + (f32) fn_800203E4(0x1E);
    *(f32 *) (self + 0x8) = lbl_11_rodata_3CC[0] * fn_8015F068(a);
}
