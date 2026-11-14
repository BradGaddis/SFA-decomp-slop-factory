#include "types.h"

typedef struct {
    u32 f00;
    u16 f04;
    u16 f06;
    u32 f08;
    u32 f0C;
    f32 f10;
    s16 f14;
    u32 f18;
    s16 f1C;
    s16 f1E;
    u32 f20;
} Src;

typedef struct {
    s32 used;
    u16 f04;
    u16 f06;
    u32 f08;
    u32 f0C;
    f32 f10;
    s16 f14;
    u32 f18;
    s16 f1C;
    s16 f1E;
    u32 f20;
    u32 f24;
} Slot;

typedef struct {
    Slot *slots;
    s32 count;
} Pool;

extern Pool *lbl_80386B48;

u32 fn_80194294(Src *src) {
    s32 n;
    s32 i;
    s32 off;
    Slot *slot;
    Pool *pool;

    if (src->f18 == 0) {
        goto fail;
    }
    pool = lbl_80386B48;
    n = pool->count;
    off = 0;
    for (i = 0; i < n; i++) {
        if (*(s32 *) ((u8 *) pool->slots + off) == -1) {
            slot = &pool->slots[i];
            slot->used = src->f00;
            slot->f04 = src->f04;
            slot->f06 = src->f06;
            slot->f08 = src->f08;
            slot->f0C = src->f0C;
            slot->f10 = src->f10;
            slot->f14 = src->f14;
            slot->f18 = src->f18;
            slot->f1C = src->f1C;
            slot->f1E = src->f1E;
            slot->f20 = src->f20;
            pool->slots[i].used = 0;
            pool->slots[i].f24 = src->f08;
            goto done;
        }
        off += 0x28;
    }
fail:
    return 0x80000000;
done:
    return 0;
}
