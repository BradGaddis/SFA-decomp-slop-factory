#include "types.h"

typedef struct Node Node;
struct Node {
    u32 unk00;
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
    void *unk1D8;
};

typedef struct Handle {
    void *obj;
    u32   id;
} Handle;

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
extern "C" void fn_800D631C(Obj *, s32, s32);
extern "C" void fn_800D624C(Obj *, f32);
extern "C" void fn_800D5B34(Obj *, s32);
extern "C" void fn_800D59A0(Obj *, s32, f32, f32);

__declspec(section ".data") extern u8 lbl_802B2900;
__declspec(section ".data") extern u16 lbl_802D3FE0[];
__declspec(section ".sdata") extern Obj *lbl_80386178;
__declspec(section ".sdata") extern u32 lbl_8038617C;
__declspec(section ".sdata") extern u32 lbl_80386180;
__declspec(section ".sdata") extern u8 *lbl_803862B4;
__declspec(section ".sdata") extern const f32 lbl_8038938C;
__declspec(section ".sdata") extern const f32 lbl_80389390;

extern "C" void fn_800CA340(Handle *out, Node *arg1, u32 sel, void *p, s32 a4,
                            s32 a5, u32 useTable, f32 f) {
    Handle h;
    Obj *g;
    u32 idx;
    Obj *o;

    h.obj = 0;
    h.id = h.obj ? *(u32 *)h.obj : -1u;
    HSet(&h, 0);

    if ((g = lbl_80386178) != 0) {
        idx = useTable != 0 ? (u32)lbl_802D3FE0[sel] : sel;
        o = (Obj *)fn_8003D1D4(&lbl_802B2900, g, -1, 0x400);
        if (o == 0) {
            o = 0;
        } else {
            fn_800D664C(o, (u8 *)lbl_803862B4 + idx * 4,
                        (u8 *)g + 0x58, (u8 *)g + 0x38, 1);
            if (o->unk1D6 == 0) {
                if (o) {
                    fn_800D65BC(o);
                }
                o = 0;
            }
        }
        if (o != 0) {
            HSet(&h, o);
            fn_800D56C4(o);
            o->unk1AC = arg1 ? arg1 : (Node *)lbl_80386178;
            o->unk1B0 = o->unk1AC ? o->unk1AC->unk00 : -1;
            fn_800D637C(o, p);
            fn_800D631C(o, a4, a5);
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
    }
    if (HValid(&h)) {
        Handle t = h;
        ((Obj *)(HValid(&t) ? t.obj : 0))->unk44 |= 0x38;
    }
    if (out) {
        out->obj = h.obj;
        out->id = h.id;
    }
}
