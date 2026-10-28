#include "types.h"

extern const f32 lbl_8038ADC8;
extern f32 lbl_803869E8;
extern f32 lbl_803869EC;

f32 fn_80175064(f32 x) {
    if (lbl_8038ADC8 == x) {
        return lbl_8038ADC8;
    }
    return lbl_803869EC - lbl_803869E8 / x;
}
