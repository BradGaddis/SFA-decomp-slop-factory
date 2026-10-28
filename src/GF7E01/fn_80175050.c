#include "types.h"

extern f32 lbl_803869E8;
extern f32 lbl_803869EC;

void fn_80175050(f32 a, f32 b) {
    f32 sum = b + a;
    f32 prod = b * a;

    lbl_803869EC = sum;
    lbl_803869E8 = prod;
}
