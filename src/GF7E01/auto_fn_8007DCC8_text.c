#include "types.h"

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct SubW {
    s16 a;
    s16 b;
    s16 c;
    s16 d;
    u32 e;
    u32 f;
    u32 g;
    u32 h;
    u32 i;
    u32 j;
    u32 k;
    u32 l;
    u32 m;
    f32 n;
    u32 o;
} SubW;

typedef struct Obj {
    u8 pad0[0xD0];
    f32 fD0;
    f32 fD4;
    f32 fD8;
    u8 padDC[0x13C - 0xDC];
    f32 f13C;
    f32 f140;
    f32 f144;
    f32 f148;
    f32 f14C;
    f32 f150;
    u8 pad154[0x160 - 0x154];
    f32 f160;
    f32 f164;
    f32 f168;
    s16 f16C;
    s16 f16E;
    s16 f170;
    s16 f172;
    f32 f174;
    f32 f178;
    f32 f17C;
    f32 f180;
    f32 f184;
    f32 f188;
    f32 f18C;
    f32 f190;
    f32 f194;
    f32 f198;
    u32 f19C;
    s16 f1A0;
    s16 f1A2;
    s16 f1A4;
    s16 f1A6;
    u32 f1A8;
    u32 f1AC;
    u32 f1B0;
    u32 f1B4;
    f32 f1B8;
    u32 f1BC;
    u32 f1C0;
    u32 f1C4;
    u32 f1C8;
    f32 f1CC;
    u32 f1D0;
    f32 f1D4;
    f32 f1D8;
    f32 f1DC;
    u8 pad1E0[0x1FC - 0x1E0];
    s8 f1FC;
    s8 f1FD;
    s8 f1FE;
    u8 pad1FF[0x3A4 - 0x1FF];
    s8 f3A4;
} Obj;

typedef struct ColRes {
    u8 pad[6];
    s16 idx;
    f32 a;
    f32 b;
    f32 c;
    f32 px;
    f32 py;
    f32 pz;
    u8 tail[0x0c];
} ColRes;

typedef struct EntC {
    u8 pad[0xA];
    s16 w;
} EntC;

typedef struct EntB {
    u8 pad[8];
    f32 f;
} EntB;

extern Vec3 lbl_8020B328;
extern Vec3 lbl_802C0300;
extern EntC lbl_8022C1E0[];
extern EntB lbl_8022BFF8[];
extern f32 lbl_80385B00;
extern f32 lbl_80385D94;
extern const f32 lbl_803881EC;
extern const f32 lbl_80388200;
extern const f64 lbl_80388220;
extern const f32 lbl_80388228;
extern const f32 lbl_8038824C;
extern const f32 lbl_80388250;
extern const f64 lbl_80388288;
extern const f64 lbl_80388290;
extern const f32 lbl_80388298;
extern const f32 lbl_8038829C;
extern const f32 lbl_803882A0;
extern const f32 lbl_803882A4;
extern const f32 lbl_803882A8;
extern const f32 lbl_803882AC;

extern void fn_80024194(Obj *, Vec3 *);
extern f32 fn_8007F640(Obj *, Vec3 *);
extern void fn_80067828(f32, f32, f32);
extern f32 fn_80061EE4(Vec3 *, Vec3 *, ColRes *, s32, s32, f32, f32, f32, f32);
extern f32 fn_80065284(Vec3 *, ColRes *, s32, s32, f32);
extern s32 fn_8006F280(f32 *, ColRes *);
extern f32 fn_80066520(Vec3 *, void *, s32, s32);
extern void fn_8008436C(Obj *, s32, s32);
extern void fn_80067728();

