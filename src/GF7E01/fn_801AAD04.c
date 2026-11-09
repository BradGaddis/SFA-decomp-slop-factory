#include "types.h"

extern u8 lbl_803632C0[];

typedef struct {
    s32 (*fn)(s32);
    s32 arg;
} Entry;

s32 fn_801AAD04(void) {
    Entry *e = (Entry *)(lbl_803632C0 + 0x118) + 2 * 6;
    s32 *flags = (s32 *)(lbl_803632C0 + 0x298);
    s32 *counters = (s32 *)(lbl_803632C0 + 0x2B8);
    s32 result = 0;
    s32 i = 0;

    do {
        s32 (*fn)(s32) = e->fn;

        if (fn != NULL) {
            flags[2] = 1;
            result |= fn(e->arg);
            flags[2] = 0;
        }
        i++;
        e++;
    } while (i < 6);

    counters[2]++;
    return result;
}
