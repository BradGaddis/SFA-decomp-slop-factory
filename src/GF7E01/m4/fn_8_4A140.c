#include "types.h"
extern void *memcpy(void *, const void *, u32);

typedef struct {
    u32 unk0;
    s32 count;
    u8 *data;
} Vec;

u8 *fn_8_4A140(Vec *v, u8 *first, u8 *last) {
    s32 n;

    if (first == last) {
        return first;
    }
    n = v->data + v->count - last;
    if (n != 0) {
        memcpy(first, last, n);
    }
    v->count -= last - first;
    return first;
}
