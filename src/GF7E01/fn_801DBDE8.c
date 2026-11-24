typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef double f64;

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef struct {
    s64 a;
    s64 b;
} U2;

typedef struct {
    s32 f00;
    s32 f04;
    s32 f08;
    s32 f0C;
    s32 f10;
    s32 f14;
    s32 arr[60];
    U2 v0;
    U2 v1;
    U2 v2;
    s64 k138;
    s64 k140;
    s64 k148;
    s64 k150;
    s64 k158;
    s64 k160;
    s64 k168;
    s64 k170;
    s64 lastTime;
    s64 accum;
    s64 mx;
    s32 c190;
    s32 c194;
    s32 c198;
    s32 c19c;
    s32 c1a0;
    s32 c1a4;
    s32 c1a8;
    s32 c1ac;
    s32 c1b0;
    s32 c1b4;
    s32 c1b8;
} S;

extern void *memset(void *, int, u32);
extern s64 __div2i(s64, s64);

extern u8 lbl_8021A8D4[0x40];
extern s32 lbl_8036C1A8[0x10];
extern u8 lbl_8037EEF0[0x40];

extern s32 fn_801DF5FC(s32, s32, s32);
extern s32 fn_801F7320(void *, const void *, ...);
extern s32 fn_801FA8E4(s32, void *, s32, s32);

void fn_801DBDE8(S *th, U2 *in, U2 *a2, U2 *out) {
    s64 t;
    s64 d;
    s64 q;
    s64 mean;
    s64 half;
    s64 av;
    s32 sum;
    s32 n;
    s32 i;
    s32 *g = (s32 *)&lbl_8037EEF0;

    if (a2->b == 1 || th->f00 == 0) {
        *out = *in;
        return;
    }

    in->a = MIN(th->mx, in->a);

    if (th->f04 == 1) {
        th->f08 = 0;
    } else if (th->f08 == 0) {
        if (th->mx < in->a) {
            th->f08 = 1;
            if (th->lastTime == -1)
                q = in->b * th->k158 / th->k160;
            else
                q = in->b * th->k168 / th->k170;
            th->lastTime = a2->a;
            th->accum = in->a + q;
            memset(th->arr, 0, 0xF0);
            th->f14 = 0;
            th->c19c++;
        } else if (th->f0C == 0) {
            th->f08 = 1;
        }
    }

    th->mx = MIN(th->mx, in->a);

    if (th->lastTime == -1) {
        t = 0;
    } else {
        d = th->lastTime - a2->a;
        q = in->b * d / a2->b;
        t = th->accum + q;
    }

    if (th->f08 == 0) {
        if (th->mx < t) {
            if (th->f0C != 0) {
                th->lastTime = a2->a;
                th->accum = th->mx;
            } else {
                th->lastTime = a2->a;
                th->accum = th->v2.a;
            }
            th->c190++;
        }
    } else if (th->f0C == 1) {
        d = in->a - t;
        av = (0 < d) ? -d : d;
        if (av > (in->b * th->k148 / th->k150)) {
            th->lastTime = a2->a;
            th->accum = in->a;
            memset(th->arr, 0, 0xF0);
            th->f14 = 0;
            th->c19c++;
            th->c1a0++;
        } else {
            th->arr[th->f14++ % th->f10] = (s32)d;
            n = th->f10;
            sum = 0;
            for (i = 0; i < n; i++) {
                sum += th->arr[i];
            }
            mean = sum / n;
            th->c1a4 = (s32)mean;
            th->c1a8 = (s32)mean;
            q = in->b * th->k138 / th->k140;
            av = (0 < mean) ? -mean : mean;
            if (av > q) {
                s64 x;
                if (mean > q) {
                    x = mean * 2 / q - 1;
                    th->c194 += (s32)x;
                } else {
                    s64 nx;
                    x = mean * 2 / q + 1;
                    nx = -x;
                    th->c198 += (s32)nx;
                }
                half = x * q / 2;
                th->lastTime = a2->a;
                th->accum = t + half;
                for (i = 0; i < th->f10; i++) {
                    th->arr[i] -= (s32)half;
                }
                n = th->f10;
                sum = 0;
                for (i = 0; i < n; i++) {
                    sum += th->arr[i];
                }
                th->c1a8 = sum / n;
            }
        }
    }

tail:
    if (th->lastTime == -1) {
        t = 0;
    } else {
        d = th->lastTime - a2->a;
        q = in->b * d / a2->b;
        t = th->accum + q;
    }
    out->a = t;
    out->b = in->b;
    if (out->a < th->v2.a) {
        *out = th->v2;
    }
    th->v0 = *in;
    th->v1 = *a2;
    th->v2 = *out;
    {
        s64 dd = in->a - out->a;
        if (th->f08 == 0) {
            th->c1ac = MAX(th->c1ac, (s32)dd);
            th->c1b0 = MIN(th->c1b0, (s32)dd);
        } else {
            th->c1b4 = MAX(th->c1b4, (s32)dd);
            th->c1b8 = MIN(th->c1b8, (s32)dd);
        }
    }
    ((u32 *)g)[4] = (u32)th;
    if (((u32 *)g)[1] != 0) {
        char buf[0xfc];
        s64 v0a = th->v0.a;
        s64 v2a = th->v2.a;
        s64 mxa = th->mx;
        s32 qlo;
        s32 t0;
        s32 r;
        t0 = fn_801DF5FC(1000, (s32)th->v1.a, (s32)th->v1.b);
        qlo = (s32)(th->v1.a / th->v1.b);
        r = fn_801F7320(buf, &lbl_8021A8D4, th, qlo, t0,
                        (s32)(th->v1.a >> 32), (s32)th->v1.a, (s32)th->v1.a & 0x7fffffff,
                        (s32)mxa, (s32)v0a, (s32)v2a,
                        (s32)(v0a - v2a), (s32)(mxa - v2a),
                        th->c1ac, th->c1b0, th->c1b4, th->c1b8, th->f04, th->f08,
                        th->c19c, th->c1a0, th->c190, th->c194, th->c198, th->c1a4,
                        th->c1a8, lbl_8036C1A8[0]);
        fn_801FA8E4(g[3], buf, 0, 0);
        g[3] = g[3] + r;
        if ((u32)g[3] >= (u32)g[1] + ((u32)g[0] - 0x400)) {
            g[3] = g[2];
        }
    }
}
