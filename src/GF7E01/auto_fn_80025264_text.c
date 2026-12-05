#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec;

typedef struct {
    u8 pad[0x20];
    u32 prev;
    u32 zero;
    f32 a;
    Vec v;
    Vec b;
    u8 flag;
} Payload;

void fn_8015E8A8(Vec *, const Vec *, const Vec *);
f32 fn_8015ECE4(Vec *);
void fn_8015E8DC(Vec *, const Vec *, f32);
f32 fn_80061F84(Vec *, Vec *, Vec *, u32, s32, f32, f32);
void fn_80067828(f32, f32);
void fn_80067728(void *);

extern u8 lbl_802A65A0[];
extern Vec lbl_80223480;
extern const f32 lbl_80387088;
extern const f32 lbl_8038709C;
extern const f32 lbl_803870A0;
extern f32 lbl_803870B0;

u32 fn_80025264(u8 *arg0) {
    Vec v3 __attribute__((aligned(16)));
    Vec v2 __attribute__((aligned(16)));
    Vec v1 __attribute__((aligned(16)));
    Payload p;
    u8 *base;
    u8 *ep;
    u8 *t30;
    u32 ptr;
    f32 len;
    s32 count;
    s32 i;
    s32 first;
    u32 result;

    p.zero = 0;
    base = *(u8 **)lbl_802A65A0;
    p.a = lbl_80387088;
    count = *(s16 *)(lbl_802A65A0 + 8);
    first = 0;
    result = 0;
    for (i = 0; i < count; i++) {
        t30 = *(u8 **)base;
        if (t30 == 0) {
            goto next;
        }
        if (*(u32 *)t30 != *(u32 *)(base + 4)) {
            goto next;
        }
        if (*(u32 *)arg0 == (u32)t30) {
            goto next;
        }
        if (!(*(u32 *)(arg0 + 0x24) & *(u16 *)(t30 + 0xC8))) {
            goto next;
        }
        v2.x = *(f32 *)(base + 0x40);
        v2.y = *(f32 *)(base + 0x44);
        v2.z = *(f32 *)(base + 0x48);
        fn_8015E8A8(&v1, &v2, (Vec *)(arg0 + 4));
        len = fn_8015ECE4(&v1);
        if (!(len < *(f32 *)(arg0 + 0x10))) {
            goto next;
        }
        if (len > lbl_803870B0) {
            if (first == 0) {
                fn_80067828(*(f32 *)(arg0 + 4), *(f32 *)(arg0 + 0xC));
                first = 1;
            }
            fn_8015E8DC(&v1, &v1, lbl_803870A0 / len);
            if (fn_80061F84((Vec *)(arg0 + 4), &v1, &v3, *(u32 *)arg0, 1, lbl_8038709C, len) > lbl_80387088) {
                ptr = *(u32 *)base;
                if (ptr == 0) {
                    goto next;
                }
                if (ptr != p.prev) {
                    goto next;
                }
            }
        }
        ptr = *(u32 *)base;
        result += 1;
        p.v.x = v2.x;
        p.v.y = v2.y;
        p.v.z = v2.z;
        p.b.x = lbl_80223480.x;
        p.b.y = lbl_80223480.y;
        p.b.z = lbl_80223480.z;
        p.a = lbl_803870A0;
        p.flag = *(u8 *)(t30 + 0xCC);
        if (ptr == 0) {
            goto next;
        }
        if (!(*(u8 *)(ptr + 5) & 2)) {
            goto next;
        }
        if (*(u32 *)ptr + 0x10000 == 0xFFFF) {
            goto next;
        }
        if (*(void **)(ptr + 0xC4) == 0) {
            goto next;
        }
        if (*(u16 *)(arg0 + 0x28) >= 0xA8) {
            goto next;
        }
        ((void (*)(u32, u8 *, Payload *)) * (void **)(ptr + 0xC4))(ptr, arg0, &p);
    next:
        base += 0xA0;
    }
    if (first != 0) {
        fn_80067728(0);
    }
    return result;
}
