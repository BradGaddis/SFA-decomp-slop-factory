#include "types.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

struct Vec3 { f32 x, y, z; };

struct GStruct {
    u8 pad0[0x0A];
    u16 flags;          /* 0x0A */
    u8 pad1[0x68 - 0x0C];
    f32 f68;            /* 0x68 */
    f32 f6C;            /* 0x6C */
    u8 b70;             /* 0x70 */
    u8 b71;             /* 0x71 */
};

struct PStruct {
    u8 pad0[0x53];
    u8 b53;             /* 0x53 */
    u8 pad1[0x55 - 0x54];
    u8 b55;             /* 0x55 */
    u8 pad2[0x57 - 0x56];
    u8 b57;             /* 0x57 */
};

struct DStruct {
    u8 pad0[0xE8];
    f32 fE8;            /* 0xE8 */
};

struct SStruct {
    u8 pad0[8];
    u8 *cursor;         /* 0x08 */
};

struct PbStruct {
    u8 pad0[0x30];
    f32 a;              /* 0x30 */
    f32 b;              /* 0x34 */
    f32 c;              /* 0x38 */
};

extern "C" GStruct *lbl_803861E0;
extern "C" PStruct *lbl_803861DC;
extern "C" DStruct *lbl_803861D8;
extern "C" SStruct *lbl_80386AF0;
extern "C" PbStruct lbl_802FA0B0;
extern "C" u32 lbl_803861C4;
extern "C" u8 *lbl_803861E4;
extern "C" f32 lbl_803861C0;
extern "C" f32 lbl_803894F0;
extern "C" f32 lbl_803894F4;
extern "C" f32 lbl_8038952C;
extern "C" f32 lbl_8025AD58[];
extern "C" f32 lbl_8025ADAC[];

extern "C" Vec3 fn_800DF928(u8 *a, s32 idx, f32 scale);
extern "C" Vec3 fn_800D9878(u8 *a, s32 idx);
extern "C" void fn_800DA6DC(u8 *a, Vec3 *in);
extern "C" void fn_8015D8DC(f32 x, f32 y, f32 z);
extern "C" void fn_800D7534();
extern "C" void fn_8018898C(PbStruct *pb, u32 n);
extern "C" Vec3 fn_800DC318(u8 *a, s32 idx);

#define EMIT_BYTE(b) do { u8 *_p_ = lbl_80386AF0->cursor; lbl_80386AF0->cursor = _p_ + 1; *_p_ = (u8) (b); } while (0)
#define EMIT_HALF(h) do { u8 *_p_ = lbl_80386AF0->cursor; lbl_80386AF0->cursor = _p_ + 2; *(u16 *) _p_ = (u16) (h); } while (0)
#define EMIT_WORD(w) do { u8 *_p_ = lbl_80386AF0->cursor; lbl_80386AF0->cursor = _p_ + 4; *(u32 *) _p_ = (u32) (w); } while (0)
#define EMIT_FLOAT(f) do { f32 _f_ = (f); EMIT_WORD(*(u32 *) &_f_); } while (0)

#define HAVE() (lbl_803861E0->b70 != 0 && lbl_803861E0->f6C != lbl_803894F0)

static inline void adjust_color(u32 *word, f32 cf) {
    u8 *c = (u8 *) word;
    c[3] = (u8) ((f32) c[3] * cf);
    if ((u32) (lbl_803861C4 + 0x10000) != 0xFFFF) {
        c[0] = (u8) ((c[0] * ((u8 *) &lbl_803861C4)[0]) >> 8);
        c[1] = (u8) ((c[1] * ((u8 *) &lbl_803861C4)[1]) >> 8);
        c[2] = (u8) ((c[2] * ((u8 *) &lbl_803861C4)[2]) >> 8);
        c[3] = (u8) ((c[3] * ((u8 *) &lbl_803861C4)[3]) >> 8);
    }
}

static inline u32 *color_ptr(u8 *a, s32 i) {
    PStruct *p = lbl_803861DC;
    GStruct *g = lbl_803861E0;
    if (HAVE()) {
        s32 divisor = g->b70 + 1;
        s32 idx = (i + a[lbl_803861DC->b55 + 8]) % divisor;
        if (divisor <= 2) {
            return (u32 *) (a + (p->b57 + idx * 4));
        }
        u8 *chain = lbl_803861E4;
        if (idx >= 11) {
            u32 q = (u32) idx / 11u;
            for (u32 j = q; j != 0; j--) {
                chain = *(u8 **) chain;
            }
            idx += (s32) q * -11;
        }
        return (u32 *) (chain + idx * 4 + 0x9E);
    }
    return (u32 *) (a + p->b57);
}

