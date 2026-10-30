#include "types.h"

struct E {
    u32 key;
    u32 val;
};

extern "C" E* fn_8_3C5C(E* first, E* last, void* unused, u32* key) {
    s32 k = (s32)*key;
    int n = last - first;
    while (n > 0) {
        E* mid;
        int h;
        h = n / 2;
        mid = first + h;
        if ((s32)mid->key < k) {
            first = mid + 1;
            n = n - (h + 1);
        } else {
            n = h;
        }
    }
    return first;
}
