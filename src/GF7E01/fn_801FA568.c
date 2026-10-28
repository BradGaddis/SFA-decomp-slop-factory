#include "types.h"

extern void exit(s32);
extern void __begin_critical_region(s32);
extern void __end_critical_region(s32);
extern u32 lbl_80385108[];

u32 fn_801FA568(s32 arg0) {
    u32 *p;
    u32 h;

    if ((arg0 < 1) || (arg0 > 6)) {
        return -1;
    }
    __begin_critical_region(4);
    p = lbl_80385108;
    p += arg0;
    h = *--p;
    if (h != 1) {
        *p = 0;
    }
    __end_critical_region(4);
    if ((h == 1) || ((h == 0) && (arg0 == 1))) {
        return 0;
    }
    if (h == 0) {
        exit(0);
    }
    ((void (*)(s32)) h)(arg0);
    return 0;
}