extern "C" void fn_800DEEF0(u8 *A, f32 farg0, f32 farg1, f32 farg2) {
    GStruct *g = lbl_803861E0;

    if (g->b71 == 4) {
        f32 z = g->f68;
        f32 scale = lbl_803894F0;
        if ((z > lbl_803894F0) == 0) {
            scale = lbl_803894F0;
        } else {
            f32 x = *(f32 *) A;
            scale = (x >= z) ? lbl_803894F4 : x / z;
        }
        s32 count = ((g->b70 != 0 && g->f6C != lbl_803894F0) ? (s32) A[lbl_803861DC->b55 + 9] : 0) + 1;
        f32 step = (g->flags & 0x200) ? lbl_803894F4 / (f32) count : lbl_803894F0;
        f32 fader_total = lbl_803894F4;
        f32 zero = lbl_803894F0;
        f32 f31 = lbl_8038952C;
        s32 i;
        for (i = 0; i < count; i++) {
            Vec3 t = fn_800DF928(A, i, scale);
            f32 src = (lbl_803861DC->b53 != 0) ? *(f32 *) (A + lbl_803861DC->b53) : lbl_803861D8->fE8;
            f32 k = f31 * src;
            t.x = (f32) ((f64) t.x * (f64) k);
            t.y = (f32) ((f64) t.y * (f64) k);
            t.z = (f32) ((f64) t.z * (f64) k);
            Vec3 q = fn_800D9878(A, 0);
            fn_800DA6DC(A, &q);
            lbl_802FA0B0.a = q.x;
            lbl_802FA0B0.b = q.y;
            lbl_802FA0B0.c = q.z;
            fn_8015D8DC(t.x, t.y, t.z);
            fn_800D7534();
            fn_8018898C(&lbl_802FA0B0, 0);
            u32 color = *color_ptr(A, i);
            adjust_color(&color, lbl_803861C0 * fader_total);
            u32 cc = color;
            EMIT_BYTE(0xB0);
            EMIT_HALF(0x15);
            {
                f32 *pa = lbl_8025AD58;
                f32 *pb = lbl_8025ADAC;
                for (s32 j = 0; j < 0x15; j++) {
                    EMIT_FLOAT(*pa++);
                    EMIT_FLOAT(*pb++);
                    EMIT_FLOAT(zero);
                    EMIT_WORD(cc);
                }
            }
            fader_total -= step;
        }
        return;
    }

    if (g->f6C != lbl_803894F0) {
        s32 n;
        if (g->b70 == 0) {
            n = 2;
        } else if (A[4] & 4) {
            n = (s32) A[lbl_803861DC->b55 + 9] + 2;
        } else {
            n = (s32) A[lbl_803861DC->b55 + 9] + 1;
        }
        if (n > 1) {
            f32 f27 = lbl_803894F4;
            f32 f26 = (g->flags & 0x200) ? f27 / (f32) (n - 1) : lbl_803894F0;
            s32 i;
            EMIT_BYTE(0xB0);
            EMIT_HALF(n);
            for (i = 0; i < n; i++) {
                Vec3 o = fn_800DC318(A, i);
                EMIT_FLOAT(o.x);
                EMIT_FLOAT(o.y);
                EMIT_FLOAT(o.z);
                u32 color = *color_ptr(A, i);
                adjust_color(&color, lbl_803861C0 * f27);
                f27 -= f26;
                EMIT_WORD(*(u32 *) &color);
            }
            return;
        }
        return;
    }

    EMIT_BYTE(0xB8);
    EMIT_HALF(1);
    Vec3 o = fn_800D9878(A, 0);
    EMIT_FLOAT(o.x);
    EMIT_FLOAT(o.y);
    EMIT_FLOAT(o.z);
    u32 color = *color_ptr(A, 0);
    adjust_color(&color, lbl_803861C0);
    EMIT_WORD(*(u32 *) &color);
}
