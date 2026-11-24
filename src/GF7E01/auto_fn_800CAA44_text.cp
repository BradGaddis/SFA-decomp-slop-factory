#include "types.h"

typedef struct Node Node;
struct Node {
    u32 unk00;
};

typedef struct Sub Sub;
struct Sub {
    u8  pad00[0x10];
    s32 f10;
    u8  pad14[0x1C - 0x14];
    s32 f1C;
};

typedef struct Obj Obj;
struct Obj {
    u8   pad00[0x38];
    void *unk38;
    u8   pad3C[0x44 - 0x3C];
    u16  unk44;
    u8   unk46;
    u8   pad47[0x4A - 0x47];
    s16  unk4A;
    u8   pad4C[0x1AC - 0x4C];
    Node *unk1AC;
    s32  unk1B0;
    u8   pad1B4[0x1D6 - 0x1B4];
    u8   unk1D6;
    u8   pad1D7;
    Sub  *unk1D8;
};

typedef struct Handle {
    void *obj;
    u32   id;
} Handle;

typedef struct Vec {
    f32 x, y, z;
} Vec;

typedef struct Vec3 {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

typedef union Ev {
    u32 w;
    u8  b[4];
} Ev;

static inline u8 HValid(Handle *h) {
    return h->obj != 0 && *(u32 *)h->obj == h->id;
}

static inline void *HGet(Handle h) {
    return HValid(&h) ? h.obj : 0;
}

static inline void HSet(Handle *h, void *p) {
    if (h != 0) {
        h->obj = p;
        h->id = h->obj ? *(u32 *)h->obj : -1u;
    }
}


extern "C" u32 fn_8003D1D4(void *, void *, s32, u32);
extern "C" void fn_800D664C(Obj *, u8 *, u8 *, u8 *, s32);
extern "C" void fn_800D65BC(Obj *);
extern "C" void fn_800D56C4(Obj *);
extern "C" void fn_800D637C(Obj *, void *);
extern "C" void fn_800D631C(Obj *, void *, void *);
extern "C" void fn_800D624C(Obj *, f32);
extern "C" void fn_800D5B34(Obj *, s32);
extern "C" void fn_800D59A0(Obj *, s32, f32, f32);
extern "C" void fn_800D5B94(void *, f32 *, f32 *);
extern "C" void fn_800D5B64(void *, f32);
extern "C" void fn_800D5B80(void *, f32);
extern "C" void fn_800D5810(void *, s32, f32);
extern "C" void fn_800D5908(void *, u32 *, s32);
extern "C" void fn_800D8FC8(void *, s32, f32);
__declspec(section ".data") extern u8 lbl_802B2900;
__declspec(section ".data") extern f32 lbl_802D2700[];
__declspec(section ".data") extern u16 lbl_802D3FE0[];
__declspec(section ".sdata") extern Obj *lbl_80386178;
__declspec(section ".sdata") extern u32 lbl_8038617C;
__declspec(section ".sdata") extern u32 lbl_80386180;
__declspec(section ".sdata") extern u8 *lbl_803862B4;
__declspec(section ".sdata") extern f32 lbl_803855D8;
__declspec(section ".sdata") extern f32 lbl_803855DC;
__declspec(section ".sdata") extern f32 lbl_803855E0;
__declspec(section ".sdata") extern f32 lbl_803855E4;
__declspec(section ".sdata") extern const f32 lbl_8038938C;
__declspec(section ".sdata") extern const f32 lbl_80389390;
__declspec(section ".sdata") extern const f32 lbl_803893A4;
__declspec(section ".sdata") extern const f32 lbl_803893A8;
__declspec(section ".sdata") extern const f32 lbl_803893AC;
__declspec(section ".sdata") extern const f32 lbl_803893B0;
__declspec(section ".sdata") extern const f32 lbl_803893B4;
__declspec(section ".sdata") extern const f32 lbl_803893B8;
__declspec(section ".sdata") extern u32 lbl_8038B69C;

static inline Obj *MakeObj(Obj *g, u32 sel) {
    Obj *o = (Obj *)fn_8003D1D4(&lbl_802B2900, g, -1, 0x400);
    if (o == 0) {
        o = 0;
    } else {
        fn_800D664C(o, (u8 *)lbl_803862B4 + sel * 4, (u8 *)g + 0x58, (u8 *)g + 0x38, 1);
        if (o->unk1D6 == 0) {
            if (o) {
                fn_800D65BC(o);
            }
            o = 0;
        }
    }
    return o;
}

static inline void UseObj(Handle *h, Obj *o, void *p, f32 f) {
    HSet(h, o);
    fn_800D56C4(o);
    o->unk1AC = (Node *)lbl_80386178;
    o->unk1B0 = o->unk1AC ? o->unk1AC->unk00 : -1;
    fn_800D637C(o, p);
    fn_800D631C(o, 0, 0);
    fn_800D624C(o, f);
    if (lbl_8038617C != 0) {
        o->unk46 |= 1;
    }
    if (lbl_80386180 != 0) {
        fn_800D5B34(o, 0);
    }
    fn_800D59A0(o, 1, lbl_8038938C, lbl_80389390);
    o->unk44 |= 0x100;
}


extern "C" void fn_800CAA44(void *arg0, f32 farg0) {
    Handle h;
    Vec3 pos;
    f32 f31;
    u32 sel;
    Obj *obj;
    Obj *g;

    h.obj = 0;
    h.id = h.obj ? *(u32 *)h.obj : -1u;
    {
        Vec3 *src = arg0 ? (Vec3 *)arg0 : (Vec3 *)lbl_802D2700;
        s32 vx = src->x;
        pos.y = src->y;
        pos.x = vx;
        pos.z = src->z;
        ((f32 *)&pos)[1] = ((f32 *)&pos)[1] + farg0;
    }
    HSet(&h, 0);

    g = lbl_80386178;
    if (g) {
        sel = lbl_802D3FE0[0x1A7];
        obj = MakeObj(g, sel);
        if (obj != 0) {
            UseObj(&h, obj, &pos, farg0);
        }
    }

    {
        Handle t = h;
        if (HValid(&t)) {
            Vec v2;
            Vec v1;
            v1.x = lbl_8038938C;
            v1.y = lbl_803893A8;
            v1.z = lbl_8038938C;
            v2.x = lbl_8038938C;
            v2.y = lbl_803893AC;
            v2.z = lbl_8038938C;
            fn_800D5B94((Obj *)(HValid(&t) ? t.obj : 0), (f32 *)&v1, (f32 *)&v2);
        }
    }

    {
        Handle t = h;
        if (HValid(&t)) {
            fn_800D5B64((Obj *)(HValid(&t) ? t.obj : 0), lbl_803855DC);
        }
    }

    if (lbl_8038617C == 0) {
        {
            Handle t = h;
            if (HValid(&t)) {
                ((Obj *)(HValid(&t) ? t.obj : 0))->unk4A = 4;
            }
        }
    }

    sel = 0x1A8;
    if (lbl_8038617C != 0) {
        sel = 0x1A9;
    }
    HSet(&h, 0);

    g = lbl_80386178;
    if (g) {
        sel = lbl_802D3FE0[sel];
        obj = MakeObj(g, sel);
        if (obj != 0) {
            UseObj(&h, obj, arg0, farg0);
        }
    }

    {
        Handle t = h;
        if (HValid(&t)) {
            f32 v = lbl_803855D8 * lbl_803855E0;
            if (v < lbl_8038938C) {
                v = lbl_8038938C;
            }
            fn_800D5B80((Obj *)(HValid(&t) ? t.obj : 0), v);
        }
    }

    {
        Handle t = h;
        if (HValid(&t)) {
            fn_800D5B64((Obj *)(HValid(&t) ? t.obj : 0), lbl_803855E0);
        }
    }

    if (HValid(&h)) {
        Handle t = h;
        if (*(u16 *)(*(void **)(*(void **)((u8 *)(HValid(&t) ? (Obj *)t.obj : 0) + 0x38))) == 0x2A5 &&
            (s32)((Obj *)(HValid(&t) ? t.obj : 0))->unk1D6 > 0) {
            fn_800D8FC8(((Obj *)(HValid(&t) ? t.obj : 0))->unk1D8, 0x1FBA,
                        lbl_803893A4);
        }
    }

    if (lbl_8038617C != 0) {
        {
            Handle t = h;
            if (HValid(&t)) {
                fn_800D5810((Obj *)(HValid(&t) ? t.obj : 0), 1, lbl_803893B0);
            }
        }
    }

    if (lbl_8038617C == 0) {
        {
            Handle t = h;
            if (HValid(&t)) {
                ((Obj *)(HValid(&t) ? t.obj : 0))->unk4A = 4;
            }
        }
    }

    f31 = (lbl_8038617C != 0) ? lbl_803893B4 : lbl_803893B8;

    HSet(&h, 0);

    g = lbl_80386178;
    if (g) {
        sel = lbl_802D3FE0[0x29D];
        obj = MakeObj(g, sel);
        if (obj != 0) {
            UseObj(&h, obj, arg0, farg0);
        }
    }

    if (HValid(&h)) {
        Handle t = h;
        if (HValid(&t)) {
            f32 v = f31 * (lbl_803855D8 * lbl_803855E4);
            if (v < lbl_8038938C) {
                v = lbl_8038938C;
            }
            fn_800D5B80((Obj *)(HValid(&t) ? t.obj : 0), v);
        }
        {
            Handle t = h;
            if (HValid(&t)) {
                fn_800D5B64((Obj *)(HValid(&t) ? t.obj : 0), lbl_803855E4 * f31);
            }
        }
        {
            Handle t = h;
            if (HValid(&t)) {
                Ev ev;
                u32 w;
                u32 *wp = &w;
                ev.w = lbl_8038B69C;
                ev.b[0] = 0x1E;
                ev.b[1] = 0x32;
                ev.b[2] = 0xFF;
                ev.b[3] = 0x64;
                w = ev.w;
                fn_800D5908((Obj *)(HValid(&t) ? t.obj : 0), wp, -1);
            }
        }
        if (lbl_8038617C == 0) {
            {
                Handle t = h;
                if (HValid(&t)) {
                    ((Obj *)(HValid(&t) ? t.obj : 0))->unk4A = 4;
                }
            }
        }
        {
            Obj *o = HValid(&h) ? (Obj *)h.obj : 0;
            Sub *s = o->unk1D8;
            s->f1C = 1;
            s->f10 = 1;
        }
    }
}