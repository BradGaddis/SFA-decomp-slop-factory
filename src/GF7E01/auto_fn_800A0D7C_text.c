#include "types.h"

extern f32 fn_8015EFD0(s32);
extern const f32 lbl_80388AB8;
extern const f32 lbl_80388B2C;
extern M2C_UNK fn_8015F068(s32);

/* extern */

f32 fn_800A0D7C(f32 farg0) {
    return lbl_80388AB8 - fn_8015EFD0((s32) (lbl_80388B2C * farg0));
}

/* extern */

void fn_800A0DB8(f32 farg0) {
    fn_8015F068((s32) (lbl_80388B2C * farg0));
}
