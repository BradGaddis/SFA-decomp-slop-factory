#include "types.h"

extern const f32 lbl_8038AC00;
extern f32 lbl_8038AC04;
f64 fn_801FFFF0(f32);
u32 fn_8015F100(f32);
u32 fn_8015F33C(f32 farg0) {
    if (farg0 >= lbl_8038AC00) {
        return 0x4000U;
    }
    if (farg0 <= lbl_8038AC04) {
        return -0x4000U;
    }
    return fn_8015F100(farg0 / (f32) fn_801FFFF0(-((farg0 * farg0) - lbl_8038AC00)));
}
