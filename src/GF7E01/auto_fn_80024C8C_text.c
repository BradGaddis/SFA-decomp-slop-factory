#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    u8 *first;      /* 0x0 */
    u8 pad[4];
    s16 count;      /* 0x8 */
} List;

extern Vec3 lbl_802A2B50;
extern f32 lbl_80387088;
extern f32 lbl_8038709C;
extern List lbl_802A65A0;
extern void fn_8015E8A8(Vec3 *out, Vec3 *a, Vec3 *b);
extern f32 fn_8015ECE4(Vec3 *v);
extern f32 fn_8015EFD0(void *arg);
extern f32 fn_8015ECBC(Vec3 *a, Vec3 *b);

s32 fn_80024C8C(u8 *self, u8 *out, u8 *arg, Vec3 *sum)
{
    Vec3 v0 __attribute__((aligned(16)));
    Vec3 pt __attribute__((aligned(16)));
    f32 limit;
    f32 d;
    f32 dist;
    f32 diff;
    f32 dot;
    f32 s;
    u8 *n;
    u8 *node;
    s32 i;
    s32 count = 0;
    s32 maxState = -1;
    s32 state;

    sum->x = lbl_802A2B50.x;
    sum->y = lbl_802A2B50.y;
    sum->z = lbl_802A2B50.z;
    fn_8015E8A8(&v0, (Vec3 *)(self + 0x10), (Vec3 *)(self + 0x4));
    d = fn_8015ECE4(&v0);
    if (d <= lbl_8038709C) {
        return -1;
    }
    limit = fn_8015EFD0(arg);
    node = lbl_802A65A0.first;
    for (i = 0; i < lbl_802A65A0.count; i++) {
        n = *(u8 **)node;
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
        if (*(u8 *)(*(u8 **)(n + 0xc0) + 0x1e) >= 3) {
            goto next;
        }
        if (*(u8 *)(n + 4) == 5 && *(s8 *)(n + 0x1fc) != 0 &&
            *(u32 *)(n + 0x19c) == *(u32 *)self) {
            goto next;
        }
        pt.x = *(f32 *)(node + 0x40);
        pt.y = *(f32 *)(node + 0x44);
        pt.z = *(f32 *)(node + 0x48);
        fn_8015E8A8(&pt, &pt, (Vec3 *)(self + 0x4));
        dist = fn_8015ECE4(&pt);
        diff = dist - *(f32 *)(*(u8 **)(n + 0xc0) + 0x18);
        if (lbl_80387088 == diff) {
            goto next;
        }
        if (diff < d) {
            dot = fn_8015ECBC(&v0, &pt);
            if (dot / (d * dist) >= limit) {
                *(u32 *)out = *(u32 *)node;
                *(f32 *)(out + 0x8) = *(f32 *)(node + 0x40);
                *(f32 *)(out + 0xc) = *(f32 *)(node + 0x44);
                *(f32 *)(out + 0x10) = *(f32 *)(node + 0x48);
                *(f32 *)(out + 0x14) = pt.x / dist;
                *(f32 *)(out + 0x18) = pt.y / dist;
                *(f32 *)(out + 0x1c) = pt.z / dist;
                *(f32 *)(out + 0x4) = 1.0f;
                *(u8 *)(out + 0x20) = *(u8 *)(n + 0xcc);
                if (*(u32 *)out != 0) {
                    u8 *o = *(u8 **)out;

                    if ((*(u8 *)(o + 5) & 2) != 0) {
                        if (*(u32 *)o + 0x10000 != 0xffff) {
                            void (*fn)(u8 *, u8 *, u8 *) =
                                *(void (**)(u8 *, u8 *, u8 *))(o + 0xc4);
                            if (fn != 0 && *(u16 *)(self + 0x28) < 0xa8) {
                                fn(o, self, out);
                            }
                        }
                    }
                }
                s = 1.0f / dist;
                pt.x *= s;
                pt.y *= s;
                pt.z *= s;
                sum->x += pt.x;
                sum->y += pt.y;
                sum->z += pt.z;
                state = *(u8 *)(*(u8 **)(n + 0xc0) + 0x1e);
                if (maxState < state) {
                    maxState = state;
                }
                count++;
            }
        }
    next:
        node += 0xa0;
    }
    if (count >= 2) {
        s = 1.0f / (f32)count;
        sum->x *= s;
        sum->y *= s;
        sum->z *= s;
    }
    return maxState;
}
