#include "types.h"

extern u32 lbl_80386950;
extern f32 lbl_8038694C;
extern f32 lbl_80386948;

void fn_8016255C(u32 a, f32 f1, f32 f2) {
    switch (a) {
    case 0:
        lbl_80386950 = 2;
        break;
    case 1:
    case 10:
        lbl_80386950 = 4;
        break;
    case 11:
        lbl_80386950 = 5;
        break;
    case 12:
        lbl_80386950 = 6;
        break;
    case 13:
        lbl_80386950 = 7;
        break;
    }
    lbl_8038694C = f1;
    lbl_80386948 = f2;
}
