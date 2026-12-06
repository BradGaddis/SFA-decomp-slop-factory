#include "types.h"

typedef struct Entry {
    u8 *owner;
    u32 unk4;
    u8 pad_008[0x38];
    f32 f_040;
    f32 f_044;
    f32 f_048;
    u8 pad_04C[0x44];
    f32 f_090;
    f32 f_094;
    f32 f_098;
    u8 pad_09C[4];
} Entry;

typedef struct Table {
    Entry *entries;
    u8 *flags;
    s16 max;
    s16 used;
    s16 high;
} Table;

extern Table lbl_802A65A0;
extern const f32 lbl_80385AF8;
extern const f32 lbl_80387088;
u32 fn_8015D214(u8 *);
u32 fn_80020318(u8 *);
u32 fn_8015D25C(u8 *);
u32 fn_8015DE64();
u32 fn_8015E8A8(f32 *, u8 *, f32 *);

s32 fn_80025C58(u8 *arg0) {
    Entry *e = NULL;
    u8 *obj;
    s32 idx;
    s32 i;
    s32 n;
    s32 has_old;
    f32 __attribute__((aligned(16))) vec[3];

    if (((u32) arg0 & 0xFF000000) != 0x80000000) {
        return -1;
    }
    if ((arg0[5] & 2) == 0) {
        return -1;
    }
    obj = *(u8 **) (arg0 + 0xC0);
    if (((u32) obj & 0xFF000000) != 0x80000000) {
        return -1;
    }
    has_old = 0;
    idx = (s32) *(u16 *) (arg0 + 0xCA) - 1;
    if (idx >= 0) {
        if (idx < lbl_802A65A0.max) {
            e = &lbl_802A65A0.entries[idx];
            if ((e->owner != arg0) || (e->unk4 != *(u32 *) arg0)) {
                e = NULL;
            }
        }
    }
    if (e == NULL) {
        s32 used = lbl_802A65A0.used;
        if (used < 0) {
            used = 0;
        }
        i = 0;
        n = lbl_802A65A0.max;
        if (n > 0) {
            do {
                if (used >= lbl_802A65A0.max) {
                    used = 0;
                }
                e = &lbl_802A65A0.entries[used];
                if (e->owner == NULL) {
                    break;
                }
                used++;
                i++;
            } while (--n != 0);
        }
        if (i >= lbl_802A65A0.max) {
            return -1;
        }
        e->owner = arg0;
        e->unk4 = *(u32 *) arg0;
        lbl_802A65A0.used = used + 1;
        idx = used;
    } else {
        has_old = 1;
        vec[0] = e->f_040;
        vec[1] = e->f_044;
        vec[2] = e->f_048;
    }
    *(u16 *) (arg0 + 0xCA) = idx + 1;
    if (lbl_802A65A0.high < idx) {
        lbl_802A65A0.high = idx;
    }
    lbl_802A65A0.flags[idx] = 1;
    fn_8015D214(arg0 + 0x40);
    fn_80020318(obj);
    fn_8015D25C((u8 *) e + 0x10);
    fn_8015DE64();
    fn_8015D25C((u8 *) e + 0x50);
    if (has_old) {
        fn_8015E8A8(vec, (u8 *) e + 0x40, vec);
        e->f_090 = vec[0] * lbl_80385AF8;
        e->f_094 = vec[1] * lbl_80385AF8;
        e->f_098 = vec[2] * lbl_80385AF8;
    } else {
        e->f_090 = lbl_80387088;
        e->f_094 = lbl_80387088;
        e->f_098 = lbl_80387088;
    }
    return 0;
}
