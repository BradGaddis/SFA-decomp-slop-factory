#include "types.h"
typedef struct { u32 a, b; } Pair;
u32 fn_801B2004(u32 arg0, u32 arg1) {
    Pair *d = (Pair *) arg1;
    Pair *s = (Pair *) (arg0 + 0x28);
    if (fn_801B23D0(arg0) != 0) {
        return fn_801B24B4(0U, 0xFF020202U);
    }
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
    return 0U;
}
