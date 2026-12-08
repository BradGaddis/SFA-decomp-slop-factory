#include "types.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;

extern u8 *lbl_803861D8;
extern u8 *lbl_803861DC;
extern u8 *lbl_803861E0;
extern u8 *lbl_803861E4;
extern Vec3 lbl_802D28CC;
extern Vec3 lbl_802D2918;
extern const f32 lbl_803894F0;
extern const f32 lbl_803894F4;
extern const f32 lbl_80389510;
extern const f32 lbl_80389520;
extern const f32 lbl_80389524;
extern const f32 lbl_8038952C;
extern const f32 lbl_80389534;
extern const f32 lbl_8038953C;
extern const f32 lbl_80389540;
extern const f32 lbl_80389544;

extern Vec3 fn_800D9760(Vec3 *keys, f32 t, f32 b);
extern void fn_800DFB3C(u8 *self);
extern void fn_800D3D44(u8 *g, Vec3 *v);
extern s32 fn_800D38E4(u8 *g);
extern Vec3 fn_800D9AA4(u8 *self, s32 i);
extern Vec3 fn_800E16E0(Vec3 *a, Vec3 *b);
extern Vec3 fn_800E152C(Vec3 *a, f32 s);
extern Vec3 fn_800E1554(Vec3 *a, Vec3 *b);
extern Vec3 fn_800E1588(Vec3 *a, f32 s);
extern Vec3 *fn_800E1470(u8 *self, s32 i);
extern s16 *fn_800E13B0(u8 *self, s32 i);
extern u8 *fn_800E1260(u8 *self, s32 i);
extern s32 fn_800E1184(u8 *p, f32 a, f32 b);
extern f32 fn_800E1354(u8 *p, f32 a, f32 b);
extern f32 fn_800E15B0(f32 *out, f64 x);
extern f64 fn_801FF69C(f64 x);
extern f64 __fabs(f64 x);
extern s32 fn_80108E34(s32 x);
extern s32 fn_80108DA4(s32 x);
extern u8 *fn_80108CD8(s32 x);
extern void fn_800FA944(Vec3 *v, f32 f, void *a, void *b, void *c, void *d);
extern f32 fn_8015F068(s32 a);
extern f32 fn_8015EFD0(s32 a);

static inline u8 *node4(u8 *b, u8 *z) {
    u8 *d = *(u8 * volatile *)b;
    u8 o = *(u8 *)(d + 0x4);
    return o ? *(u8 **)(b + o) : z;
}
static inline u8 *node7(u8 *p, u8 *z) {
    u8 o = *(u8 *)(*(u8 **)p + 0x7);
    return o ? p + o : z;
}
#define OFF4 (*(u8 *)(*(u8 **)base + 0x4))
#define OFF8 (*(u8 *)(*(u8 **)base + 0x8))
#define OFFA (*(u8 *)(*(u8 **)base + 0xa))
#define P4() node4(base, zz)
#define P7(p) node7((u8 *)(p), zz)

