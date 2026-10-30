#include "types.h"

u8 *fn_801D6574(u8 *p, u8 *target) {
    s32 i;
    u8 *sub;
    s32 n;
    u8 *cur;

    i = 0;
    sub = *(u8 **) (p + 0x1fb8);
    n = *(s32 *) (sub + 0x178);
    cur = sub + 0x180;
    for (; i < n; i++, cur += 0xe0) {
        if (cur == target) {
            return p + 0x16a8 + i * 0x88;
        }
    }
    return NULL;
}
