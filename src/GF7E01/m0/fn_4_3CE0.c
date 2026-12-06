#include "types.h"

extern void memset(void *, s32, u32);
extern s32 fn_800203E4(s32);
extern u32 fn_8001DA20(s32, void *);
extern void fn_8015E8A8(void *, void *, void *);
extern f32 fn_8015ECE4(void *);
extern u32 fn_8003ACC4(void *, f32);

extern u8 lbl_802A2E54;
__declspec(section ".data") extern u8 *lbl_4_bss_270;
extern const f32 lbl_4_rodata_138;
extern const f32 lbl_4_rodata_13C;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    s32 a;
} Ent;

s32 fn_4_3CE0(s32 id, f32 *out, s32 *st, s32 *mode) {
    u8 buf[4];
    f32 vecB[3] __attribute__((aligned(16)));
    f32 vecA[3] __attribute__((aligned(16)));
    s8 scores[32];
    f32 slots[4][3];
    u8 *base;
    s32 *q;
    Ent *list;
    s32 count;
    s32 n;
    s32 i;
    s32 j;
    s32 m;
    s32 idx;
    s32 best;
    s32 bestIdx;
    s32 v;
    s32 max;
    f32 *p;
    f32 *sl;
    Ent *e;

    st[0] = 0;
    st[2] = 0;
    if (lbl_802A2E54 & 1) {
        *mode = 0;
        goto done;
    }
    n = 0;
    if (lbl_802A2E54 & 2) {
        n = 2;
        buf[0] = 3;
        buf[1] = 3;
    }
    if (lbl_802A2E54 & 4) {
        buf[n] = 1;
        n++;
    }
    if (lbl_802A2E54 & 8) {
        buf[n] = 2;
        n++;
    }
    if (n <= 0) {
        n = 1;
        buf[0] = 0;
    }
    *mode = (s8)buf[fn_800203E4(n - 1)];
    switch (*mode) {
    case 0:
    default:
        *mode = 0;
        idx = 0;
        break;
    case 3:
        idx = 2;
        break;
    case 1:
    case 2:
        idx = 1;
        break;
    }
    base = lbl_4_bss_270;
    q = (s32 *)(base + idx * 4);
    count = q[0xD];
    list = (Ent *)(base + q[1]);
    if (count <= 0) {
        out[0] = out[1] = out[2] = (f32)(st[1] = 0);
        return -1;
    }
    memset(scores, 0, 0x20);
    n = 0;
    for (i = 0; i < 4; i++) {
        if (i != id && fn_8001DA20(i, &slots[n]) != 0) {
            n++;
        }
    }
    max = 0;
    for (m = 0; m < count; m++) {
        p = &list[m].x;
        vecB[0] = p[0];
        vecB[1] = p[1];
        vecB[2] = p[2];
        sl = &slots[0][0];
        for (j = 0; j < n; j++) {
            fn_8015E8A8(vecA, vecB, sl);
            v = (s32)(fn_8015ECE4(vecA) / lbl_4_rodata_138);
            if (v > 10) {
                v = 10;
            }
            scores[m] += v;
            if (v < 3) {
                scores[m] = -90;
            }
            sl += 3;
        }
        if (n >= 2 && *mode == 0 && fn_8003ACC4(vecB, lbl_4_rodata_13C) != 0) {
            scores[m] += 0x15;
        }
        if ((s8)scores[m] > max) {
            max = (s8)scores[m];
        }
    }
    idx = fn_800203E4(count - 1);
    best = -1;
    bestIdx = 0;
    for (i = 0; i < count; i++) {
        if (idx >= count) {
            idx = 0;
        }
        v = scores[idx];
        if (v > best) {
            bestIdx = idx;
            best = v;
        }
        idx++;
    }
    out[0] = ((f32 *)list)[bestIdx << 2];
    out[1] = ((f32 *)list)[(bestIdx << 2) + 1];
    out[2] = ((f32 *)list)[(bestIdx << 2) + 2];
    st[1] = (((s32 *)list)[(bestIdx << 2) + 3] << 16) / -360;
done:
    return 0;
}
