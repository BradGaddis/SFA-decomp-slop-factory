#define fn_80043BBC__FPvUi fn_80043BBC
#include "types.h"

typedef struct {
    u32 w[10];
} Params;

extern "C" {
extern u32 lbl_8020A4C0[];
extern u32 lbl_802A2B50[];
extern u32 lbl_80385D5C;
extern f32 lbl_80387674;
extern void fn_8003E14C(void *, void *, void *, s32, f32);
}

void fn_80043BBC(void *a0, u32 a1) {
    u32 buf[3];
    Params params;

    buf[0] = a1;
    params = *(Params *)lbl_8020A4C0;
    buf[1] = (u32)lbl_802A2B50;
    buf[2] = (u32)lbl_802A2B50;
    lbl_80385D5C = 1;
    fn_8003E14C(a0, &params, buf, 0, lbl_80387674);
}
