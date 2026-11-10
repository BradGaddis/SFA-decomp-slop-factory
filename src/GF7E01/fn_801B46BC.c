#include "types.h"

u32 fn_801B48A8(void *);                            /* extern */

void *fn_801B46BC(u8 *p, s32 len, u32 mask) {
    u8 *end = p + len;
    u8 c;
    s32 state = 0;

    for (; p < end; ) {
        c = *p++;
        switch (state) {
        case 0:
            if ((s8) c == 0) {
                state = 1;
            }
            break;
        case 1:
            if ((s8) c == 0) {
                state = 2;
            } else {
                state = 0;
            }
            break;
        case 2:
            if ((s8) c == 1) {
                state = 3;
            } else if ((s8) c != 0) {
                state = 0;
            }
            break;
        case 3:
            if (mask & fn_801B48A8(p - 4)) {
                return p - 4;
            }
            state = 0;
            break;
        }
    }
    return 0;
}
