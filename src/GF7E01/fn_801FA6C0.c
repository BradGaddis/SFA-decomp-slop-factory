#include "types.h"

s32 fn_801FA6C0(u8 *arg0, u8 *arg1, s32 arg2) {
    u8 *a = arg0 - 1;
    u8 *b = arg1 - 1;
    u8 ca;
    u8 cb;

    arg2 += 1;
    while (--arg2 != 0) {
        ca = *++a;
        cb = *++b;
        if (ca != cb) {
            return (s32)ca - (s32)cb;
        }
        if (ca == 0) {
            break;
        }
    }
    return 0;
}
