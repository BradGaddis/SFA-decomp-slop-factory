#include "types.h"

extern s32 lbl_80385BDC;
extern s32 lbl_80385BE0;
extern s32 lbl_80385BF0;

s32 fn_80017B64(void) {
    return lbl_80385BDC + lbl_80385BF0;
}

s32 fn_80017B74(void) {
    return lbl_80385BE0 - lbl_80385BF0;
}
