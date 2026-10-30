#include "types.h"

extern void fn_80067B58(s32);

void fn_15_3B5C(u8 *self) {
    if (*(s16 *)(self + 0xDC) >= 0) {
        fn_80067B58(*(s16 *)(self + 0xDC));
    }
}
