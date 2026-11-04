#include "types.h"

s32 fn_8019E1C8(u8 *buf, s32 n, s16 *out) {
    s32 i;
    s32 k = 0x7FFFFFFF;
    for (i = 0; i < n - 1; i += 2) {
        if (*(s16 *)(buf + i) == -0x8000) {
            k = (i < 0x7FFFFFFF) ? i : 0x7FFFFFFF;
            break;
        }
    }
    if (k != 0x7FFFFFFF) { *out = (s16)k; return 0; }
    *out = 0;
    return -1;
}
