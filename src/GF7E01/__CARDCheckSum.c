#include "types.h"

void __CARDCheckSum(u16 *p, s32 len, u16 *sum1, u16 *sum2) {
    s32 n;
    s32 i;

    n = len / 2;
    *sum2 = 0;
    *sum1 = 0;
    for (i = n; i > 0; i--) {
        *sum1 = *sum1 + *p;
        *sum2 = *sum2 + ~*p;
        p++;
    }
    if (*sum1 == 0xFFFF) {
        *sum1 = 0;
    }
    if (*sum2 == 0xFFFF) {
        *sum2 = 0;
    }
}
