#include "types.h"

extern u8 *lbl_80386390;
extern u32 lbl_80386394;
extern u32 lbl_80386398;
extern u32 *lbl_8038639C;
extern s32 *lbl_803863A0;
extern u32 *lbl_803863A4;

static inline s32 find_index(s32 id) {
    s32 i = -1;
    s32 j;

    if (id < 0 || (u32) id >= lbl_80386394) {
        i = -1;
    } else {
        for (j = 0; j < lbl_80386398; j++) {
            if (lbl_8038639C[j] == (u32) id) {
                i = j;
                break;
            }
        }
    }
    return i;
}

void *fn_80108CD8(s32 id, s32 idx) {
    s32 i;
    s32 j;
    u8 *p;

    i = find_index(id);
    if (i == -1) {
        return NULL;
    }
    if (idx < 0 || (u32) idx >= lbl_803863A4[i]) {
        return NULL;
    }
    p = lbl_80386390 + lbl_803863A0[i];
    j = 0;
    while (j < idx) {
        j++;
        p += 0x44;
        if (j > lbl_803863A4[i]) {
            return NULL;
        }
    }
    return p;
}

s32 fn_80108DA4(s32 id) {
    s32 i;

    if (id < 0 || (u32) id >= lbl_80386394) {
        return -1;
    }
    i = find_index(id);
    if (i == -1) {
        return -1;
    }
    return lbl_803863A4[i];
}

s32 fn_80108E34(s32 id) {
    s32 i = -1;
    s32 j;

    if (id < 0 || (u32) id >= lbl_80386394) {
        return -1;
    }
    for (j = 0; j < lbl_80386398; j++) {
        if (lbl_8038639C[j] == (u32) id) {
            i = j;
            break;
        }
    }
    return i;
}
