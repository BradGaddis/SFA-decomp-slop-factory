#include "types.h"

extern u32 lbl_80385790;
extern void (*lbl_80386938)(u32, u32);

u32 fn_8015FFD4(u32 arg0) {
    u32 temp_r31;

    temp_r31 = fn_8012E820(lbl_80385790, arg0);
    if (((void (*)(u32, u32)) lbl_80386938) != NULL) {
        lbl_80386938(temp_r31, arg0);
    }
    return temp_r31;
}
