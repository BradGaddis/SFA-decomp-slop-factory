#include "types.h"

typedef struct {
    f32 x, y, z;
    u32 w0, w1, w2, w3;
    f32 s;
    f32 m, n;
    u32 p, q;
} Part;

typedef struct { Part p[4];  } Elem;
typedef struct { Part p[10]; } Cell;
typedef struct { u32 pad[12]; f32 x, y, z, w; } Out;
typedef struct { s32 count; void *ptr; } Rec;

typedef struct {
    f32 f00, f04, f08, f0C, f10, f14, f18, f1C;
    f32 f20, f24, f28, f2C, f30, f34, f38, f3C;
    f32 f40, f44, f48, f4C, f50, f54, f58, f5C;
    f32 f60, f64, f68, f6C, f70, f74, f78, f7C;
    f32 f80, f84, f88, f8C, f90, f94, f98;
} G;

typedef struct {
    f32 f0, f4, f8, fC, f10, f14;
    u8 pad1[0x434 - 0x18];
    s32 f434;
    u8 pad2[0x490 - 0x438];
} Ctx;

typedef struct {
    u8 pad0[0x260];
    Ctx ctx;
    Cell cells[4][4];
    Part tmpl[4];
    f32 g0[6][6];
    s8 flags[6][6];
    Rec recs[0x80];
} State;

extern State lbl_802BD1D0;
extern s32 lbl_8022BAD0[];
extern G *lbl_80385190;
extern const f32 lbl_803880F0;
extern const f32 lbl_80388108;
extern const f32 lbl_8038810C;
extern const f32 lbl_80388110;
extern const f32 lbl_80388124;
extern const f32 lbl_8038812C;
extern const f32 lbl_8038813C;
extern const f32 lbl_80388140;
extern const f32 lbl_80388148;
extern const f32 lbl_8038814C;
extern const f64 lbl_80388100;
extern const f64 lbl_80388118;

void fn_80015A30(void *out, s32 farg0, s32 farg1);
void fn_8015D214(void *out);
void fn_80172958(void *list, s32 n, s32 arg, u32 tag);
void fn_801775E4(void);
void fn_80177604(void);

extern f32 __fabsf(f32);
extern f64 __frsqrte(f64);
extern f32 __fres(f32);

#define COPYW(D, S, OFF) (*(u32 *)((u8 *)(D) + (OFF)) = *(u32 *)((u8 *)(S) + (OFF)))
#define COPYF(D, S, OFF) (*(f32 *)((u8 *)(D) + (OFF)) = *(f32 *)((u8 *)(S) + (OFF)))

