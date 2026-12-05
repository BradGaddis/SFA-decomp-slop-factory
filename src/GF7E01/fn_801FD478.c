#include "types.h"

#define __HI(x) (*(s32 *)&(x))
#define __LO(x) (*(s32 *)((u8 *)&(x) + 4))
#define EXTRACT_WORDS(hi, lo, d) { hi = __HI(d); lo = __LO(d); }
#define GET_HIGH_WORD(hi, d) { hi = __HI(d); }
#define SET_HIGH_WORD(d, hi) { __HI(d) = (hi); }
#define SET_LOW_WORD(d, lo) { __LO(d) = (lo); }

extern const f64 lbl_8021CBE0[];
extern const f64 lbl_8038B478;
extern const f64 lbl_8038B480;
extern const f64 lbl_8038B488;
extern const f64 lbl_8038B490;
extern const f64 lbl_8038B390;
extern const f64 lbl_8038B398;
extern const f64 lbl_8038B430;
extern const f64 lbl_8038B440;
__declspec(section ".data") extern f32 lbl_80385AA8;
extern s32 lbl_80386BE0;

extern f64 fn_801FFFF0(f64);
extern f64 fn_801FF870(s32, f64);
extern f64 __fabs(f64);

f64 fn_801FD478(f64 x, f64 y)
{
    f64 z, ax, z_h, z_l, p_h, p_l;
    f64 y1, t1, t2, r, s, t, u, v, w;
    s32 i, j, k, yisint, n;
    s32 hx, hy, ix, iy;
    u32 lx, ly;
    const f64 *bp;

    bp = lbl_8021CBE0;

    EXTRACT_WORDS(hx, lx, x);
    EXTRACT_WORDS(hy, ly, y);
    ix = hx & 0x7fffffff;
    iy = hy & 0x7fffffff;

    if ((iy | ly) == 0) return (1.0);
    if (ix > 0x7ff00000 || ((ix == 0x7ff00000) && (lx != 0)) ||
        iy > 0x7ff00000 || ((iy == 0x7ff00000) && (ly != 0)))
        return x + y;

    yisint = 0;
    if (hx < 0) {
        if (iy >= 0x43400000) yisint = 2;
        else if (iy >= 0x3ff00000) {
            k = (iy >> 20) - 0x3ff;
            if (k > 20) {
                j = ly >> (52 - k);
                if (((u32)j << (52 - k)) == ly) yisint = 2 - (j & 1);
            } else if (ly == 0) {
                j = iy >> (20 - k);
                if ((j << (20 - k)) == iy) yisint = 2 - (j & 1);
            }
        }
    }

    if (ly == 0) {
        if (iy == 0x7ff00000) {
            if (((ix - 0x3ff00000) | lx) == 0) return y - y;
            else if (ix >= 0x3ff00000) return (hy >= 0) ? y : (0.0);
            else return (hy < 0) ? -y : (0.0);
        }
        if (iy == 0x3ff00000) {
            if (hy < 0) return (1.0) / x; else return x;
        }
        if (hy == 0x40000000) return x * x;
        if (hy == 0x3fe00000) {
            if (hx >= 0) return fn_801FFFF0(x);
        }
    }

    ax = __fabs(x);
    if (lx == 0) {
        if (ix == 0x7ff00000 || ix == 0 || ix == 0x3ff00000) {
            z = ax;
            if (hy < 0) z = (1.0) / z;
            if (hx < 0) {
                if (((ix - 0x3ff00000) | yisint) == 0) {
                    z = (z - z) / (z - z);
                } else if (yisint == 1)
                    z = -z;
            }
            return z;
        }
    }

    n = (hx >> 31) + 1;
    if ((n | yisint) == 0) {
        lbl_80386BE0 = 0x21;
        return lbl_80385AA8;
    }

    if (iy > 0x41e00000) {
        if (iy > 0x43f00000) {
            if (ix <= 0x3fefffff) return (hy < 0) ? lbl_8038B398 : lbl_8038B390;
            if (ix >= 0x3ff00000) return (hy > 0) ? lbl_8038B398 : lbl_8038B390;
        }
        if (ix < 0x3fefffff) return (hy < 0) ? lbl_8038B398 : lbl_8038B390;
        if (ix > 0x3ff00000) return (hy > 0) ? lbl_8038B398 : lbl_8038B390;
        t = x - (1.0);
        w = (t * t) * ((0.5) - t * ((3.3333333333333331e-01) - t * (0.25)));
        u = (1.44269502162933349609e+00) * t;
        v = t * (1.92596299112661746887e-08) - w * (1.44269504088896338700e+00);
        t1 = u + v;
        SET_LOW_WORD(t1, 0);
        t2 = v - (t1 - u);
    } else {
        f64 ss, s2, s_h, s_l, t_h, t_l;
        const f64 *dp_h;
        const f64 *dp_l;

        dp_h = bp + 2;
        dp_l = bp + 4;

        n = 0;
        if (ix < 0x00100000) {
            ax *= (9007199254740992.0);
            n -= 53;
            GET_HIGH_WORD(ix, ax);
        }
        n += (ix >> 20) - 0x3ff;
        j = ix & 0x000fffff;
        ix = j | 0x3ff00000;
        if (j <= 0x3988E) k = 0;
        else if (j < 0xBB67A) k = 1;
        else { k = 0; n += 1; ix -= 0x00100000; }
        SET_HIGH_WORD(ax, ix);

        u = ax - bp[k];
        v = (1.0) / (ax + bp[k]);
        ss = u * v;
        s_h = ss;
        SET_LOW_WORD(s_h, 0);
        t_h = (0.0);
        SET_HIGH_WORD(t_h, ((ix >> 1) | 0x20000000) + 0x00080000 + (k << 18));
        t_l = ax - (t_h - bp[k]);
        s_l = v * ((u - s_h * t_h) - s_h * t_l);
        s2 = ss * ss;
        t = ss * ss * ss * ss;
        r = t * ((5.99999999999994648725e-01) + s2 * ((4.28571428578550184252e-01) + s2 * ((3.33333329818377432918e-01) +
            s2 * ((2.72728123808534006489e-01) + s2 * ((2.30660745775561754067e-01) + s2 * (2.06975017800338417784e-01))))));
        r += s_l * (s_h + ss);
        s2 = s_h * s_h;
        t_h = 3 + s2 + r;
        SET_LOW_WORD(t_h, 0);
        t_l = r - ((t_h - 3) - s2);
        u = s_h * t_h;
        v = s_l * t_h + t_l * ss;
        p_h = u + v;
        SET_LOW_WORD(p_h, 0);
        p_l = v - (p_h - u);
        z_h = (9.61796700954437255859e-01) * p_h;
        z_l = (-7.02846165095275826516e-09) * p_h + p_l * (9.61796693925975554329e-01) + dp_l[k];
        t = n;
        t1 = (((z_h + z_l) + dp_h[k]) + t);
        SET_LOW_WORD(t1, 0);
        t2 = z_l - (((t1 - t) - dp_h[k]) - z_h);
    }

    s = (1.0);
    if ((n | (yisint - 1)) == 0) s = -(1.0);

    y1 = y;
    SET_LOW_WORD(y1, 0);
    p_l = (y - y1) * t1 + y * t2;
    p_h = y1 * t1;
    z = p_l + p_h;
    EXTRACT_WORDS(j, i, z);
    if (j >= 0x40900000) {
        if (((j - 0x40900000) | i) != 0) return s * lbl_8038B430 * lbl_8038B430;
        else {
            if (p_l + (8.0085662595372944372e-0017) > z - p_h) return s * lbl_8038B430 * lbl_8038B430;
        }
    } else if ((j & 0x7fffffff) >= 0x4090cc00) {
        if (((j - 0xc090cc00) | i) != 0) return s * lbl_8038B440 * lbl_8038B440;
        else {
            if (p_l <= z - p_h) return s * lbl_8038B440 * lbl_8038B440;
        }
    }

    i = j & 0x7fffffff;
    k = (i >> 20) - 0x3ff;
    n = 0;
    if (i > 0x3fe00000) {
        n = j + (0x00100000 >> (k + 1));
        k = ((n & 0x7fffffff) >> 20) - 0x3ff;
        t = (0.0);
        SET_HIGH_WORD(t, n & ~(0x000fffff >> k));
        n = ((n & 0x000fffff) | 0x00100000) >> (20 - k);
        if (j < 0) n = -n;
        p_h -= t;
    }
    t = p_l + p_h;
    SET_LOW_WORD(t, 0);
    u = t * (6.93147182464599609375e-01);
    v = (p_l - (t - p_h)) * (6.93147180559945286227e-01) + t * (-1.90465429995776804525e-09);
    z = u + v;
    w = v - (z - u);
    t = z * z;
    t1 = z - t * ((1.66666666666666019037e-01) + t * ((-2.77777777770155933842e-03) + t * ((6.61375632143793436117e-05) +
         t * ((-1.65339022054652515390e-06) + t * (4.13813679705723846039e-08)))));
    r = (z * t1) / (t1 - (2.0)) - (w + z * w);
    z = (1.0) - (r - z);
    GET_HIGH_WORD(j, z);
    j += (s32)((u32)n << 20);
    if ((j >> 20) <= 0) z = fn_801FF870(n, z);
    else SET_HIGH_WORD(z, j);
    return s * z;
}