s32 fn_800DFEBC(u8 *self, f32 dt) {
    Vec3 V1EC;
    Vec3 V1E0;
    Vec3 V1D4;
    Vec3 V1C8;
    Vec3 V1BC;
    Vec3 V1B0;
    Vec3 V1A4;
    Vec3 V198;
    Vec3 V18C;
    Vec3 V180;
    Vec3 V174;
    Vec3 V168;
    Vec3 V15C;
    Vec3 V150;
    Vec3 V144;
    Vec3 V138;
    Vec3 V12C;
    Vec3 V120;
    Vec3 V114;
    Vec3 V108;
    Vec3 V0FC;
    Vec3 V0F0;
    Vec3 V0E4;
    Vec3 V0D8;
    Vec3 V0CC;
    Vec3 V0C0;
    Vec3 V0B4;
    Vec3 V0A8;
    Vec3 V09C;
    Vec3 V090;
    Vec3 V084;
    Vec3 V078;
    Vec3 V06C;
    Vec3 V060;
    Vec3 V054;
    Vec3 V048;
    Vec3 V03C;
    Vec3 V030;
    Vec3 V024;
    Vec3 V018;
    Vec3 V00C;
    f32 S008;

    u8 *base;
    u8 *zz;
    u8 *p29;
    u8 *p30;
    u8 *node;
    f32 zero;
    f32 f31;
    f32 f30;
    f32 f29;
    f32 f28;
    f32 f27;
    f32 f26;
    f32 f25;
    f32 f24;
    f32 u1;
    f32 up;
    f32 um;
    f32 t;
    f32 nft;
    f32 nup;
    f32 hgt;
    f32 rr;
    s32 nn;
    u32 n47;
    s32 k;
    u8 flags;
    f32 *dp;
    f32 *gp;
    Vec3 *vp;

    zz = (u8 *)0;
    f28 = dt;
    zero = lbl_803894F0;
    if (zero == f28) {
        return 1;
    }

    if (*(u8 *)(lbl_803861E0 + 0x71) == 4) {
        hgt = *(f32 *)(lbl_803861E0 + 0x68);
        rr = zero;
        if ((hgt > zero) == 0) {
            rr = lbl_803894F0;
        } else {
            f32 cur = *(f32 *)self;
            rr = (cur >= hgt) ? lbl_803894F4 : cur / hgt;
        }
        V1A4 = fn_800D9760((Vec3 *)(lbl_803861E0 + 0x88), rr, *(f32 *)(lbl_803861E0 + 0x80));
        V1EC.x = V1A4.x;
        V1EC.y = V1A4.y;
        V1EC.z = V1A4.z;
    }

    *(f32 *)self = *(f32 *)self + dt;
    f31 = lbl_803894F0;
    hgt = *(f32 *)(lbl_803861E0 + 0x68);
    if ((hgt > lbl_803894F0) == 0) {
        f31 = lbl_803894F0;
    } else {
        f32 cur = *(f32 *)self;
        f31 = (cur >= hgt) ? lbl_803894F4 : cur / hgt;
    }

    base = self + 8;
    V1E0 = *(Vec3 *)(base + OFFA);
    V1D4 = *(Vec3 *)(base + OFF8);

    if (*(u8 *)(lbl_803861DC + 0x50) != 0) {
        flags = self[4];
        p29 = self + *(u8 *)(lbl_803861DC + 0x50);
        if (flags & 2) {
            n47 = *(u8 *)(lbl_803861DC + 0x47);
            if (n47 == 0) {
                goto L0268;
            }
            p30 = n47 ? *(u8 **)(lbl_803861DC + 0x4c) : (u8 *)lbl_803861E4 + 0xcc;
            nn = (s32)n47 - 2;
            if (f31 >= lbl_803894F4) {
                dp = (f32 *)(base + OFFA);
                dp[0] = ((Vec3 *)p30)[nn - 2].x;
                dp[1] = ((Vec3 *)p30)[nn - 2].y;
                dp[2] = ((Vec3 *)p30)[nn - 2].z;
            } else {
                Vec3 *a0;
                Vec3 *q0;
                Vec3 *q1;
                Vec3 *q2;
                Vec3 *q3;
                f32 rx;
                f32 ry;
                f32 rz;
                f30 = f31 * (f32)(nn - 1) + lbl_803894F4;
                k = (s32)(f32)fn_801FF69C(f30);
                t = f30 - (f32)k;
                a0 = (Vec3 *)p30;
                q0 = &a0[k];
                q1 = &a0[k - 1];
                q2 = &a0[k + 1];
                q3 = &a0[k + 2];
                nft = -t;
                u1 = t - lbl_803894F4;
                up = lbl_803894F4 + t;
                um = t - lbl_80389534;
                f25 = (um * (nft * u1)) / lbl_80389540;
                f24 = (um * (up * u1)) * lbl_8038952C;
                f26 = (u1 * (up * t)) / lbl_80389540;
                nup = -up;
                f27 = (um * (nup * t)) * lbl_8038952C;
                rx = q0->x * f24 + q1->x * f25 + q2->x * f27 + q3->x * f26;
                ry = q0->y * f24 + q1->y * f25 + q2->y * f27 + q3->y * f26;
                rz = q0->z * f24 + q1->z * f25 + q2->z * f27 + q3->z * f26;
                vp = (Vec3 *)(base + OFFA);
                vp->x = rx;
                vp->y = ry;
                vp->z = rz;
            }
            fn_800DFB3C(self);
            V198 = fn_800E16E0((Vec3 *)(base + OFF8), &V1D4);
            dp = (f32 *)p29;
            dp[0] = V198.x;
            dp[1] = V198.y;
            dp[2] = V198.z;
            dp[0] = (f32)((f64)dp[0] / (f64)dt);
            dp[1] = (f32)((f64)dp[1] / (f64)dt);
            dp[2] = (f32)((f64)dp[2] / (f64)dt);
            goto done;
        }
        goto L0754;
    L0268:
        {
            s16 xh = *(s16 *)(lbl_803861D8 + 0x156);
            if (xh >= 0) {
                s32 qq = (s32)(f32)xh;
                if (fn_80108E34(qq) != -1) {
                    s32 num = fn_80108DA4(qq);
                    f32 u;
                    u8 *cp;
                    f24 = fn_800E15B0(&S008, f31 * (f32)num);
                    u = S008;
                    if ((s32)u < num) {
                        cp = fn_80108CD8(qq);
                        fn_800FA944((Vec3 *)(base + OFFA), f24, cp, cp + 0xc, cp + 0x18,
                                    cp + 0x24);
                    }
                }
                fn_800DFB3C(self);
                V18C = fn_800E16E0((Vec3 *)(base + OFF8), &V1D4);
                dp = (f32 *)p29;
                dp[0] = V18C.x;
                dp[1] = V18C.y;
                dp[2] = V18C.z;
                dp[0] = (f32)((f64)dp[0] / (f64)dt);
                dp[1] = (f32)((f64)dp[1] / (f64)dt);
                dp[2] = (f32)((f64)dp[2] / (f64)dt);
                goto done;
            }
        }
        {
            u8 *p27;
            if (*(u8 *)(lbl_803861E0 + 0x85) != 0) {
                p27 = n47 ? *(u8 **)(lbl_803861DC + 0x4c) : (u8 *)lbl_803861E4 + 0xcc;
                if (P4() == 0) {
                    gp = (f32 *)&lbl_802D28CC;
                    dp = (f32 *)p27;
                    dp[0] = dp[0] + gp[0];
                    dp[1] = dp[1] + gp[1];
                    dp[2] = dp[2] + gp[2];
                    dp[3] = dp[3] + gp[0];
                    dp[4] = dp[4] + gp[1];
                    dp[5] = dp[5] + gp[2];
                    dp[6] = dp[6] + gp[0];
                    dp[7] = dp[7] + gp[1];
                    dp[8] = dp[8] + gp[2];
                    dp[9] = dp[9] + gp[0];
                    dp[10] = dp[10] + gp[1];
                    dp[11] = dp[11] + gp[2];
                }
                up = lbl_803894F4 - f31;
                V138 = fn_800E1588((Vec3 *)(p27 + 0x24), f31 * f31 * f31);
                f26 = lbl_8038953C * up;
                V144 = fn_800E1588((Vec3 *)(p27 + 0x18), f31 * (f26 * f31));
                V150 = fn_800E1588((Vec3 *)(p27 + 0x0c), f31 * (f26 * up));
                V15C = fn_800E1588((Vec3 *)p27, up * (up * up));
                V168 = fn_800E1554(&V15C, &V150);
                V174 = fn_800E1554(&V168, &V144);
                V180 = fn_800E1554(&V174, &V138);
                dp = (f32 *)(base + OFFA);
                dp[0] = V180.x;
                dp[1] = V180.y;
                dp[2] = V180.z;
                fn_800DFB3C(self);
                V12C = fn_800E16E0((Vec3 *)(base + OFF8), &V1D4);
                dp = (f32 *)p29;
                dp[0] = V12C.x;
                dp[1] = V12C.y;
                dp[2] = V12C.z;
                dp[0] = (f32)((f64)dp[0] / (f64)dt);
                dp[1] = (f32)((f64)dp[1] / (f64)dt);
                dp[2] = (f32)((f64)dp[2] / (f64)dt);
                goto done;
            }
            if (!(flags & 8)) {
                if (P4() == 0) {
                    gp = (f32 *)&lbl_802D28CC;
                    dp = (f32 *)(base + OFFA);
                    dp[0] = dp[0] + gp[0];
                    dp[1] = dp[1] + gp[1];
                    dp[2] = dp[2] + gp[2];
                }
            }
            V120 = fn_800E1588((Vec3 *)(lbl_803861D8 + 0x128), dt);
            dp = (f32 *)p29;
            dp[0] = dp[0] + V120.x;
            dp[1] = dp[1] + V120.y;
            dp[2] = dp[2] + V120.z;
            if (*(u8 *)(lbl_803861DC + 0x51) != 0) {
                f32 sc = *(f32 *)(self + *(u8 *)(lbl_803861DC + 0x51));
                dp[0] = (f32)((f64)dp[0] * (f64)sc);
                dp[1] = (f32)((f64)dp[1] * (f64)sc);
                dp[2] = (f32)((f64)dp[2] * (f64)sc);
            }
            if (*(f32 *)(lbl_803861E0 + 0x7c) != lbl_803894F0) {
                f32 dd;
                if (*(u8 *)(lbl_803861DC + 0x53) != 0) {
                    dd = *(f32 *)(self + *(u8 *)(lbl_803861DC + 0x53));
                } else {
                    dd = *(f32 *)(lbl_803861D8 + 0xe8);
                }
                dp[1] = dp[1] - (*(f32 *)(lbl_803861E0 + 0x7c) * dt) * dd;
            }
            V114 = fn_800E1588((Vec3 *)p29, dt);
            dp = (f32 *)(base + OFFA);
            dp[0] = dp[0] + V114.x;
            dp[1] = dp[1] + V114.y;
            dp[2] = dp[2] + V114.z;
            fn_800DFB3C(self);
            goto done;
        }
    L0754:
        if (P4() == 0) {
            gp = (f32 *)&lbl_802D28CC;
            dp = (f32 *)(base + OFFA);
            dp[0] = dp[0] + gp[0];
            dp[1] = dp[1] + gp[1];
            dp[2] = dp[2] + gp[2];
        }
        fn_800DFB3C(self);
    }
done:
    {
    s32 cnt;
    s32 i;
    s32 m;
    fn_800D3D44(lbl_803861D8, (Vec3 *)(base + OFF8));
    cnt = 0;
    {
        s32 cond = 0;
        if (*(u8 *)(lbl_803861E0 + 0x70) != 0 &&
            *(f32 *)(lbl_803861E0 + 0x6c) != lbl_803894F0) {
            cond = 1;
        }
        if ((u8)cond == 0) {
            goto L0EA8;
        }
    }
    p29 = self + *(u8 *)(lbl_803861DC + 0x55);
    if (*(u8 *)(lbl_803861E0 + 0x71) == 4) {
        V108 = fn_800D9760((Vec3 *)(lbl_803861E0 + 0x88), f31, *(f32 *)(lbl_803861E0 + 0x80));
        V1C8 = V108;
        f24 = *(f32 *)(lbl_803861E0 + 0x6c) / (f32)(*(u8 *)(lbl_803861E0 + 0x70));
        f25 = (lbl_803894F4 - *(f32 *)p29) * f24;
        while (f25 <= dt) {
            if (p29[0xa] != 0) {
                p29[0x9] = p29[0x9] + 1;
                p29[0xa] = p29[0xa] - 1;
            }
            if (!(self[4] & 4) && p29[0x9] != 0) {
                p29[0x9] = p29[0x9] - 1;
            }
            if (self[4] & 4) {
                p29[0x8] = p29[0x8] ? p29[0x8] - 1 : *(u8 *)(lbl_803861E0 + 0x70);
                V0D8 = fn_800E16E0(&V1C8, &V1EC);
                V0E4 = fn_800E152C(&V0D8, dt);
                V0F0 = fn_800E1588(&V0E4, f25);
                V0FC = fn_800E1554(&V1EC, &V0F0);
                vp = fn_800E1470(self, 0);
                vp->x = V0FC.x;
                vp->y = V0FC.y;
                vp->z = V0FC.z;
                if (!(self[4] & 2)) {
                    self[4] = self[4] & ~4;
                }
            }
            f25 = f25 + f24;
            cnt = cnt + 1;
        }
        f25 = f25 - dt;
        *(f32 *)p29 = (f24 - f25) / f24;
        if (self[4] & 2) {
            *(f32 *)(p29 + 4) = *(f32 *)p29;
        }
    } else {
        f30 = *(f32 *)(lbl_803861E0 + 0x6c) / (f32)(*(u8 *)(lbl_803861E0 + 0x70));
        f29 = (lbl_803894F4 - *(f32 *)p29) * f30;
        while (f29 <= dt) {
            if (p29[0xa] != 0) {
                p29[0x9] = p29[0x9] + 1;
                p29[0xa] = p29[0xa] - 1;
            }
            if (!(self[4] & 4) && p29[0x9] != 0) {
                p29[0x9] = p29[0x9] - 1;
            }
            if (self[4] & 4) {
                p29[0x8] = p29[0x8] ? p29[0x8] - 1 : *(u8 *)(lbl_803861E0 + 0x70);
                m = 0;
                if (*(u8 *)(lbl_803861E0 + 0x77) == 2) {
                    if (P4() != 0) {
                        m = 1;
                    }
                }
                if ((u8)m != 0) {
                    V0CC = fn_800E16E0((Vec3 *)(base + OFFA), &V1E0);
                    V0C0 = fn_800E152C(&V0CC, dt);
                    V0B4 = fn_800E1588(&V0C0, f29);
                    V0A8 = fn_800E1554(&V1E0, &V0B4);
                    p30 = (u8 *)&V0A8;
                } else if (self[4] & 8) {
                    V09C = fn_800E16E0((Vec3 *)(base + OFF8), &V1D4);
                    V090 = fn_800E152C(&V09C, dt);
                    V084 = fn_800E1588(&V090, f29);
                    V078 = fn_800E1554(&V1D4, &V084);
                    p30 = (u8 *)&V078;
                } else {
                    p30 = (u8 *)(base + OFF8);
                    V06C = fn_800E1588(&lbl_802D28CC, dt - f29);
                    V060 = fn_800E152C(&V06C, dt);
                    V054 = fn_800E16E0((Vec3 *)p30, &V1D4);
                    V048 = fn_800E152C(&V054, dt);
                    V03C = fn_800E1588(&V048, f29);
                    V030 = fn_800E1554(&V1D4, &V03C);
                    V024 = fn_800E1554(&V030, &V060);
                    p30 = (u8 *)&V024;
                }
                vp = fn_800E1470(self, 0);
                vp->x = ((Vec3 *)p30)->x;
                vp->y = ((Vec3 *)p30)->y;
                vp->z = ((Vec3 *)p30)->z;
                if (*(u8 *)(lbl_803861D8 + 0x47) & 0x10) {
                    if (P4() != 0) {
                        if (P7(P4()) != 0) {
                            f32 ay;
                        f32 az;
                        f32 ax;
                        f32 mx;
                        V1BC = *(Vec3 *)(P7(P4()) + 0xc);
                        ay = (f32)__fabs(V1BC.y);
                        az = (f32)__fabs(V1BC.z);
                        mx = az;
                        mx = (mx < ay) ? ay : mx;
                        ax = (f32)__fabs(V1BC.x);
                        mx = (mx < ax) ? ax : mx;
                        {
                            u32 cx = ((s32)(lbl_80389544 * V1BC.x / mx)) >> 11 & 0x1f;
                            u32 cz = ((s32)(lbl_80389544 * V1BC.z / mx)) >> 11 & 0x1f;
                            u32 cy = ((s32)(lbl_80389544 * V1BC.y / mx)) >> 11 & 0x1f;
                            *(u16 *)fn_800E13B0(self, 0) =
                                (u16)(cx | (cy << 5) | (cz << 10));
                        }
                        }
                    }
                }
                if (!(self[4] & 2)) {
                    self[4] = self[4] & ~4;
                }
            }
            f29 = f29 + f30;
            cnt = cnt + 1;
        }
        f29 = f29 - dt;
        *(f32 *)p29 = (f30 - f29) / f30;
        if (self[4] & 2) {
            *(f32 *)(p29 + 4) = *(f32 *)p29;
        }
        if (!(self[4] & 8)) {
            m = 0;
            if (*(u8 *)(lbl_803861E0 + 0x77) == 2) {
                if (P4() != 0) {
                    m = 1;
                }
            }
            if ((u8)m == 0) {
                for (i = cnt; i < (s32)(*(u8 *)(lbl_803861E0 + 0x70)) + 1; i++) {
                    vp = fn_800E1470(self, i);
                    gp = (f32 *)&lbl_802D28CC;
                    vp->x = vp->x + gp[0];
                    vp->y = vp->y + gp[1];
                    vp->z = vp->z + gp[2];
                }
            }
        }
    }
L0EA8:
    for (i = 0; i < (s32)p29[0x9]; i++) {
        V018 = fn_800D9AA4(self, i);
        V1B0 = V018;
        fn_800D3D44(lbl_803861D8, &V1B0);
    }
    if (*(u32 *)(lbl_803861DC + 0x1c) & 1) {
        u8 *rs = self + *(u8 *)(lbl_803861DC + 0x52);
        f32 a = fn_800E1354(lbl_803861E0 + 0xac, f31, *(f32 *)(lbl_803861E0 + 0x80));
        a = lbl_80389520 * a;
        a = a / lbl_80389524;
        *(s16 *)(rs + 2) = (s16)(s32)a;
        if (*(u8 *)(lbl_803861E0 + 0x73) != 2) {
            *(f32 *)(rs + 4) = fn_8015F068(*(s16 *)rs + *(s16 *)(rs + 2));
            *(f32 *)(rs + 8) = fn_8015EFD0(*(s16 *)rs + *(s16 *)(rs + 2));
        }
    }
    m = cnt != 0 ? cnt : 1;
    for (i = 0; i < m; i++) {
        u8 *rb = fn_800E1260(self, i);
        rb[0] = (u8)fn_800E1184(lbl_803861E0 + 0xbb, f31, *(f32 *)(lbl_803861E0 + 0x80));
        rb[1] = (u8)fn_800E1184(lbl_803861E0 + 0xbe, f31, *(f32 *)(lbl_803861E0 + 0x80));
        rb[2] = (u8)fn_800E1184(lbl_803861E0 + 0xc1, f31, *(f32 *)(lbl_803861E0 + 0x80));
        rb[3] = (u8)fn_800E1184(lbl_803861E0 + 0xb8, f31, *(f32 *)(lbl_803861E0 + 0x80));
        if (*(u32 *)(lbl_803861DC + 0x8) != 0xffffffff) {
            u8 *cg = lbl_803861DC + 0x8;
            rb[0] = (u8)((rb[0] * cg[0]) >> 8);
            rb[1] = (u8)((rb[1] * cg[1]) >> 8);
            rb[2] = (u8)((rb[2] * cg[2]) >> 8);
            rb[3] = (u8)((rb[3] * cg[3]) >> 8);
        }
    }
    {
        f32 hh = *(f32 *)(lbl_803861E0 + 0x68);
        s32 neg;
        u32 out;
        neg = (hh < lbl_803894F0) != 0;
        if (neg) {
            out = fn_800D38E4(lbl_803861D8);
        } else {
            out = *(f32 *)self > hh;
        }
        if (out != 0) {
            self[4] = self[4] & ~2;
            {
                s32 c2 = 0;
                if (*(u8 *)(lbl_803861E0 + 0x70) != 0 &&
                    *(f32 *)(lbl_803861E0 + 0x6c) != lbl_803894F0) {
                    c2 = 1;
                }
                if (c2 != 0) {
                    goto L10B4;
                }
            }
            if (*(f32 *)self >= *(f32 *)(lbl_803861E0 + 0x6c)) {
                goto L10D8;
            }
        L10B4:
            {
                u8 *sp = self + *(u8 *)(lbl_803861DC + 0x55);
                if (sp[9] != 0) {
                    goto L10E4;
                }
                if (sp[0xa] != 0) {
                    goto L10E4;
                }
            }
        L10D8:
            self[4] = self[4] & ~1;
        }
    }
L10E4:
    if (*(u8 *)(lbl_803861DC + 0x54) != 0) {
        V00C = fn_800E16E0((Vec3 *)(base + OFF8), &V1D4);
        lbl_802D2918.x = V00C.x;
        lbl_802D2918.y = V00C.y;
        lbl_802D2918.z = V00C.z;
    }
    }
    return self[4] & 1;
}
