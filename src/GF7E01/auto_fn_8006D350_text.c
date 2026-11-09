#include "types.h"

extern f32 fn_80089F7C(void);
__declspec(section ".data") extern volatile f32 lbl_802BD0B0;
extern f32 lbl_80385398;
extern f32 lbl_80385B00;
extern f32 lbl_80387DF0;
extern f32 lbl_80387E48;

void fn_8006D350(void) {
    f32 v;
    lbl_802BD0B0 += fn_80089F7C() * (lbl_80387E48 * lbl_80385B00);
    v = lbl_802BD0B0;
    if (v <= lbl_80387DF0 * -lbl_80385398) {
        lbl_802BD0B0 = v + lbl_80385398;
    }
}
