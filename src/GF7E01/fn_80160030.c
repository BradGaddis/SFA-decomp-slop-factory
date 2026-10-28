#include "types.h"

typedef u32 (*Callback)(u32, s32);

extern u32 lbl_80385790;
extern Callback lbl_80386938;

u32 fn_80160030(u32 arg0) {
    if (lbl_80386938 != NULL) {
        lbl_80386938(arg0, -1);
    }
    if (arg0 != 0) {
        return fn_8012E91C(lbl_80385790, arg0);
    }
}
