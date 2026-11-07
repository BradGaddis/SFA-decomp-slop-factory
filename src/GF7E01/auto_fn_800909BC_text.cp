#include "types.h"

extern "C" {
extern u8 lbl_802A2B60[];
extern f32 lbl_80385B00;
extern f32 lbl_80385F24;
extern f32 lbl_80385F28;
extern f32 lbl_803885C8;
extern f32 lbl_803885E8;
extern f32 lbl_80388608;
extern f32 lbl_8038860C;
extern f32 lbl_80388610;
extern void fn_80090A6C(u32 arg0);

void fn_800909BC(u32 arg0) {
    u16 id;
    f32 v;

    fn_80090A6C(arg0);
    id = *(u16 *)(lbl_802A2B60 + 0x148);
    if ((id != 0) || (*(u16 *)(lbl_802A2B60 + 0x14A) & 0x400)) {
        v = lbl_80385F24 * lbl_80388608;
        lbl_80385F24 = v;
        if (lbl_80385B00 >= lbl_8038860C) {
            lbl_80385F24 = v * lbl_80388608;
        }
        if (id != 0) {
            v = lbl_80385F28 + lbl_80385B00;
            lbl_80385F28 = v;
            if (v > lbl_80388610) {
                lbl_80385F28 = lbl_80388610;
            }
        } else {
            lbl_80385F28 = lbl_803885E8;
        }
    } else {
        lbl_80385F24 = lbl_803885C8;
        lbl_80385F28 = lbl_803885E8;
    }
}
}
