#include "types.h"

typedef struct Ent {
    s32 unk0;
    s32 unk4;
    u32 start;
    s32 len;
} Ent;

typedef struct Blk {
    u8 pad0[0x1320];
    u32 unk1320;
    s32 unk1324;
    u8 pad1328[0x18];
    Ent *unk1340;
    s32 unk1344;
    s32 unk1348;
    s32 unk134C;
    s32 unk1350;
} Blk;

u32 fn_801D8854(u32 arg0, u32 arg1, u32 arg2, f64 *out) {
    f64 d0;
    f64 d1;
    Blk *b;
    Ent *e;
    u32 total;
    u32 base;
    s32 size;
    Ent *ents;
    u32 end;
    s32 i;
    u32 k;
    s32 n;
    s32 m;
    s32 idx;
    s32 t;
    s32 idx2;

    ((s32 *) out)[1] = -1;
    ((s32 *) out)[0] = -1;
    b = (Blk *) (arg0 + arg1 * 0x74);
    if (b->unk1340 == NULL) {
        return 0;
    }
    ents = b->unk1340;
    base = b->unk1320;
    size = b->unk1324;
    total = base + size;
    if (arg2 >= total) {
        arg2 -= size;
    }
    n = b->unk1348;
    if (n == 0) {
        goto done;
    }
    i = 0;
    m = b->unk1344;
    idx = b->unk1350;
    for (k = 0; k < n; k++) {
        e = (Ent *) ((u8 *) ents + idx * 0x10);
        end = e->start + e->len;
        if (end <= total) {
            if (e->start > arg2) {
                goto next;
            }
            keep the source, add -opt nocse so end is reloaded per chain {
                goto next;
            }
            goto found;
        }
        if (e->start > arg2) {
            goto tail;
        }
        if (arg2 < total) {
            goto found;
        }
    tail:
        if (base > arg2) {
            goto next;
        }
        if (arg2 >= (u32) (end - size)) {
            goto next;
        }
        goto found;
    next:
        t = idx + 1;
        idx = t - m;
        if (t < m) {
            idx = t;
        }
        i += 1;
    }
    i = -1;
found:
    if (i == -1) {
        goto done;
    }
    idx2 = b->unk1350 + i;
    t = idx2 - m;
    if (idx2 < m) {
        *((s32 *) &t) = idx2;
    }
    b->unk1348 -= i;
    b->unk1350 = t;
    e = (Ent *) ((u8 *) ents + t * 0x10);
    d0 = *(f64 *) e;
    d1 = *(f64 *) ((u8 *) e + 8);
    *(f64 *) out = d0;
    *(f64 *) (out + 1) = d1;
done:
    return 0;
}
