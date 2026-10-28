#include "types.h"

extern struct { s8 b[4]; } lbl_80386954;
extern const f32 lbl_8038AC58;
void fn_801625C0(f32 a, f32 b, f32 c) {
    lbl_80386954.b[0] = (s8)(lbl_8038AC58 * a);
    lbl_80386954.b[1] = (s8)(lbl_8038AC58 * b);
    lbl_80386954.b[2] = (s8)(lbl_8038AC58 * c);
}
