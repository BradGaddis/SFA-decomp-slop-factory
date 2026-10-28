#include "types.h"

extern void fn_801A2408();
extern void fn_801DC8C0();

u32 fn_801CAEB4(u32 arg0) {
    u32 v;
    u32 *p = (u32 *) *(u32 *) (arg0 + 0x1FFC);
    u32 *q = (u32 *) (arg0 + 0x1018);
    v = p[0];

    p[11] = 0;
    if (*(s32 *) (arg0 + 0x50) != 1) {
        fn_801A2408(v, 0);
        fn_801DC8C0(q, 0);
    }
    return 0;
}
