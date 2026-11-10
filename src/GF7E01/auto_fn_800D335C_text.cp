#include "types.h"

typedef struct Node Node;
struct Node {
    s32 unk00;
};

typedef struct Obj Obj;
struct Obj {
    u8   pad00[0x44];
    u16  unk44;
    u8   unk46;
    u8   pad47[0x1AC - 0x47];
    Node *unk1AC;
    s32  unk1B0;
    u8   pad1B4[0x1D6 - 0x1B4];
    u8   unk1D6;
};

typedef struct Handle {
    Node *ptr;
    s32   id;
} Handle;

extern "C" s32 fn_8003D1D4(void *, Obj *, s32, s32);
extern "C" void fn_800D664C(Obj *, u8 *, u8 *, u8 *, s32);
extern "C" void fn_800D65BC(Obj *);
extern "C" void fn_800D56C4(Obj *);
extern "C" void fn_800D637C(Obj *, void *);
extern "C" void fn_800D631C(Obj *, void *, void *);
extern "C" void fn_800D624C(Obj *, f32);
extern "C" void fn_800D5B34(Obj *, s32);
extern "C" void fn_800D59A0(Obj *, s32, f32, f32);

__declspec(section ".data") extern u8 lbl_802B2900;
__declspec(section ".data") extern u16 lbl_802D3FE0[];
__declspec(section ".sdata") extern Obj *lbl_80386178;
__declspec(section ".sdata") extern u32 lbl_8038617C;
__declspec(section ".sdata") extern u32 lbl_80386180;
__declspec(section ".sdata") extern u8 *lbl_803862B4;
__declspec(section ".sdata") extern f32 lbl_8038938C;
__declspec(section ".sdata") extern f32 lbl_80389390;

extern "C" void fn_800D335C(Handle *out, Handle *hnd, void *p2, f32 fval,
                            u32 idx, void *a3, void *a4, void *a5, u32 flag) {
    Obj *obj;
    Obj *g;
    u32 sel;

    if (hnd) {
        hnd->ptr = 0;
        hnd->id = hnd->ptr ? hnd->ptr->unk00 : -1;
    }
    if ((g = lbl_80386178) == 0) {
        out->ptr = 0;
        out->id = out->ptr ? out->ptr->unk00 : -1;
        return;
    }
    sel = flag ? lbl_802D3FE0[idx] : idx;
    obj = (Obj *) fn_8003D1D4(&lbl_802B2900, g, -1, 0x400);
    if (obj == 0) {
        obj = 0;
    } else {
        fn_800D664C(obj, (u8 *) lbl_803862B4 + sel * 4, (u8 *) g + 0x58,
                    (u8 *) g + 0x38, 1);
        if (obj->unk1D6 == 0) {
            if (obj) {
                fn_800D65BC(obj);
            }
            obj = 0;
        }
    }
    if (obj == 0) {
        out->ptr = 0;
        out->id = out->ptr ? out->ptr->unk00 : -1;
        return;
    }
    if (hnd) {
        hnd->ptr = (Node *) obj;
        hnd->id = hnd->ptr ? hnd->ptr->unk00 : -1;
    }
    fn_800D56C4(obj);
    obj->unk1AC = p2 ? (Node *) p2 : (Node *) lbl_80386178;
    obj->unk1B0 = obj->unk1AC ? obj->unk1AC->unk00 : -1;
    fn_800D637C(obj, a3);
    fn_800D631C(obj, a4, a5);
    fn_800D624C(obj, fval);
    if (lbl_8038617C != 0) {
        obj->unk46 |= 1;
    }
    if (lbl_80386180 != 0) {
        fn_800D5B34(obj, 0);
    }
    fn_800D59A0(obj, 1, lbl_8038938C, lbl_80389390);
    obj->unk44 |= 0x100;
    out->ptr = (Node *) obj;
    out->id = out->ptr ? out->ptr->unk00 : -1;
}
