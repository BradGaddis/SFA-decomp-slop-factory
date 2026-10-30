#include "types.h"

struct Cmp {
    u8 pad[4];
    u32* base;
    u32 key;
};

struct E {
    u32 v;
};

extern "C" int fn_801FA700(u32, u32);

extern "C" E* fn_8_3BCC(E* first, E* last, void* unused, Cmp* cmp) {
    int n = last - first;
    while (n > 0) {
        E* mid;
        int h;
        h = n / 2;
        mid = first + h;
        if (fn_801FA700(*cmp->base + mid->v, cmp->key) < 0) {
            first = mid + 1;
            n = n - (h + 1);
        } else {
            n = h;
        }
    }
    return first;
}
