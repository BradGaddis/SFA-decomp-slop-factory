#include "types.h"

extern "C" {

extern s16 lbl_802BD0D8[0xA];
extern f32 lbl_80387F18;
extern f32 lbl_80385B00;
extern s32 fn_8001CDA4(void);

void fn_8006D238(void) {
    s16 v;
    if (fn_8001CDA4() != 0) {
        v = 0;
    } else {
        f32 s = lbl_80387F18 * lbl_80385B00;
        v = (s16)((f32)lbl_802BD0D8[0] + s);
    }
    lbl_802BD0D8[0] = v;
}

}
