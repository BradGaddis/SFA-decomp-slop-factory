typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed char s8;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

typedef struct {
    f32 x, y, z;
} Vec;

typedef struct {
    u8 pad[0x30];
    Vec v;
} Sub;

typedef struct {
    u8 pad00[0x40];
    Sub sub;        /* 0x40 */
    u8 pad7c[0x100 - 0x7c];
    u16 flags;      /* 0x100 */
    u8 pad102[0x110 - 0x102];
    Vec b;          /* 0x110 */
    f32 f11c;       /* 0x11c */
    u8 pad120[0x1c4 - 0x120];
    s16 idx;        /* 0x1c4 */
    s8 count;       /* 0x1c6 */
    u8 counter;     /* 0x1c7 */
    f32 f1c8;       /* 0x1c8 */
    f32 f1cc;       /* 0x1cc */
    f32 f1d0;       /* 0x1d0 */
} Self;

typedef struct {
    s16 f0, f2;
    u8 pad[0x24];
} Rec;              /* stride 0x28 */

extern Rec lbl_802A3050[];
extern const f64 lbl_8038A828;
extern const f32 lbl_8038A830;
extern const f32 lbl_8038A834;
extern const f32 lbl_8038A7F4;
extern const f32 lbl_8038A80C;

extern void fn_8001DA20(s32, Vec *);
extern f32 fn_8015ECE4(Vec *);
extern void fn_8015E904(Vec *, Vec *);
extern f32 fn_8015ECBC(Vec *, Vec *);
extern void *fn_8011497C(void);
extern void fn_8015D214(Sub *);
extern void fn_8015EAE8(Vec *, void *);
extern void fn_80030E34(Vec *, Vec *, void *, Vec *, f32);
extern void fn_80115770(Vec *, void *, f32);
extern f32 fn_800284DC(Self *, Vec *, Vec *, s32);
extern void fn_800CF3D0(Self *, s32, Sub *, void *, f32, s32);

s32 fn_80122848(Self *self, void *arg1, f32 t) {
    Vec v __attribute__((aligned(16)));
    Vec v2 __attribute__((aligned(16)));
    Vec p __attribute__((aligned(16)));
    f32 f30;

    fn_8001DA20(0, &v2);
    v.x = v2.x - self->sub.v.x;
    v.y = v2.y - self->sub.v.y;
    v.z = v2.z - self->sub.v.z;
    f30 = fn_8015ECE4(&v);
    fn_8015E904(&v, &v);
    if (fn_8015ECBC(&self->b, &v) > self->f1cc
        && (f32) lbl_802A3050[self->idx].f2 >= f30
        && f30 > self->f1d0) {
        Sub *m = &self->sub;
        fn_8015D214(m);
        fn_8015EAE8(&p, arg1);
        p.x += m->v.x;
        p.y += m->v.y;
        p.z += m->v.z;
        if (self->flags & 2) {
            void *r = fn_8011497C();
            if (r != 0) {
                fn_80030E34(&v, &p, r, &v2, (f32) lbl_802A3050[self->idx].f0 / lbl_8038A830);
            } else {
                v.x = self->b.x;
                v.y = self->b.y;
                v.z = self->b.z;
            }
        } else {
            v.x = self->b.x;
            v.y = self->b.y;
            v.z = self->b.z;
        }
        if ((s32) self->count > 1) {
            fn_80115770(&v, &v, lbl_8038A834 * (f32) self->count);
        }
        self->f11c = fn_800284DC(self, &p, &v, self->idx);
        fn_800CF3D0(self, self->idx, &self->sub, arg1, lbl_8038A7F4, 1);
        if ((s32) self->count > 1) {
            self->counter = self->counter - 1;
            if ((s8) self->counter > 0) {
                self->f1c8 = t;
                self->f11c = lbl_8038A80C;
            } else {
                self->counter = self->count;
            }
        }
        return 1;
    }
    return 0;
}
