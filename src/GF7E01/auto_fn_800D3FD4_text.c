#include "types.h"

typedef struct { f32 x; f32 y; f32 z; } Vec3;
typedef struct { f32 f[12]; } Mtx;
typedef struct { s32 a; s32 b; f32 c; } T30;
typedef struct { f32 x; f32 y; f32 z; f32 w; } __attribute__((aligned(16))) Vec3a;
typedef struct { s32 a; s32 b; f32 c; f32 d; } __attribute__((aligned(16))) T30a;
typedef struct { u8 p[7]; u8 b7; u8 b8; u8 b9; } Sub;
typedef struct { f32 x; f32 y; f32 z; f32 w; } Vec4;
typedef struct { Vec4 r[4]; } P4;
typedef struct { f64 d[8]; } __attribute__((aligned(16))) D8;

typedef struct {
    u8 pad00[0x10];
    void *p10;
    u8 pad14[0x30];
    u16 f44;
    u8 f46;
    u8 pad47[2];
    s8 f49;
    u16 f4A;
    u8 f4C;
    u8 f4D;
    u8 pad4E[2];
    f32 f50;
    f32 f54;
    u8 pad58[0x14];
    void *p6C;
    u8 pad70[0x78];
    f32 fE8;
    u8 padEC[0x6C];
    u8 f158;
    u8 pad159[2];
    u8 f15B;
    f32 f15C;
    u8 pad160[0x18];
    f32 f178;
    f32 f17C;
    f32 f180;
    f32 f184;
    f32 f188;
    void *p18C;
    void *p190;
    void *p194;
    void *p198;
    void *p19C;
    void *p1A0;
    u8 pad1A4[4];
    u8 f1A8;
    u8 f1A9;
    s8 f1AA;
    u8 f1AB;
    void *p1AC;
    u32 f1B0;
    f32 f1B4;
    f32 f1B8;
    f32 f1BC;
    f32 f1C0;
    u8 pad1C4[0x10];
    u16 f1D4;
    u8 f1D6;
    u8 pad1D7;
    void *p1D8;
} Ctx;

__declspec(section ".data") extern M2C_UNK lbl_80213CB0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802D270C;
__declspec(section ".data") extern M2C_UNK lbl_802D28D8;
__declspec(section ".data") extern M2C_UNK lbl_802FA1F0;
__declspec(section ".data") extern M2C_UNK lbl_802FA270;
__declspec(section ".data") extern M2C_UNK lbl_802FA2B0;
extern void *lbl_80385B10;
extern s32 lbl_80385B14;
extern u32 lbl_80385DD0;
extern f32 lbl_803861B4;
extern f32 lbl_803861B8;
extern f32 lbl_803861C0;
extern u8 lbl_803861C4[4];
extern f32 lbl_803862C8;
extern s32 lbl_80389468;
extern f32 lbl_8038946C;
extern f32 lbl_80389470;
extern f32 lbl_80389474;
extern f32 lbl_80389478;
extern f32 lbl_8038947C;
extern f32 lbl_80389480;

M2C_UNK fn_800134B4(u32, u32, u32);
M2C_UNK fn_800139B8(void *, void *, u32, void *);
M2C_UNK fn_8015D214(void *);
M2C_UNK fn_8015DE64();
M2C_UNK fn_8015E974(void *, void *);
M2C_UNK fn_80070C78(void *);
f32 fn_80070B80();
u32 fn_801752A4();

#define GFP32(k) (*(f32 *)((u8 *)&lbl_802FA2B0 + (k)))
#define GPF32(k) (*(f32 *)((u8 *)&lbl_802FA270 + (k)))
#define LFP32(k) (*(f32 *)((u8 *)&lbl_802FA1F0 + (k)))

