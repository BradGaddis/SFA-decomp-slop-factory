#include "types.h"

s32 fn_801AD640(void *arg0);

u32 fn_801ADAD0(void *arg0, s32 arg1) {
    u32 r;
    s32 t;
    if (arg1 == 0x51) {
        r = 4U;
    } else if (arg1 == 0x61) {
        r = 5U;
    } else {
        t = fn_801AD640(arg0);
        if (t == 0x51) {
            r = 4U;
        } else if (t == 0x61) {
            r = 5U;
        } else {
            r = 5U;
        }
    }
    return r;
}
