#include "types.h"

extern s32 lbl_80385D3C;
extern f32 lbl_80385D40;

void fn_8003FC30(f32 farg0) {
    lbl_80385D40 = farg0;
}

s32 fn_8003FC38(void) {
    return lbl_80385D3C;
}
