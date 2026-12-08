#include "types.h"

typedef struct {
    void *obj;
    u32 id;
} Handle;

typedef struct {
    s16 a;
    u8 b;
    u8 c;
} Ent;

typedef struct {
    Ent e[60];
} EntTbl;

typedef struct {
    s16 x;
    s16 y;
    u16 z;
} V3s;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    u8 b00[0x44];
    u16 f44;
    u8 b46;
    u8 b47;
    u8 b48;
    u8 p49[4];
    u8 b4d;
    u8 p4e[2];
    f32 f50;
    u8 p54[0x1c];
    f32 v70;
    f32 v74;
    f32 v78;
    u8 p7c[0x130];
    Handle h1ac;
    u8 p1b4[0x22];
    u8 b1d6;
} Obj;

extern u8 lbl_802A2B60[];
extern u8 lbl_802A3050[];
extern u8 lbl_802B2900[];
extern EntTbl lbl_802134B0;
extern Handle lbl_802D2740[10];
typedef struct {
    u32 a;
    s32 b;
} Ent2;
extern Ent2 lbl_802D2790[10];
extern u16 lbl_802D3FE0[];
extern V3s lbl_8038B6A0;
extern V3s lbl_8038B6A8;
extern V3s lbl_802D2700;
extern u8 *lbl_80386178;
extern u8 lbl_8038617C;
extern u8 lbl_80386180;
extern s8 lbl_8038618C;
extern volatile u32 lbl_80386190;
extern u8 lbl_80386194;
extern volatile u32 lbl_803862B4;
extern f32 lbl_803854E0;
extern f32 lbl_803854E4;
extern u8 lbl_803854E8;
extern f32 lbl_803854EC;
extern s32 lbl_80389370;
extern f32 lbl_8038938C;
extern f32 lbl_80389390;
extern f32 lbl_80389394;
extern f32 lbl_803893BC;
extern f32 lbl_803893C4;
extern f32 lbl_803893CC;
extern f32 lbl_803893D4;
extern f32 lbl_80389438;
extern f32 lbl_8038943C;
extern f32 lbl_80389440;

void fn_801EF254(void *, void *, s32, s32, s32);
s32 fn_801F9500(void);
void fn_800CA318(void);
s32 fn_800319F0(void *, void *, void *);
void *fn_8003D1D4(void *, void *, s32, s32);
void fn_800D664C(void *, void *, void *, s32);
void fn_800D56C4(void *);
void fn_800D637C(void *, void *);
void fn_800D631C(void *, void *, s32);
void fn_800D624C(void *, f32);
void fn_800D5B34(void *, s32);
void fn_800D59A0(void *, f32, f32, s32);
void fn_800D65BC(void *);
void fn_800D58B8(void *, s32, s32);
s32 fn_800D3B44(void *, s32);
void fn_800D5B64(void *, f32);
void fn_800D6470(void *, void *);
s32 fn_800D3944(void *, void *, void *, s32, s32 *, s32, f32);

static __inline void HSet(Handle *h, void *p)
{
    h->obj = p;
    h->id = h->obj ? *(u32 *)h->obj : (u32)-1;
}

static __inline u8 ValidObj(void *p)
{
    return p != 0 && (((u8 *)p)[5] & 1);
}

static __inline u8 HValid(Handle *h)
{
    return h->obj != 0 && *(u32 *)h->obj == h->id;
}

static __inline Obj *HGet(Handle *h)
{
    return HValid(h) ? (Obj *)h->obj : 0;
}

static __inline void SetFlag(Obj *p, u16 m, s32 on)
{
    if (on) {
        p->f44 |= m;
    } else {
        p->f44 &= ~m;
    }
}

