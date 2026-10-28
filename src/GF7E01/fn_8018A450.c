#include "types.h"

extern s32 lbl_80386B04;
u32 fn_8018A450(u32 arg0) {
    s32 r;

    r = fn_8018A034(arg0);
    if (r < 0) {
        return (u32) r;
    }
    fn_8018B03C(arg0);
    r = fn_8018B7D8();
    if (r < 0) {
        return (u32) r;
    }
    r = fn_8018E990(arg0);
    if (r < 0) {
        return (u32) r;
    }
    if (lbl_80386B04 != 0) {
        r = fn_801941C8(0U);
    } else {
        r = fn_801941C8(arg0);
    }
    if (r < 0) {
        return (u32) r;
    }
    return 0U;
}
