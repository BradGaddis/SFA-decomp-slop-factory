#include "types.h"

extern "C" {

__declspec(section ".data") extern u8 lbl_802A2D20[];
extern f32 lbl_8038A338;

f32 fn_801107D4(u32 arg0) {
    s16 *p;

    if ((u8) arg0 >= 8) {
        return lbl_8038A338;
    }
    p = (s16 *) (lbl_802A2D20 + (u8) arg0 * 16 + 0x24);
    return (f32) p[2] / (f32) p[3];
}

}
