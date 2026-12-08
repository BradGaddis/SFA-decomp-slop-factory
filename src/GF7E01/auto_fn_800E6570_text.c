#include "types.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct { u32 *p; u32 v; } Pair;

typedef struct {
    u8 pad00[0x5C];
    f32 f5C;
    f32 vec[6][15];
    s16 tbl[6][15];
    s32 idx;
    f32 f280;
    f32 f284;
    f32 f288;
} Obj;

typedef struct {
    u8 pad00[0x80];
    Vec3 v;
} Ent;

__declspec(section ".data") extern u8 lbl_802A2B60[];
__declspec(section ".sdata") extern u8 *lbl_80385590[2];
extern s32 lbl_80385538;
extern f32 lbl_80385B08;
extern f32 lbl_80385DF4;
extern f32 lbl_803895A8;
extern f32 lbl_803895B0;
extern f32 lbl_803895B4;
extern f32 lbl_80389610;
extern f32 lbl_8038961C;
extern f32 lbl_80389650;
extern f32 lbl_80389660;
extern f32 lbl_803896A0;
extern f32 lbl_803896D0;

extern void fn_800D1780(Pair *, u8, u8, u8, u8, u32);
extern u32 fn_800D37E8(void);
extern void fn_800D335C(void *, Pair *, void *, u32, void *, u32, u32, u32, f32);
extern void fn_800D1B50(void *, u32, u32, u32, u32);
extern void fn_800D1BE0(void *, u32, s32);
extern void fn_800D20C8(void *, u32);
extern void fn_800D214C(void *, u32);
extern void fn_800E8FAC(void *);
extern s32 fn_801F9500(void);
extern void *fn_8001DB04(s32);
extern void fn_80089D18(Vec3 *, Vec3 *);
extern s32 fn_8015F1BC(f32, f32);

void fn_800E6570(Obj *arg0) {
    Vec3 in;
    Vec3 out;
    Pair pair;
    Pair h;
    Pair h2;
    u8 tmp[8];
    u32 flag;
    u8 cond;

    pair.p = NULL;
    pair.v = 0xFFFFFFFF;
    flag = 0;
    if (lbl_802A2B60[0x13D] == 0 && lbl_802A2B60[0x141] == 1) {
        flag = 1;
    }
    cond = 0;
    if (!(u8)flag && fn_800D37E8() == 0) {
        cond = 1;
    }
    {
        u8 *base = (u8 *)arg0;
        s32 i;
        for (i = 0; i < 4; i++, base += 8) {
            if (cond) {
                h = *(Pair *)(base + 0x3C);
                fn_800D1780(&h, 0xFF, 0xFF, 0xFF, 0xFF, 0xFFFFFFFF);
            } else {
                h2 = *(Pair *)(base + 0x3C);
                fn_800D1780(&h2, 0, 0, 0, 0, 0xFFFFFFFF);
            }
        }
    }
    if (flag != 0) {
        arg0->f288 = arg0->f288 - lbl_80385B08;
        if (arg0->f288 < lbl_803895A8) {
            arg0->f288 = arg0->f288
                + (lbl_80389610 + (lbl_803896A0 * (f32)fn_801F9500()) / lbl_803895B4);
            arg0->f284 = ((lbl_803895B0 + (lbl_803896D0 * (f32)fn_801F9500()) / lbl_803895B4)
                          - arg0->f280) / arg0->f288;
        }
        arg0->f280 = arg0->f280 + arg0->f284 * lbl_80385B08;
        arg0->f5C = arg0->f5C - lbl_80385B08 * lbl_80385DF4;
        if (arg0->f5C < lbl_803895A8) {
            Pair q;
            Pair r;
            Pair s;
            Pair t;
            arg0->f5C = arg0->f5C + arg0->f280;
            arg0->idx = (arg0->idx + 1) % 6;
            fn_800D335C(tmp, &pair, arg0, 0x159, NULL, 0, 0, 1, lbl_80389650);
            q = pair;
            fn_800D1B50(&q, 5, (u32)&arg0->vec[arg0->idx][0],
                        (u32)&arg0->tbl[arg0->idx][0], (u32)lbl_80385590);
            r = pair;
            fn_800D1BE0(&r, lbl_80385538, lbl_80385538 / 3);
            s = pair;
            fn_800D20C8(&s, 1);
            t = pair;
            fn_800D214C(&t, 0);
            {
                u8 ok = 0;
                if (pair.p != NULL && *pair.p == pair.v) {
                    ok = 1;
                }
                if (ok != 0) {
                    u8 ok2 = 0;
                    if (pair.p != NULL && *pair.p == pair.v) {
                        ok2 = 1;
                    }
                    fn_800E8FAC(ok2 != 0 ? pair.p : NULL);
                }
            }
            {
                f32 fx = lbl_803895A8 + (lbl_80389660 * (f32)fn_801F9500()) / lbl_803895B4;
                f32 fy = lbl_803895A8 + (lbl_8038961C * (f32)fn_801F9500()) / lbl_803895B4;
                f32 fz = lbl_803895A8 + (lbl_80389660 * (f32)fn_801F9500()) / lbl_803895B4;
                s32 j;
                for (j = 0; j < 4; j++) {
                    Vec3 *v;
                    Ent *e;
                    s16 *tb;
                    v = (Vec3 *)&arg0->vec[arg0->idx][3 * j];
                    v->x = fx;
                    v->y = fy;
                    v->z = fz;
                    e = (Ent *)fn_8001DB04(j);
                    if (e != NULL) {
                        arg0->vec[arg0->idx][3 * j + 1] += e->v.y;
                        {
                            f32 a;
                            f32 b;
                            f32 c;
                            c = e->v.z;
                            b = e->v.y;
                            a = e->v.x;
                            in.x = a;
                            in.y = b;
                            in.z = c;
                        }
                        fn_80089D18(&out, &in);
                        tb = (s16 *)&arg0->tbl[arg0->idx][3 * j];
                        tb[0] = 0;
                        tb[1] = (s16)fn_8015F1BC(out.x, out.z);
                        tb[2] = 0;
                    }
                }
            }
        }
    }
}