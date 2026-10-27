#include "types.h"

M2C_UNK fn_80180C7C(s32);                           /* extern */
extern const f32 lbl_803874F8;
extern const f32 lbl_803874FC;

u32 fn_8003D9D4(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    fn_80180C7C(arg0 + 0x90);
    M2C_FIELD(arg0, f32 *, 0x7C) = (f32) ((M2C_FIELD(arg0, f32 *, 0x5C) * M2C_FIELD(arg0, f32 *, 0x64)) / M2C_FIELD(arg0, f32 *, 0x60));
    return fn_801803D0((u32) (s32) (lbl_803874F8 * (M2C_FIELD(arg0, f32 *, 0x7C) / lbl_803874FC)), M2C_FIELD(arg0, f32 *, 0x74) / M2C_FIELD(arg0, f32 *, 0x78), M2C_FIELD(arg0, f32 *, 0x80), M2C_FIELD(arg0, f32 *, 0x84));
}