void fn_80075ACC(f32 farg0, f32 farg1) {
    s32 bound;
    Elem arr[0x80];
    Out out __attribute__((aligned(16)));

    State *st = &lbl_802BD1D0;
    Ctx *ctx = &st->ctx;

    f32 rsq;
    f32 inv;
    f32 s2;
    f32 q;
    f32 lim;
    f32 hh;
    s32 x0, x1, y0, y1;
    s32 i, j;
    s32 i19;

    if (farg0 <= lbl_80388108 || farg0 > lbl_80388148) {
        farg0 = lbl_80388148;
    }

    {
        f32 p6 = farg0 * ctx->f8;
        f32 p3 = lbl_8038810C * ctx->f0 + lbl_80385190->f00;
        f32 p5 = farg0 * ctx->fC;
        f32 p0 = lbl_8038810C * ctx->f4 + lbl_80385190->f08;
        s32 h0 = (s32) (lbl_8038812C * p6);
        s32 h1 = (s32) (lbl_8038812C * p5);
        s32 v0 = (s32) (ctx->f8 * p3 + lbl_80388124);
        s32 v1 = (s32) (ctx->fC * p0 + lbl_80388124);
        f32 e;
        s32 x1v = v0 - 999999;
        s32 y1v = v1 - 999999;

        fn_80015A30(&out, v1, v0);
        e = ctx->f10 * __fres(farg0);
        i19 = 0;
        fn_8015D214(&out);
        bound = y1v + h1;
        rsq = farg0 * farg0;
        y0 = y1v - h1;
        inv = farg1 - e;
        x0 = x1v - h0;
        x1 = x1v + h0;
    }

    for (j = y0; j <= bound; j++) {
        for (i = x0; i <= x1; i++) {
            f32 ax = ctx->f0 * (f32) i;
            f32 ay = ctx->f4 * (f32) j;
            f32 dz = ctx->f14 - lbl_80385190->f54;
            f32 dx = ax - (*lbl_80385190).f50;
            f32 dy = ay - lbl_80385190->f58;
            f32 d2 = (dy * dy) + ((dx * dx) + (dz * dz));
            f32 v;

            if (d2 <= rsq) {
                f32 z = (dy * lbl_80385190->f4C) + ((dx * lbl_80385190->f44) + (dz * lbl_80385190->f48));
                f32 xd = (dy * lbl_80385190->f34) + ((dx * lbl_80385190->f2C) + (dz * lbl_80385190->f30));
                f32 yd = (dy * lbl_80385190->f40) + ((dx * lbl_80385190->f38) + (dz * lbl_80385190->f3C));
                if (!(z > ctx->f10)) {
                    lim = -z * lbl_80385190->f94;
                    hh = __fabsf(xd);
                    if ((f64) lbl_80385190->f98 * (f64) hh <= (f64) (ctx->f10 + lim)) {
                        hh = __fabsf(yd);
                        if ((f64) lbl_80385190->f98 * (f64) hh <= (f64) ((lbl_80385190->f20 * lim) + ctx->f10)) {
                            v = lbl_80388108;
                            if (!(z >= lbl_80388108)) {
                                f64 r = (d2 == lbl_80388108) ? lbl_80388100 : (f64) d2 * __frsqrte(d2);
                                v = (f32) (__fres(farg0) * r);
                            }
                        } else {
                            v = lbl_803880F0;
                        }
                    } else {
                        v = lbl_803880F0;
                    }
                } else {
                    v = lbl_803880F0;
                }
            } else {
                v = lbl_803880F0;
            }

            if (v <= lbl_80388108 && v > inv) {
                f32 v2 = lbl_80388108;
                if (v < lbl_80388108) {
                    v2 = lbl_80388108;
                } else {
                    f32 zz = lbl_80388110 - v;
                    zz = lbl_8038813C * zz;
                    if (zz > lbl_80388110) {
                        zz = lbl_80388110;
                    }
                    if (zz < lbl_80388108) {
                        zz = lbl_80388108;
                    }
                    v2 = zz;
                }
                {
                    Part *d = &arr[i19].p[0];
                    Rec *rc = &st->recs[i19];

                    COPYW(d, st->tmpl, 0x00); COPYW(d, st->tmpl, 0x04); COPYW(d, st->tmpl, 0x08);
                    COPYW(d, st->tmpl, 0x0C); COPYW(d, st->tmpl, 0x10); COPYW(d, st->tmpl, 0x14);
                    COPYW(d, st->tmpl, 0x18); COPYW(d, st->tmpl, 0x1C);
                    COPYF(d, st->tmpl, 0x20); COPYF(d, st->tmpl, 0x24);
                    COPYW(d, st->tmpl, 0x28); COPYW(d, st->tmpl, 0x2C);
                    rc->count = 4;
                    d[0].x += ax;
                    d[0].y += ctx->f14;
                    d[0].z += ay;
                    d[0].s = v2;

                    COPYW(d, st->tmpl, 0x30); COPYW(d, st->tmpl, 0x34); COPYW(d, st->tmpl, 0x38);
                    COPYW(d, st->tmpl, 0x3C); COPYW(d, st->tmpl, 0x40); COPYW(d, st->tmpl, 0x44);
                    COPYW(d, st->tmpl, 0x48); COPYW(d, st->tmpl, 0x4C);
                    COPYF(d, st->tmpl, 0x50); COPYF(d, st->tmpl, 0x54);
                    COPYW(d, st->tmpl, 0x58); COPYW(d, st->tmpl, 0x5C);
                    rc->ptr = d;
                    d[1].x += ax;
                    d[1].y += ctx->f14;
                    d[1].z += ay;
                    d[1].s = v2;

                    COPYW(d, st->tmpl, 0x60); COPYW(d, st->tmpl, 0x64); COPYW(d, st->tmpl, 0x68);
                    COPYW(d, st->tmpl, 0x6C); COPYW(d, st->tmpl, 0x70); COPYW(d, st->tmpl, 0x74);
                    COPYW(d, st->tmpl, 0x78); COPYW(d, st->tmpl, 0x7C);
                    COPYF(d, st->tmpl, 0x80); COPYF(d, st->tmpl, 0x84);
                    COPYW(d, st->tmpl, 0x88); COPYW(d, st->tmpl, 0x8C);
                    d[2].x += ax;
                    d[2].y += ctx->f14;
                    d[2].z += ay;
                    d[2].s = v2;

                    COPYW(d, st->tmpl, 0x90); COPYW(d, st->tmpl, 0x94); COPYW(d, st->tmpl, 0x98);
                    COPYW(d, st->tmpl, 0x9C); COPYW(d, st->tmpl, 0xA0); COPYW(d, st->tmpl, 0xA4);
                    COPYW(d, st->tmpl, 0xA8); COPYW(d, st->tmpl, 0xAC);
                    COPYF(d, st->tmpl, 0xB0); COPYF(d, st->tmpl, 0xB4);
                    COPYW(d, st->tmpl, 0xB8); COPYW(d, st->tmpl, 0xBC);
                    d[3].x += ax;
                    d[3].y += ctx->f14;
                    d[3].z += ay;
                    d[3].s = v2;

                    i19++;
                    if (i19 >= 0x80) {
                        fn_80172958(st->recs, i19, ctx->f434, 0x01011954);
                        i19 = 0;
                    }
                }
            }
        }
    }

    if (i19 > 0) {
        fn_80172958(st->recs, i19, ctx->f434, 0x01011954);
    }
    fn_80177604();
    fn_801775E4();

    if (farg1 <= lbl_80388108) {
        return;
    }
    {
        s32 c3, c12;
        s2 = farg0 * farg1;
        q = lbl_8038812C * (lbl_8038814C * ctx->f10) * lbl_80388140;
        for (j = y0; j <= bound; j++) {
            for (i = x0; i <= x1; i++) {
                for (c3 = 0; c3 < 5; c3++) {
                    Cell *row = &st->cells[c3 & 3][0];
                    f32 fy = (f32) (j + (c3 >> 2));
                    for (c12 = 0; c12 < 6; c12++) {
                        Cell *cl = &row[c12 & 3];
                        f32 fx = (f32) (i + (c12 >> 2));
                        f32 dz = ctx->f14 - lbl_80385190->f54;
                        f32 dx = (ctx->f0 * fx + *(f32 *)((u8 *) cl + 0x0)) - lbl_80385190->f50;
                        f32 dy = (ctx->f4 * fy + *(f32 *)((u8 *) cl + 0x8)) - lbl_80385190->f58;
                        f32 d2 = (dy * dy) + ((dx * dx) + (dz * dz));
                        s32 hit;
                        f32 val;

                        if (d2 <= s2 * s2) {
                            f32 Z = (dy * lbl_80385190->f4C) + ((dx * lbl_80385190->f44) + (dz * lbl_80385190->f48));
                            f32 X = (dy * lbl_80385190->f34) + ((dx * lbl_80385190->f2C) + (dz * lbl_80385190->f30));
                            f32 Y = (dy * lbl_80385190->f40) + ((dx * lbl_80385190->f38) + (dz * lbl_80385190->f3C));
                            f64 r = (d2 == lbl_80388108) ? lbl_80388100 : (f64) d2 * __frsqrte(d2);
                            f32 v = (f32) (__fres(s2) * r);

                            if (Z <= q) {
                                f32 lim = -Z * lbl_80385190->f94;
                                if ((f64) lbl_80385190->f98 * (f64) __fabsf(X) <= (f64) (q + lim)) {
                                    if ((f64) lbl_80385190->f98 * (f64) __fabsf(Y) <= (f64) ((lbl_80385190->f20 * lim) + q)) {
                                        if (Z >= lbl_80388108) {
                                            hit = 1;
                                        } else {
                                            hit = 1;
                                        }
                                    } else {
                                        hit = 0;
                                    }
                                } else {
                                    hit = 0;
                                }
                            } else {
                                hit = 0;
                            }

                            val = lbl_80388108;
                            if (v >= lbl_80388108) {
                                val = lbl_80388110 - v;
                                val = lbl_8038813C * val;
                                if (val > lbl_80388110) {
                                    val = lbl_80388110;
                                }
                                if (val < lbl_80388108) {
                                    val = lbl_80388108;
                                }
                            }
                        } else {
                            hit = 0;
                            val = lbl_80388108;
                        }
                        st->flags[c3][c12] = hit;
                        st->g0[c3][c12] = val;
                    }
                }

                out.x = ctx->f0 * (f32) i;
                out.y = lbl_80388108;
                out.z = ctx->f4 * (f32) j;
                fn_8015D214(&out);
                {
                    s32 n = 0;
                    s32 r, c2, m;
                    for (r = 0; r < 4; r++) {
                        for (c2 = 0; c2 < 4; c2++) {
                            if (st->flags[r][c2] != 0) {
                                f32 v0 = st->g0[r][c2];
                                Cell *cp = &st->cells[r][c2];
                                cp->p[0].s = v0;
                                {
                                    f32 *gp = &st->g0[0][0];
                                    for (m = 0; m < 3; m++) {
                                        s32 *tb = &lbl_8022BAD0[2 + m * 6];
                                        cp->p[1 + m * 3 + 0].s = lbl_8038810C * (v0 + gp[(r + tb[1] + 1) * 6 + (c2 + tb[0] + 1)]);
                                        cp->p[1 + m * 3 + 1].s = lbl_8038810C * (v0 + gp[(r + tb[3] + 1) * 6 + (c2 + tb[2] + 1)]);
                                        cp->p[1 + m * 3 + 2].s = lbl_8038810C * (v0 + gp[(r + tb[5] + 1) * 6 + (c2 + tb[4] + 1)]);
                                    }
                                }
                                st->recs[n].count = 10;
                                st->recs[n].ptr = cp;
                                n++;
                            }
                        }
                    }
                    if (n > 0) {
                        fn_80172958(st->recs, n, ctx->f434, 0x01019854);
                    }
                }
            }
        }
        fn_80177604();
        fn_801775E4();
    }
}