void fn_800D3FD4(Ctx *c) {
    Mtx mK;
    D8 d8saved;
    Mtx mJ;
    Mtx mL;
    Mtx mG;
    Mtx mH;
    Mtx mF;
    Mtx mI;
    Vec3 vC;
    Vec3 vB;
    T30a d30;
    Vec3a vE;
    Vec3 vA;
    union { u32 w; u8 b[4]; } v10;
    void *p;
    Sub *s;
    u8 *q;
    Mtx *mp;
    u32 t;
    u8 b;
    u8 mask;
    u8 n;
    u8 flag;
    u8 t7;
    u8 t44;
    s32 i;
    s32 j;
    f32 f0;
    f32 f1;
    f32 f2;
    f32 f3;
    f32 f4;
    f32 f5;
    f32 f6;
    f32 f26;
    f32 f27;
    f32 f28;
    f32 f29;
    f32 f30;
    f32 f31;

    if (c->f50 < lbl_8038946C) {
        goto end;
    }
    if ((*(u16 *)((u8 *)&lbl_802A2B60 + 0x14A) & c->f4A) != 0) {
        goto end;
    }
    p = c->p10;
    t = fn_801752A4();
    if (t < *(u32 *)((u8 *)p + 0x54)) {
        goto end;
    }
    if (c->f1A8 != 0) {
        if (c->p198 != 0) {
            u32 *v = (u32 *)c->p1AC;
            flag = 0;
            if (v != 0) {
                if (*v == c->f1B0) {
                    flag = 1;
                }
            }
            if (flag == 0) {
                goto end;
            }
        }
    }
    b = ((Sub *)c->p6C)->b7;
    mask = (u8)(1 << lbl_80385B14);
    if (b != 0) {
        q = (u8 *)c + b + 0x6C;
    } else {
        q = 0;
    }
    f28 = LFP32(0x2C);
    flag = 0;
    mK = *(Mtx *)q;
    t7 = c->f1AB;
    vC = *(Vec3 *)((u8 *)c + 0x178);
    f29 = c->fE8;
    if (t7 & 2) {
        if (t7 & 4) {
            if (c->f50 >= c->f1B4) {
                if (c->f1B8 > c->f1B4) {
                    flag = 1;
                }
            }
        }
    }
    if (flag != 0) {
        f2 = c->f1B4;
        f2 = (c->f50 - f2) / (c->f1B8 - f2);
    } else {
        f2 = lbl_8038946C;
    }
    flag = 0;
    if (t7 & 0x20) {
        if (t7 & 0x40) {
            if (c->f50 >= c->f1BC) {
                if (c->f1C0 > c->f1BC) {
                    flag = 1;
                }
            }
        }
    }
    if (flag != 0) {
        f3 = c->f1BC;
        f0 = (c->f50 - f3) / (c->f1C0 - f3);
    } else {
        f0 = lbl_8038946C;
    }
    if (f2 <= f0) {
        f2 = f0;
    }
    f0 = lbl_8038946C;
    if (!(f2 < f0)) {
        if (f2 > lbl_80389470) {
            f0 = lbl_80389470;
        } else {
            f0 = f2;
        }
    }
    f27 = lbl_80389470 - f0;
    if (c->f46 & 4) {
        f32 z = lbl_8038946C;
        f32 one = lbl_80389470;
        f32 k74 = lbl_80389474;
        f32 k78 = lbl_80389478;
        d8saved = *(D8 *)&lbl_802FA2B0;
        GFP32(0) = one;
        GFP32(4) = z;
        GFP32(8) = z;
        GFP32(0xC) = z;
        GFP32(0x10) = z;
        GFP32(0x14) = k74;
        GFP32(0x18) = z;
        GFP32(0x1C) = z;
        GFP32(0x20) = z;
        GFP32(0x24) = z;
        GFP32(0x28) = z;
        GFP32(0x2C) = z;
        GFP32(0x30) = z;
        GFP32(0x34) = z;
        GFP32(0x38) = k78;
        GFP32(0x3C) = one;
    }
    if (c->f44 & 0x20) {
        f0 = (f32)c->f4D;
        if (f0 <= lbl_803862C8) {
            f0 = lbl_803862C8;
        }
        lbl_803861B4 = f0;
    }
    v10.w = lbl_80389468;
    n = 1;
    lbl_803861C4[0] = v10.b[0];
    lbl_803861C4[1] = v10.b[1];
    lbl_803861C4[2] = v10.b[2];
    lbl_803861C4[3] = v10.b[3];
    if (c->f1A8 != 0) {
        n = c->f1A8;
    }
    f31 = vC.y;
    f30 = vC.z;
    (void)0;
    for (i = 0; i < n; i++) {
        {
            u8 r0;
            if (c->p1A0 != 0) {
                r0 = *((u8 *)c->p1A0 + i);
            } else {
                r0 = c->f4C;
            }
            if ((r0 & mask) == 0) {
                goto next;
            }
        }
        if (c->f1A8 != 0) {
            if (c->p190 != 0) {
                fn_800139B8(mJ.f, (u8 *)c->p190 + i * 6, 4, 0);
            } else {
                mJ = *(Mtx *)&lbl_802D270C;
            }
            if (c->p194 != 0) {
                c->fE8 = *(f32 *)((u8 *)c->p194 + i * 4);
            }
            if (c->p18C != 0) {
                Vec3 *v = (Vec3 *)((u8 *)c->p18C + i * 0xC);
                mJ.f[9] = v->x;
                mJ.f[10] = v->y;
                mJ.f[11] = v->z;
            }
            if (c->f46 & 4) {
                mJ.f[10] *= lbl_80389474;
            }
            if (c->p198 != 0) {
                P4 *pp = *(P4 **)((u8 *)c->p198 + i * 4);
                mL.f[0] = pp->r[0].x;
                mL.f[1] = pp->r[0].y;
                mL.f[2] = pp->r[0].z;
                mL.f[3] = pp->r[1].x;
                mL.f[4] = pp->r[1].y;
                mL.f[5] = pp->r[1].z;
                mL.f[6] = pp->r[2].x;
                mL.f[7] = pp->r[2].y;
                mL.f[8] = pp->r[2].z;
                mL.f[9] = pp->r[3].x;
                mL.f[10] = pp->r[3].y;
                mL.f[11] = pp->r[3].z;
                fn_800134B4((u32)mJ.f, (u32)mJ.f, (u32)mL.f);
            }
            if (c->f44 & 0x800) {
                Sub *s9 = (Sub *)c->p6C;
                u8 o = s9->b9;
                u8 *qq;
                if (o != 0) {
                    qq = (u8 *)c + o + 0x6C;
                } else {
                    qq = 0;
                }
                fn_800134B4((u32)mF.f, (u32)mJ.f, (u32)qq);
                mG = mF;
                fn_800134B4((u32)mI.f, (u32)mG.f, (u32)mK.f);
                mH = mI;
                mp = &mH;
            } else {
                mp = &mJ;
            }
            {
                Sub *s7 = (Sub *)c->p6C;
                u8 o = s7->b7;
                u8 *dst;
                if (o != 0) {
                    dst = (u8 *)c + o + 0x6C;
                } else {
                    dst = 0;
                }
                *(Mtx *)dst = *mp;
            }
            {
                Sub *s7 = (Sub *)c->p6C;
                u8 o = s7->b7;
                Mtx *mt;
                if (o != 0) {
                    mt = (Mtx *)((u8 *)c + o + 0x6C);
                } else {
                    mt = 0;
                }
                c->f178 = mt->f[9] + (f30 * mt->f[6] + (vC.x * mt->f[0] + f31 * mt->f[3]));
                c->f17C = mt->f[10] + (f30 * mt->f[7] + (vC.x * mt->f[1] + f31 * mt->f[4]));
                c->f180 = mt->f[11] + (f30 * mt->f[8] + (vC.x * mt->f[2] + f31 * mt->f[5]));
            }
            if (c->p19C != 0) {
                u8 *v = (u8 *)c->p19C + i * 4;
                lbl_803861C4[0] = v[0];
                lbl_803861C4[1] = v[1];
                lbl_803861C4[2] = v[2];
                lbl_803861C4[3] = v[3];
            }
            c->f1AA = (s8)(i * 7);
        }
    next:
        lbl_803861C0 = lbl_80389470;
        t44 = c->f44;
        f26 = -(GFP32(0x38) + (c->f180 * GFP32(0x28) + (c->f178 * GFP32(8) + c->f17C * GFP32(0x18))));
        if (!(t44 & 0x2000)) {
            if (lbl_80385DD0 != 0) {
                f0 = GPF32(0x38) / GPF32(0x28);
                if (f26 > f0) {
                    fn_80070C78((u8 *)c + 0x178);
                    f1 = fn_80070B80();
                    lbl_803861C0 = f1;
                    if (lbl_8038946C == f1) {
                        goto next;
                    }
                } else {
                    if (!(t44 & 0x10)) {
                        f1 = c->f184;
                        if (f1 < (f0 - f26)) {
                            goto next;
                        }
                        vA.x = c->f178 - *(f32 *)((u8 *)lbl_80385B10 + 0x100);
                        vA.y = c->f17C - *(f32 *)((u8 *)lbl_80385B10 + 0x104);
                        vA.z = c->f180 - *(f32 *)((u8 *)lbl_80385B10 + 0x108);
                        vB = vA;
                        if ((f1 * f1) < (vB.z * vB.z + (vB.x * vB.x + vB.y * vB.y))) {
                            goto next;
                        }
                    }
                }
            }
        }
        f1 = c->f15C;
        if (lbl_8038946C != f1) {
            if (f26 > f1) {
                goto next;
            }
            f2 = lbl_8038947C * f1;
            if (f26 > f2) {
                f1 = lbl_80389470 - ((f26 - f2) / (lbl_80389480 * f1));
                if (f1 < lbl_803861C0) {
                    lbl_803861C0 = f1;
                }
            }
        }
        if (c->f158 != 0) {
            *(T30 *)&d30 = *(T30 *)&lbl_80213CB0;
            d30.c = (f32)(-(s32)c->f15B);
            fn_8015D214(&lbl_802FA2B0);
            fn_8015DE64();
            fn_8015E974(&vE, &d30);
            *(f32 *)((u8 *)&lbl_802D28D8 + 4) = vE.y;
            *(f32 *)((u8 *)&lbl_802D28D8 + 0) = vE.x;
            *(f32 *)((u8 *)&lbl_802D28D8 + 8) = vE.z;
        }
        c->f1A9 = c->f1A9 + 1;
        lbl_803861B8 = GPF32(0x38) / GPF32(0x28);
        lbl_803861C0 = lbl_803861C0 * (c->f54 * f27);
        c->f188 = (f32)c->f49 - (GFP32(0x38) + (c->f180 * GFP32(0x28) + (c->f178 * GFP32(8) + c->f17C * GFP32(0x18))));
        for (j = 0; j < c->f1D6; j++) {
            void **e = (void **)((u8 *)c->p1D8 + (u32)(c->f1D4 * j));
            (*(void (**)(void *))((u8 *)*e + 0x2C))(e);
            LFP32(0x2C) = f28;
        }
        ;
    }
fin:
    if (c->f46 & 4) {
        *(D8 *)&lbl_802FA2B0 = d8saved;
    }
    {
        Sub *s7 = (Sub *)c->p6C;
        u8 o = s7->b7;
        u8 *dst;
        if (o != 0) {
            dst = (u8 *)c + o + 0x6C;
        } else {
            dst = 0;
        }
        *(Mtx *)dst = mK;
    }
    c->f178 = vC.x;
    c->f17C = f31;
    c->f180 = f30;
    c->fE8 = f29;
end:
    ;
}