void fn_8007DCC8(Obj *p) {
    Vec3 v20;
    Vec3 v14;
    Vec3 v8;
    ColRes v2C;
    f32 f24;
    f32 f25;
    f32 f26;
    f32 f27;
    f32 f28;
    f32 f29;
    f32 f30;
    f32 f31;
    s32 i;

    f24 = lbl_80385B00 * lbl_80385B00;
    f25 = p->f140;
    v8 = lbl_8020B328;
    f29 = p->f13C;
    f28 = p->f144;
    if (f25 < lbl_802C0300.y) {
        f25 = lbl_802C0300.y;
    }
    if (p->f1FC != 0) {
        p->f13C = p->f13C + p->f18C;
        p->f140 = p->f140 + p->f190;
        p->f144 = p->f144 + p->f194;
    }
    if (lbl_8022C1E0[p->f1FE].w & 1) {
        p->f13C = p->f13C + p->fD0;
        p->f140 = p->f140 + p->fD4;
        p->f144 = p->f144 + p->fD8;
        fn_80024194(p, &v20);
        if (p->f148 * v20.x + p->f14C * v20.y + p->f150 * v20.z < lbl_803881EC) {
            p->f148 = lbl_80388200 * v20.x + p->f148;
            p->f14C = lbl_80388200 * v20.y + p->f14C;
            p->f150 = lbl_80388200 * v20.z + p->f150;
        }
    }
    {
        f32 r = fn_8007F640(p, &v20);
        if (r > lbl_803881EC) {
            p->f13C = v20.x * r + p->f13C;
            p->f140 = v20.y * r + p->f140;
            p->f144 = v20.z * r + p->f144;
        }
    }
    if (p->f1FD > 0) {
        p->f1FD = p->f1FD - 1;
    }
    v14.x = p->f13C - lbl_802C0300.x;
    v14.y = p->f140 - lbl_802C0300.y;
    v14.z = p->f144 - lbl_802C0300.z;
    f26 = v14.z * v14.z + (v14.x * v14.x + v14.y * v14.y);
    {
        f64 d;
        if (f26 == lbl_803881EC) {
            d = lbl_80388220;
        } else {
            d = (f64) f26 * __frsqrte(f26);
        }
        fn_80067828(p->f13C, p->f144, (f32) (lbl_80388288 + (lbl_80388290 + d)));
    }
    if (f26 >= lbl_80388298) {
        v20.x = lbl_802C0300.x + v8.x;
        v20.y = lbl_802C0300.y + v8.y;
        v20.z = lbl_802C0300.z + v8.z;
        v14.x = p->f13C + v8.x;
        v14.y = p->f140 + v8.y;
        v14.z = p->f144 + v8.z;
        if (fn_80061EE4(&v20, &v14, &v2C, 0, 1, lbl_8038824C, v20.y, v20.x, v8.x) >= lbl_803881EC) {
            f32 f6 = lbl_8038829C;
            f32 t;
            f32 n3;
            f32 n4;
            f32 n5;
            v20.x = f6 * v2C.a + v2C.px;
            v20.y = f6 * v2C.b + v2C.py;
            v20.z = f6 * v2C.c + v2C.pz;
            p->f13C = v20.x - v8.x;
            p->f140 = v20.y - v8.y;
            p->f144 = v20.z - v8.z;
            if (v2C.b * p->f14C + v2C.a * p->f148 + v2C.c * p->f150 < lbl_803881EC) {
                p->f148 = lbl_803881EC;
                p->f14C = lbl_803881EC;
                p->f150 = lbl_803881EC;
            }
            n3 = v2C.b;
            n4 = v2C.a;
            n5 = v2C.c;
            if (n3 > lbl_803881EC && n3 < lbl_8022BFF8[v2C.idx].f) {
                n3 = lbl_803881EC;
                t = (f32) __frsqrte(n4 * n4 + n5 * n5);
                n4 = n4 * t;
                n5 = n5 * t;
            }
            if (n3 * p->f164 + n4 * p->f160 + n5 * p->f168 < lbl_803881EC) {
                p->f160 = lbl_803881EC;
                p->f164 = lbl_803881EC;
                p->f168 = lbl_803881EC;
            }
        }
    }
    f31 = lbl_803881EC;
    f30 = v8.x;
    f27 = v8.y;
    f26 = v8.z;
    i = 0;
    do {
        f32 r;
        v20.x = p->f13C + f30;
        v20.y = p->f140 + f27;
        v20.z = p->f144 + f26;
        r = fn_80065284(&v20, &v2C, 0, 0x401, lbl_8038829C);
        if (!(r > f31)) {
            break;
        }
        p->f13C = v2C.a * r + p->f13C;
        p->f140 = v2C.b * r + p->f140;
        p->f144 = v2C.c * r + p->f144;
        {
            f32 t = v2C.b * p->f14C + v2C.a * p->f148 + v2C.c * p->f150;
            if (t < f31) {
                t = t * lbl_803882A0;
                p->f148 = v2C.a * t + p->f148;
                p->f14C = v2C.b * t + p->f14C;
                p->f150 = v2C.c * t + p->f150;
            }
        }
        {
            f32 n3 = v2C.a;
            f32 n4 = v2C.b;
            f32 n5 = v2C.c;
            if (n4 > f31 && n4 < lbl_8022BFF8[v2C.idx].f) {
                f32 t;
                n4 = f31;
                t = (f32) __frsqrte(n3 * n3 + n5 * n5);
                n3 = n3 * t;
                n5 = n5 * t;
            }
            {
                f32 t = n4 * p->f164 + n3 * p->f160 + n5 * p->f168;
                if (t < f31) {
                    t = t * lbl_803882A0;
                    p->f160 = n3 * t + p->f160;
                    p->f164 = n4 * t + p->f164;
                    p->f168 = n5 * t + p->f168;
                }
            }
        }
        {
            f32 n4 = v2C.b;
            if (n4 > f31 && n4 < lbl_8022BFF8[v2C.idx].f) {
                p->f1FD = 1;
            }
        }
        i = i + 1;
    } while (i < 2);
    if (fn_8006F280(&p->f13C, &v2C) != 0) {
        f32 t;
        v20.x = v2C.px - p->f13C;
        v20.y = v2C.py - p->f140;
        v20.z = v2C.pz - p->f144;
        t = v2C.a * v20.x + v2C.b * v20.y + v2C.c * v20.z;
        p->f13C = v2C.a * t + p->f13C;
        p->f140 = v2C.b * t + p->f140;
        p->f144 = v2C.c * t + p->f144;
        p->f13C = v2C.px;
        p->f144 = v2C.pz;
        {
            f32 t2 = v2C.b * p->f14C + v2C.a * p->f148 + v2C.c * p->f150;
            if (t2 < lbl_803881EC) {
                t2 = t2 * lbl_803882A0;
                p->f148 = v2C.a * t2 + p->f148;
                p->f150 = v2C.c * t2 + p->f150;
            }
        }
        {
            f32 t3 = v2C.b * p->f164 + v2C.a * p->f160 + v2C.c * p->f168;
            if (t3 < lbl_803881EC) {
                t3 = t3 * lbl_803882A0;
                p->f160 = v2C.a * t3 + p->f160;
                p->f168 = v2C.c * t3 + p->f168;
            }
        }
    }
    v20.x = f29;
    v20.y = lbl_8038829C + f25;
    v20.z = f28;
    {
        f32 r = fn_80066520(&v20, &p->f16C, 0, 1);
        f32 f0;
        if (p->f1FC != 0) {
            f0 = p->f140 - lbl_80388228 * lbl_80385B00;
        } else {
            f0 = p->f140;
        }
        if (r >= f0) {
            if (p->f172 != 0x1F) {
                f32 f2 = p->f140;
                f32 f3 = r - f2;
                if (f3 < lbl_80388228) {
                    p->f140 = f2 + f3;
                } else {
                    p->f140 = lbl_80388250 * f3 * lbl_80385B00 + f2;
                }
                p->f1FC = 1;
                {
                    u32 r5 = p->f19C;
                    if (r5 != 0) {
                        if (p->f3A4 == 0) {
                            fn_8008436C(p, 1, r5);
                        }
                    } else if (p->f3A4 == 1) {
                        fn_8008436C(p, 0, 0);
                    }
                }
                if (p->f178 < lbl_8022BFF8[p->f172].f) {
                    f32 t = lbl_803882A4 * p->f178 * f24;
                    p->f148 = p->f174 * t + p->f148;
                    p->f14C = p->f178 * t + p->f14C;
                    p->f150 = p->f17C * t + p->f150;
                    p->f160 = p->f174 * t + p->f160;
                    p->f164 = p->f178 * t + p->f164;
                    p->f168 = p->f17C * t + p->f168;
                    p->f1FC = 0;
                    p->f1FD = 1;
                } else {
                    p->f14C = lbl_803881EC;
                }
                p->f1D4 = p->f174;
                p->f1D8 = p->f178;
                p->f1DC = p->f17C;
            } else {
                p->f1FC = 0;
                if (p->f3A4 == 1) {
                    fn_8008436C(p, 0, 0);
                }
            }
        } else {
            p->f1FC = 0;
            if (p->f3A4 == 1) {
                fn_8008436C(p, 0, 0);
            }
        }
    }
    f24 = lbl_80385D94;
    v20.x = f29;
    v20.y = lbl_803882A8 + f25;
    v20.z = f28;
    lbl_80385D94 = lbl_803882AC;
    fn_80066520(&v20, &p->f1A0, 0, 0x100);
    lbl_80385D94 = f24;
    if (p->f1B8 < p->f184) {
        SubW *d = (SubW *) ((u8 *) p + 0x1A0);
        SubW *s = (SubW *) ((u8 *) p + 0x16C);
        d->a = s->a;
        d->b = s->b;
        d->c = s->c;
        d->d = s->d;
        d->e = s->e;
        d->f = s->f;
        d->g = s->g;
        d->h = s->h;
        d->i = s->i;
        d->j = s->j;
        d->k = s->k;
        d->l = s->l;
        d->m = s->m;
        d->n = s->n;
        d->o = s->o;
    } else if (p->f1B8 <= lbl_803882AC) {
        p->f1B8 = f24;
    }
    fn_80067728();
}
