#include "types.h"

typedef struct {
    u32 *unk0;
    s32 count;
    u32 *data;
} Vec;

u32 *fn_8_4A1C4(Vec *v, u32 *first, u32 *last) {
    u32 *src; u32 *end; u32 *dst;
    if (first == last) return first;
    end = v->data + v->count;
    if (end - last != 0) {
        dst = first;
        src = last;
        while (src < end) *dst++ = *src++;
    }
    v->count -= last - first;
    return first;
}
