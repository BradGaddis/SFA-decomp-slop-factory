#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern volatile const u32 lbl_8038B100;
extern void fn_801FA8A0(...);

u32 wcstombs(u8 *dst, const u16 *src, u32 n) {
    u32 count = 0;
    s32 len;
    s16 c;
    u8 buf[4];
    u32 lead;
    u8 *p;

    if (dst == 0 || src == 0) {
        return 0;
    }
    while (count <= n) {
        c = *src++;
        if (c == 0) {
            dst[count] = 0;
            break;
        }
        lead = lbl_8038B100;
        if (c < 0x80) {
            len = 1;
        } else if (c < 0x800) {
            len = 2;
        } else {
            len = 3;
        }
        p = buf + len;
        switch (len) {
        case 3:
            *--p = (c & 0x3F) | 0x80;
            c >>= 6;
            /* fall through */
        case 2:
            *--p = (c & 0x3F) | 0x80;
            c >>= 6;
            /* fall through */
        case 1:
            p[-1] = c | ((u8 *)&lead)[len];
            break;
        }
        if (count + len > n) {
            break;
        }
        fn_801FA8A0(dst + count, buf, len);
        count += len;
    }
    return count;
}
