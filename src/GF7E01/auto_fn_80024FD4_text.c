#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    u8 *first;      /* 0x0 */
    u8 pad[4];
    s16 count;      /* 0x8 */
} List;

extern f32 lbl_8038709C;
extern List lbl_802A65A0;
extern void fn_8015E8A8(Vec3 *out, Vec3 *a, Vec3 *b);
extern f32 fn_8015ECE4(Vec3 *v);
extern f32 fn_8015EFD0(void *arg);
extern f32 fn_8015ECBC(Vec3 *a, Vec3 *b);

s32 fn_80024FD4(u8 *self, u8 *arg)
{
    Vec3 v0 __attribute__((aligned(16)));
    Vec3 pt __attribute__((aligned(16)));
    f32 limit;
    f32 d;
    f32 dist;
    f32 best;
    f32 dot;
    u8 *node;
    s32 i;
    s32 count;
    s32 result = 0;

    fn_8015E8A8(&v0, (Vec3 *)(self + 0x10), (Vec3 *)(self + 0x4));
    d = fn_8015ECE4(&v0);
    if (d <= lbl_8038709C) {
        return 0;
    }
    limit = fn_8015EFD0(arg);
    node = lbl_802A65A0.first;
    count = lbl_802A65A0.count;
    best = d;
    for (i = 0; i < count; ) {
        u8 *n = *(u8 **)node;

        if (n == 0) {
            goto next;
        }
        if (*(u32 *)n != *(u32 *)(node + 4)) {
            goto next;
        }
        if (*(u32 *)self == (u32)n) {
            goto next;
        }
        if ((*(u32 *)(self + 0x24) & *(u16 *)(n + 0xc8)) == 0) {
            goto next;
        }
        pt.x = *(f32 *)(node + 0x40);
        pt.y = *(f32 *)(node + 0x44);
        pt.z = *(f32 *)(node + 0x48);
        fn_8015E8A8(&pt, &pt, (Vec3 *)(self + 0x4));
        dist = fn_8015ECE4(&pt);
        if (dist < best) {
            dot = fn_8015ECBC(&v0, &pt);
            if (dot / (d * dist) >= limit) {
                best = dist;
                result = *(s32 *)node;
            }
        }
    next:
        i++;
        node += 0xa0;
    }
    if (best < d) {
        return result;
    }
    return 0;
}
