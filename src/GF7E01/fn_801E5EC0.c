#include "types.h"

__declspec(section ".data") extern void *lbl_80298300;

s32 fn_801E5EC0(void *arg0) {
    s32 (*fn)(u32);
    s32 ok;
    s32 ret;
    u32 v;

    ret = 0;
    if ((void *) lbl_80298300 == NULL) {
        ok = 0;
    } else if (M2C_FIELD(arg0, s32 *, 0) != 1) {
        ok = 0;
    } else if (M2C_FIELD(arg0, u32 *, 0x14) == 0U) {
        ok = 0;
    } else {
        ok = 1;
    }
    if (ok != 1) {
        return 0;
    }
    v = M2C_FIELD(arg0, u32 *, 0x14);
    if ((void *) lbl_80298300 != NULL) {
        fn = M2C_FIELD(lbl_80298300, s32 (**)(u32), 0x2C);
        if (fn != NULL) {
            ret = fn(v);
        }
    }
    return ret;
}
