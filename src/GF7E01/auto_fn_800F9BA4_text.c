#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec;

extern f32 lbl_80385AF8;
extern const f32 lbl_80389BE4;
extern f32 lbl_80389BF0;
extern const f32 lbl_80389BF4;
extern const f32 lbl_80389C00;
extern const f32 lbl_80389C04;
extern const f32 lbl_80389C08;
extern const f32 lbl_80389C0C;
extern const f32 lbl_80389C10;

extern f32 *fn_80106CEC(s32);
extern s32 fn_80106D18(void);
extern void fn_8015E8A8(Vec *, Vec *, Vec *);
extern f32 fn_8015ECE4(Vec *);
extern void fn_8010712C(s32);

#define BEZIER(out, tt) \
    t2 = (tt) * (tt); \
    s = lbl_80389C00 - (tt); \
    s2 = s * s; \
    w0 = lbl_80389C04 * s2 * (tt); \
    t3 = t2 * (tt); \
    s3 = s2 * s; \
    w1 = lbl_80389C04 * s * t2; \
    out.x = t3 * c3x + (w1 * c2x + (w0 * c1x + s3 * c0x)); \
    out.y = t3 * c3y + (w1 * c2y + (w0 * c1y + s3 * c0y)); \
    out.z = t3 * c3z + (w1 * c2z + (w0 * c1z + s3 * c0z))

u32 fn_800F9BA4(s32 *idx, f32 *t, u32 flags, s32 n, f32 dist) {
    Vec v1 __attribute__((aligned(16)));
    Vec v2 __attribute__((aligned(16)));
    Vec v3 __attribute__((aligned(16)));
    f32 c0x, c0y, c0z;
    f32 c1x, c1y, c1z;
    f32 c2x, c2y, c2z;
    f32 c3x, c3y, c3z;
    f32 target;
    f32 len;
    f32 step;
    f32 saved;
    f32 oldt;
    f32 t2, s, s2, s3, t3, w0, w1;
    f32 *cp;
    s32 count;
    u32 done;
    u32 ret;
    s32 first;

    len = lbl_80389BE4;
    target = dist;
    ret = 0;
    done = 0;
    if (len == dist) {
        return 0;
    }
    if (flags & 2) {
        target = (lbl_80389BF0 * dist) / (lbl_80389BF4 * lbl_80385AF8);
    }
    target *= (f32) n;
    cp = fn_80106CEC(*idx);
    c1x = cp[3]; c1y = cp[4]; c1z = cp[5];
    c0x = cp[0]; c0y = cp[1]; c0z = cp[2];
    c2x = cp[6]; c2y = cp[7]; c2z = cp[8];
    c3x = cp[9]; c3y = cp[10]; c3z = cp[11];
    {
        f32 tt = *t;
        BEZIER(v1, tt);
    }
    step = lbl_80389C08;
    count = fn_80106D18();
    first = flags & 1;
    goto L_9F0C;

L_9D8C:
    saved = len;
    *t = *t + step;
    {
        f32 tt = *t;
        BEZIER(v2, tt);
    }
    fn_8015E8A8(&v3, &v1, &v2);
    len += fn_8015ECE4(&v3);
    if (len >= target) {
        if (lbl_80389C0C == step) {
            done = 1;
            goto L_9E74;
        }
        len = saved;
        *t = oldt;
        step *= lbl_80389C10;
    }
L_9E50:
    v1.x = v2.x;
    v1.y = v2.y;
    v1.z = v2.z;
L_9E68:
    oldt = *t;
    if (*t < lbl_80389C00) {
        goto L_9D8C;
    }
L_9E74:
    if (done != 0) {
        goto L_9F0C;
    }
    *idx = *idx + 1;
    *t = lbl_80389BE4;
    if (*idx >= count) {
        if (first != 0) {
            *idx = 0;
            *t = lbl_80389BE4;
            fn_8010712C(0);
        } else {
            *idx = *idx - 1;
            done = 1;
            ret = 1;
            *t = lbl_80389C00;
        }
        cp = fn_80106CEC(*idx);
        c1x = cp[3]; c1y = cp[4]; c1z = cp[5];
        c0x = cp[0]; c0y = cp[1]; c0z = cp[2];
        c2x = cp[6]; c2y = cp[7]; c2z = cp[8];
        c3x = cp[9]; c3y = cp[10]; c3z = cp[11];
    }
L_9F0C:
    if (done == 0) {
        goto L_9E68;
    }
    return ret;
}
