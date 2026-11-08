#include "types.h"
s32 fn_801CEA44(void);
s32 fn_801CEB3C(s32, s32);
s32 fn_801DF5FC(s32, s32, s32);
s32 fn_801DA7D4(u8 *a, s32 *o1, s32 *o2) {
    s32 v;
    s32 *p;
    if (fn_801CEA44()) return fn_801CEB3C(0, 0xFF000121);
    *o1 = *(s32 *)(a + 0xFB4);
    p = (s32 *) (a + 0xE40);
    *o2 = *(s32 *)(a + 0xFB8);
    v = *o2;
    if (v == 1) return 0;
    if (v == *(s32 *)(a + 0xE70)) { *o1 += *(s32 *)(a + 0xE6C); }
    else { if (p[0] != 0) { *o1 += fn_801DF5FC(p[9], v, p[10]); } }
    return 0;
}
