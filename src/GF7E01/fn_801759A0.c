#include "types.h"

extern void *lbl_80386A2C;

u32 fn_801759A0(void *arg0) {
    void *prev = lbl_80386A2C;
    u32 ret;
    if (prev != NULL) {
        ret = (u32) prev;
    } else {
        ret = 0;
    }
    lbl_80386A2C = arg0;
    return ret;
}
