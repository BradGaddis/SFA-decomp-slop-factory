#include "types.h"

typedef struct Tmp {
    f32 f[4];
} Tmp;

extern "C" s32 fn_8001A0C8(u32);
extern "C" s32 fn_8001A050(u32, u8 *, s32);
extern "C" s32 fn_80160A74(u8 *, s32, s32);
extern "C" s32 fn_80160E14(s32, s32, Tmp *);
extern "C" void fn_80160D38(s32, s32, Tmp *);
extern "C" s32 fn_8017AF20(u8 *, s32, s32, s32);

__declspec(section ".data") extern u8 lbl_8021D350[];
extern "C" s32 lbl_8029AD90[];
extern "C" s32 lbl_8029AECC[];
extern "C" s32 lbl_80385BD8;
extern "C" s32 lbl_80385BDC;
extern "C" s32 lbl_80385BE0;
extern "C" s32 lbl_80385BE4;
extern "C" s32 lbl_80385BE8;
extern "C" s32 lbl_80385BEC;
extern "C" s32 lbl_80385BF0;
extern "C" const f32 lbl_80386D38;

extern "C" s32 fn_80017B84(s32 arg0) {
    Tmp sp;
    u32 *pB;
    u32 *pC;
    u8 *base;
    u8 *dst;
    u8 *ap;
    s16 *list;
    s32 sz;
    s32 sz2;
    s32 i;
    s32 n;
    s32 v;
    s32 r;

    base = lbl_8021D350;
    if (lbl_80385BEC > 0) {
        return -1;
    }
    if (arg0 < 0 || arg0 >= 0x4F) {
        lbl_80385BE8 = 1;
        return -1;
    }
    if (lbl_80385BD8 >= 0x4F) {
        lbl_80385BE8 = 2;
        return -1;
    }
    ap = (u8 *) lbl_8029AD90;
    for (i = lbl_80385BD8; i > 0; i--) {
        if (*(s32 *) ap == arg0) {
            return 1;
        }
        ap += 4;
    }
    pC = (u32 *) (base + 0x4BA4);
    dst = (u8 *) (lbl_80385BDC + lbl_80385BE4);
    sz = (fn_8001A0C8(pC[arg0]) + 0x1F) & ~0x1F;
    if (sz <= 0) {
        goto fail10;
    }
    if (sz >= lbl_80385BE0 - lbl_80385BE4) {
        goto fail10;
    }
    r = fn_8001A050(pC[arg0], dst, sz);
    if (sz != r - (s32) dst) {
        goto fail8;
    }
    n = *(s16 *) (dst + 6);
    if (n <= 0) {
        goto phase2;
    }
    r = fn_8017AF20(dst, 0, 0, arg0 + 2);
    if (r < 0) {
        goto fail4;
    }
    if (r == n) {
        goto phase2;
    }
fail4:
    lbl_80385BE8 = 4;
    return -1;
fail8:
    lbl_80385BE8 = 8;
    return -1;
fail10:
    lbl_80385BE8 = 0x10;
    return -1;

phase2:
    pB = (u32 *) (base + 0x4A68);
    list = (s16 *) ((u32 *) (base + 0x492C))[arg0];
    dst = (u8 *) (lbl_80385BDC + lbl_80385BE4);
    sz2 = (fn_8001A0C8(pB[arg0]) + 0x1F) & ~0x1F;
    if (sz2 <= 0) {
        goto fail7f;
    }
    if (sz2 >= lbl_80385BE0 - lbl_80385BE4) {
        goto fail7f;
    }
    r = fn_8001A050(pB[arg0], dst, sz2);
    if (sz2 != r - (s32) dst) {
        goto fail40;
    }
    goto loop;
advance:
    dst += *(u32 *) (dst + 4);
next:
    list += 1;
loop:
    r = *(s32 *) (dst + 4);
    if (r == 0) {
        goto done;
    }
    v = *list;
    if (v < 0) {
        goto done;
    }
    if (r < 0) {
        dst += 0x20;
        goto next;
    }
    if ((u32) r <= 0x20) {
        dst += r;
        goto next;
    }
    if (fn_80160A74(dst + 0x20, (s32) v, 1) < 0) {
        lbl_80385BE8 |= 0x20;
        goto advance;
    }
    if (v == 0x1570) {
        goto tail;
    }
    if (v >= 0x1570) {
        goto gt70;
    }
    if (v == 0x1563) {
        goto tail;
    }
    if (v >= 0x1563) {
        goto gt63;
    }
    if (v == 0x14CA) {
        goto tail;
    }
    if (v >= 0x14CA) {
        goto advance;
    }
    if (v == 0x14C7) {
        goto tail;
    }
    goto advance;
gt63:
    if (v == 0x1569) {
        goto tail;
    }
    if (v >= 0x1569) {
        goto advance;
    }
    if (v == 0x1566) {
        goto tail;
    }
    goto advance;
gt70:
    if (v == 0x157C) {
        goto tail;
    }
    if (v >= 0x157C) {
        goto gt7c;
    }
    if (v == 0x1578) {
        goto tail;
    }
    if (v >= 0x1578) {
        goto advance;
    }
    if (v == 0x1574) {
        goto tail;
    }
    goto advance;
gt7c:
    if (v == 0x1599) {
        goto tail;
    }
    if (v >= 0x1599) {
        goto advance;
    }
    if (v == 0x1581) {
        goto tail;
    }
    goto advance;
tail:
    if (fn_80160E14(v, -1, &sp) != 0) {
        sp.f[3] = sp.f[3] * lbl_80386D38;
        fn_80160D38(v, -1, &sp);
    }
    goto advance;
fail40:
    lbl_80385BE8 |= 0x40;
    return -1;
fail7f:
    lbl_80385BE8 |= 0x7F;
    return -1;
done:
    r = lbl_80385BE4 + sz2;
    lbl_8029AD90[lbl_80385BD8] = arg0;
    lbl_8029AECC[lbl_80385BD8] = lbl_80385BE4;
    lbl_80385BE4 = r;
    lbl_80385BF0 = r;
    lbl_80385BD8 = lbl_80385BD8 + 1;
    return 0;
}
