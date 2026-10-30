#include "types.h"

extern void fn_8001D1FC(s32);

s32 fn_13_1A30(s32 a, u8 *p) {
    if (*(s16 *)(p + 0x14) != 0) {
        fn_8001D1FC(a);
    }
    return 0;
}
