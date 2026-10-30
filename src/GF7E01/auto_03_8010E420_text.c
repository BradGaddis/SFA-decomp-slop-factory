#include "types.h"

typedef struct {
    s32 a;
    s32 b;
} Pair;

typedef struct {
    s32 idx;
    s32 a100;
    s32 id;
    s16 a108;
    s16 a10A;
    s8 a10C;
    u8 pad11[3];
} Entry;

typedef struct {
    u8 pad0[0x80];
    s32 count;
    u8 pad84[0xFC - 0x84];
    Entry entries[32];
} Table;

extern u8 *lbl_803863F0;

u8 *fn_8010E420(s32 id) {
    u8 *base;
    u8 *result;
    s32 i;
    s32 eid;

    base = lbl_803863F0;
    result = NULL;
    if (id < 0 || id >= 0xFF) {
        return NULL;
    }
    for (i = 0; i < ((Table *) base)->count; i++) {
        eid = ((Table *) base)->entries[i].id;
        if (eid == id) {
            u8 *e = base + i * 0x14;

            {
                u8 *p = base + (*(s32 *) (e + 0xFC) + 1) * 8;

                result = base + *(s32 *) (p + 4);
                break;
            }
            break;
        }
    }
    return result;
}

/* ENDFN */

s32 fn_8010E49C(s32 id) {
    u8 *base;
    s32 result;
    s32 i;
    s32 eid;

    base = lbl_803863F0;
    result = 0;
    if (id < 0 || id >= 0xFF) {
        return 0;
    }
    for (i = 0; i < ((Table *) base)->count; i++) {
        eid = ((Table *) base)->entries[i].id;
        if (eid == id) {
            result = ((Table *) base)->entries[i].a10C;
            break;
        }
    }
    return result;
}

s32 fn_8010E508(s32 id) {
    u8 *base;
    s32 result;
    s32 i;
    s32 eid;

    base = lbl_803863F0;
    result = 0;
    if (id < 0 || id >= 0xFF) {
        return 0;
    }
    for (i = 0; i < ((Table *) base)->count; i++) {
        eid = ((Table *) base)->entries[i].id;
        if (eid == id) {
            result = ((Table *) base)->entries[i].a10A;
            break;
        }
    }
    return result;
}

s32 fn_8010E570(s32 id) {
    u8 *base;
    s32 result;
    s32 i;
    s32 eid;

    base = lbl_803863F0;
    result = 0;
    if (id < 0 || id >= 0xFF) {
        return 0;
    }
    for (i = 0; i < ((Table *) base)->count; i++) {
        eid = ((Table *) base)->entries[i].id;
        if (eid == id) {
            result = ((Table *) base)->entries[i].a108;
            break;
        }
    }
    return result;
}

u8 *fn_8010E5D8(s32 id) {
    u8 *base;
    u8 *result;
    s32 i;
    s32 eid;

    base = lbl_803863F0;
    result = NULL;
    if (id < 0 || id >= 0xFF) {
        return NULL;
    }
    for (i = 0; i < ((Table *) base)->count; i++) {
        eid = ((Table *) base)->entries[i].id;
        if (eid == id) {
            result = base + *(s32 *) ((u8 *) base + ((Table *) base)->entries[i].idx * 8 + 8);
            break;
        }
    }
    return result;
}

s32 fn_8010E650(s32 id) {
    u8 *base;
    s32 result;
    s32 i;
    s32 eid;

    base = lbl_803863F0;
    result = 0;
    if (id < 0 || id >= 0xFF) {
        return 0;
    }
    for (i = 0; i < ((Table *) base)->count; i++) {
        eid = ((Table *) base)->entries[i].id;
        if (eid == id) {
            result = ((Table *) base)->entries[i].a100;
            break;
        }
    }
    return result;
}
