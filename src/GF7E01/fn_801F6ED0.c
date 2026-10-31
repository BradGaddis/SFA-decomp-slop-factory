#include "types.h"
s32 fn_801F6ED0(u8 *arg0, u8 *arg1, s32 arg2) {
    u8 *a = arg0 - 1;
    u8 *b = arg1 - 1;
    arg2 += 1;
    while (--arg2 != 0) {
        if (*++a != *++b) {
            if (*a < *b) return -1;
            return 1;
        }
    }
    return 0;
}
