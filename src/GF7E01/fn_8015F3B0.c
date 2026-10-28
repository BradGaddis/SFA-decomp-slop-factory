#include "types.h"

f64 fn_801FFFF0(f32);
s16 fn_8015F100(f32);

extern const f32 lbl_8038AC08;
extern const f32 lbl_8038AC0C;

u32 fn_8015F3B0(f32 farg0) {
    if (farg0 >= lbl_8038AC08) {
        return 0U;
    }
    if (farg0 <= lbl_8038AC0C) {
        return 0x8000U;
    }
    return 0x4000 - (s16) fn_8015F100(farg0 / (f32) fn_801FFFF0(lbl_8038AC08 - (farg0 * farg0)));
}
