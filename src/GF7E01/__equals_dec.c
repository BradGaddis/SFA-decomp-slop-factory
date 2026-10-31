#include "types.h"

s32 __equals_dec(u8 *a, u8 *b) {
    s32 n2;
    s32 n1;
    s32 i;
    s32 n;

    if (a[5] == 0) {
        return b[5] == 0;
    }
    if (b[5] == 0) {
        return a[5] == 0;
    }
    if (*(s16 *) (a + 2) == *(s16 *) (b + 2)) {
        n1 = *(u8 *) (a + 4);
        n2 = *(u8 *) (b + 4);
        n = n1;
        if (n1 > n2) {
            n = n2;
        }
        for (i = 0; i < n; i++) {
            if (a[i + 5] != b[i + 5]) {
                return 0;
            }
        }
        if (n == n1) {
            for (; i < n2; i++) {
                if (b[i + 5] != 0) {
                    return 0;
                }
            }
        } else {
            for (; i < n1; i++) {
                if (a[i + 5] != 0) {
                    return 0;
                }
            }
        }
        return 1;
    }
    return 0;
}
