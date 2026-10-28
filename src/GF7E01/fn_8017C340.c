#include "types.h"

extern s32 *fn_8017C374(s32 arg0);

s32 fn_8017C340(s32 arg0) {
    s32 *p;

    p = fn_8017C374(arg0);
    if (p == 0) {
        return 0;
    }
    return p[3];
}
