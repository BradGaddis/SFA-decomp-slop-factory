#include "types.h"
extern M2C_UNK fn_801818A4();
extern u32 fn_8017528C();
extern M2C_UNK fn_80189314();
extern M2C_UNK fn_80175404();
extern u32 lbl_80386A50;
extern u32 lbl_80386A54;
extern u32 lbl_80386A58;
extern u32 lbl_80386A5C;

u32 fn_80177514(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    u32 h, x, y, w, saved;
    x = arg0;
    if (arg0 < lbl_80386A5C) x = lbl_80386A5C;
    y = arg1;
    if (arg1 < lbl_80386A58) y = lbl_80386A58;
    w = arg0 + arg2;
    if (lbl_80386A54 < w) w = lbl_80386A54;
    h = arg1 + arg3;
    if (lbl_80386A50 < h) h = lbl_80386A50;
    w -= x;
    saved = fn_8017528C();
    fn_80189314(x, y, w, h - y);
    fn_801818A4();
    return fn_80175404(saved, fn_8017528C(), 0);
}