void fn_800CDEF4(s32 arg0, s32 arg1, u32 arg2, void *arg3, void *arg4, u32 arg5, f32 f1)
{
    EntTbl tbl;
    Ent *e;
    Handle *ph;
    Handle h;
    Handle hb0, hb1, hb2, hb3, hb4, hb5, hb6, hb7, hb8, hb9;
    Handle hb10, hb11, hb12, hb13, hb14, hb15, hb16, hb17, hb18, hb19;
    V3s vc0;
    V3s vc8;
    Vec vd0;
    Handle hd0;
    u32 l10;
    u32 l14;
    register s32 i;
    s32 r25;
    s32 r26;
    s32 r27;
    s32 r28;
    u8 vflag;
    s32 r30;
    s32 ret;
    s32 id;
    register u8 *r7;
    Obj *o;
    f32 f3;
    f32 f4;
    f32 f5;
    f32 f30;
    f32 f31;

    r7 = arg4;
    r25 = arg0;
    hd0.obj = 0;
    hd0.id = (u32)-1;
    if (arg5 != 0) {
        id = *(s16 *)(lbl_802A3050 + arg1 * 0x28 + 0x22);
    } else {
        id = arg1;
    }
    if (arg5 != 0) {
        f3 = (f32)*(s16 *)(lbl_802A3050 + arg1 * 0x28 + 0x24) / lbl_80389394;
    } else {
        f3 = lbl_803893D4;
    }
    if (arg5 != 0) {
        f4 = (f32)*(s16 *)(lbl_802A3050 + arg1 * 0x28 + 0x6);
    } else {
        f4 = lbl_803893D4;
    }
    if (arg5 != 0) {
        f5 = lbl_803854E0 * (f4 * f1);
    } else {
        f5 = lbl_803854E0;
    }
    tbl = lbl_802134B0;
    e = &tbl.e[id];
    r26 = 0;
    r28 = 0;
    vflag = 0;
    r30 = 0;
    f30 = lbl_803893D4;
    f31 = lbl_803893D4;
    switch (e->b) {
    case 0:
    case 1:
    case 2:
        switch ((u16)arg2) {
        case 4:
        case 5:
            if (*(u8 *)(lbl_802A2B60 + 0x13C) == 0x1E) {
                r27 = 0xB7;
            } else if (e->b == 0) {
                r27 = 0x21F;
            } else {
                r27 = 0x220;
            }
            break;
        case 0xD:
            r27 = 0x16E;
            break;
        case 0x1C:
            r27 = 0xA2;
            break;
        case 0x1E:
            r27 = (e->b == 2) ? 0x33 : 0x30;
            break;
        default:
            r27 = e->a;
            break;
        }
        if (e->c != 0) {
            f31 = ((f32)e->c / lbl_803893BC) * f3;
        } else {
            f31 = lbl_803893D4;
        }
        break;
    case 3:
        r30 = 1;
        r27 = e->a;
        if (lbl_8038938C == f5) {
            if (e->c != 0) {
                f1 = (f32)e->c / lbl_803893BC;
            } else {
                f1 = f31;
            }
        } else {
            f1 = f5 / lbl_803893CC;
        }
        f31 = f1;
        if (r27 == 0x2A2) {
            f31 = f1 * lbl_803893CC;
        }
        break;
    default:
        break;
    }
    switch (r27) {
    case 0x1B:
    case 0x1C:
        f30 *= lbl_803854E4;
        r26 = (s32)(((f32)lbl_803854E8 / lbl_80389438) * f4);
        break;
    case 0x1D:
        f30 *= lbl_803854E4;
        break;
    case 0x2A2:
        if (lbl_8038938C == f5) {
            f30 *= lbl_803854EC;
        }
        break;
    case 0x16E:
        f31 = lbl_8038943C;
        vflag = ValidObj((void *)r25);
        break;
    case 0xA2:
        f31 = lbl_803893C4;
        vflag = ValidObj((void *)r25);
        break;
    case 0x21F:
    case 0x220:
        r7 = 0;
        break;
    default:
        break;
    }
    if (vflag == 0) {
        r25 = 0;
    }
    if (r27 == 0) {
        return;
    }
    if (r27 == 0x53 && lbl_80386178 != 0) {
        vc8 = lbl_8038B6A0;
        vc8.x = (s16)((fn_801F9500() << 16) / 0x8000);
        vc8.y = (s16)((fn_801F9500() << 16) / 0x8000);
        vc8.z = (s16)((fn_801F9500() << 16) / 0x8000);
        r28 = (s32)(*(f32 *)&lbl_80386178[0x50] / lbl_80389440);
        if (lbl_8038618C == 0) {
            fn_801EF254(&lbl_802D2740, fn_800CA318, 0, 8, 0xA);
            lbl_8038618C = 1;
        }
        for (i = 0; i < 10; i++) {
            if (HValid(&lbl_802D2740[i]) && r27 == lbl_802D2790[i].a &&
                r28 == lbl_802D2790[i].b) {
                ph = &lbl_802D2740[i];
                goto found;
            }
        }
        if (lbl_80386194 == 0) {
            lbl_80386190 = 0;
            lbl_80386194 = 1;
        }
        i = 0;
        while (HValid(&lbl_802D2740[lbl_80386190])) {
            lbl_80386190 = (lbl_80386190 + 1) % 10;
            if (i == 10) {
                HSet(&lbl_802D2740[lbl_80386190], 0);
            }
            i++;
        }
        lbl_802D2790[lbl_80386190].a = r27;
        lbl_802D2790[lbl_80386190].b = r28;
        ph = &lbl_802D2740[lbl_80386190];
    found:
        r25 = 1;
        goto u1cond;
    u1body:
        if (ph) {
            HSet(ph, 0);
        }
        if (lbl_80386178 != 0) {
            o = fn_8003D1D4(&lbl_802B2900, lbl_80386178, -1, 0x400);
            if (o == 0) {
                o = 0;
            } else {
                fn_800D664C((u8 *)lbl_803862B4 + lbl_802D3FE0[id] * 4,
                            lbl_80386178 + 0x58, lbl_80386178 + 0x38, 1);
                if (o->b1d6 == 0) {
                    if (o != 0) {
                        fn_800D65BC(o);
                    }
                    o = 0;
                }
            }
            if (o != 0) {
                if (ph) {
                    HSet(ph, o);
                }
                fn_800D56C4(o);
                HSet(&o->h1ac, lbl_80386178);
                fn_800D637C(o, 0);
                fn_800D631C(o, 0, 0);
                fn_800D624C(o, lbl_803893D4);
                if (lbl_8038617C != 0) {
                    o->b46 |= 1;
                }
                if (lbl_80386180 != 0) {
                    fn_800D5B34(o, 0);
                }
                fn_800D59A0(o, lbl_8038938C, lbl_80389390, 1);
                o->f44 |= 0x100;
            }
        }
        if (HValid(ph)) {
            hb0 = *ph;
            if (HValid(&hb0)) {
                HGet(&hb0)->b48 = 1;
            }
            hb1 = *ph;
            if (HValid(&hb1)) {
                fn_800D58B8(HGet(&hb1), 1, -1);
            }
            hb2 = *ph;
            if (HValid(&hb2)) {
                SetFlag(HGet(&hb2), 0x10, r30);
            }
            hb3 = *ph;
            if (HValid(&hb3)) {
                SetFlag(HGet(&hb3), 0x20, r30);
            }
            hb4 = *ph;
            if (HValid(&hb4)) {
                HGet(&hb4)->b4d = r26;
            }
            hb5 = *ph;
            if (HValid(&hb5)) {
                SetFlag(HGet(&hb5), 0x8, r30);
            }
            hb6 = *ph;
            if (HValid(&hb6)) {
                fn_800D5B64(HGet(&hb6), f30);
            }
            hb7 = *ph;
            ret = HValid(&hb7) ? fn_800D3B44(HGet(&hb7), 0x700) : 0;
            if (ret == 0) {
                hb8 = *ph;
                if (HValid(&hb8)) {
                    fn_800D65BC(HGet(&hb8));
                }
                ph->obj = 0;
            }
        }
        r25 = 0;
    u1cond:
        hb9 = *ph;
            if (HValid(&hb9)) {
            s32 tmp;
            tmp = lbl_80389370;
            ret = fn_800D3944(HGet(&hb9), arg3, &vc8, 0, &tmp, 0, f31);
        } else {
            ret = -1;
        }
        r25 = (ret == -1) | (r25 != 0);
        if (r25) {
            goto u1body;
        }
        return;
    }
    if (r7 != 0) {
        fn_800319F0(&l14, &l10, r7);
    }
    vc0 = lbl_8038B6A8;
    vc0.x = (s16)l14;
    vc0.y = (s16)l10;
    HSet(&h, 0);
    if (&h != 0) {
        HSet(&h, 0);
    }
    if (lbl_80386178 != 0) {
        o = fn_8003D1D4(&lbl_802B2900, lbl_80386178, -1, 0x400);
        if (o == 0) {
            o = 0;
        } else {
            fn_800D664C((u8 *)lbl_803862B4 + lbl_802D3FE0[id] * 4, lbl_80386178 + 0x58,
                        lbl_80386178 + 0x38, 1);
            if (o->b1d6 == 0) {
                if (o != 0) {
                    fn_800D65BC(o);
                }
                o = 0;
            }
        }
        if (o != 0) {
            if (&h != 0) {
                HSet(&h, o);
            }
            fn_800D56C4(o);
            HSet(&o->h1ac, r25 != 0 ? (void *)r25 : (void *)lbl_80386178);
            fn_800D637C(o, arg3);
            fn_800D631C(o, &vc0, 4);
            fn_800D624C(o, f31);
            if (lbl_8038617C != 0) {
                o->b46 |= 1;
            }
            if (lbl_80386180 != 0) {
                fn_800D5B34(o, 0);
            }
            fn_800D59A0(o, lbl_8038938C, lbl_80389390, 1);
            o->f44 |= 0x100;
        }
    }
    hb10 = h;
    if (HValid(&hb10)) {
        HGet(&hb10)->b48 = 1;
    }
    hb11 = h;
    if (HValid(&hb11)) {
        fn_800D58B8(HGet(&hb11), 1, -1);
    }
    hb12 = h;
    if (HValid(&hb12)) {
        SetFlag(HGet(&hb12), 0x10, r30);
    }
    hb13 = h;
    if (HValid(&hb13)) {
        SetFlag(HGet(&hb13), 0x20, r30);
    }
    hb14 = h;
    if (HValid(&hb14)) {
        HGet(&hb14)->b4d = r26;
    }
    hb15 = h;
    if (HValid(&hb15)) {
        SetFlag(HGet(&hb15), 0x8, r30);
    }
    hb16 = h;
    if (HValid(&hb16)) {
        fn_800D59A0(HGet(&hb16), lbl_80389390, lbl_80389390, 0);
    }
    hb17 = h;
    if (HValid(&hb17)) {
        fn_800D59A0(HGet(&hb17), lbl_80389390, lbl_80389390, 1);
    }
    hb18 = h;
    if (HValid(&hb18)) {
        fn_800D5B64(HGet(&hb18), f30);
    }
    if (vflag == 0) {
        return;
    }
    {
        Vec t;
        t.x = ((f32 *)arg3)[0] - *(f32 *)((u8 *)r25 + 0x70);
        t.y = ((f32 *)arg3)[1] - *(f32 *)((u8 *)r25 + 0x74);
        t.z = ((f32 *)arg3)[2] - *(f32 *)((u8 *)r25 + 0x78);
        vd0 = t;
    }
    hb19 = h;
    if (HValid(&hb19)) {
        fn_800D6470(HGet(&hb19), (u8 *)r25 + 0x70);
    }
    if (HValid(&h)) {
        if (&vd0 != 0) {
            fn_800D637C(HGet(&hb19), &vd0);
        } else {
            fn_800D637C(HGet(&hb19), &lbl_802D2700);
        }
    }
}
