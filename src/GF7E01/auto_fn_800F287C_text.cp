#include "types.h"

typedef struct Pair {
    u32 a;
    u32 b;
} Pair;

extern "C" u8 lbl_802D3D40[];
extern "C" f32 lbl_803899B4;
extern "C" f32 lbl_803899DC;

extern "C" void *fn_8003E944(s32);
extern "C" void fn_800D31D8(void *, s32, f32);
extern "C" void fn_800D335C(void *, f32, void *, void *, s32, s32, s32, s32, s32);
extern "C" void fn_800D1CF0(void *, u32);
extern "C" void fn_800D1834(void *, void *, s32);
extern "C" void fn_800D214C(void *, s32);

extern "C" void fn_800F287C(u32 *arg) {
    Pair s;
    Pair r;
    Pair q;
    Pair d;
    Pair t;
    Pair *e;
    s32 i;
    void *h;

    e = (Pair *)lbl_802D3D40;
    for (i = 0; i < 5; i++) {
        t.b = *arg;
        if (i >= 0 && i < 5) {
            h = fn_8003E944(i);
            if (h != 0) {
                fn_800D31D8(e, 1, lbl_803899B4);
                fn_800D335C(&d, lbl_803899DC, e, h, 0x29F, 0, 0, 0, 1);
                q = *e;
                fn_800D1CF0(&q, (u8)(1 << i));
                t.a = t.b;
                r = *e;
                fn_800D1834(&r, &t, -1);
                s = *e;
                fn_800D214C(&s, 0);
            }
        }
        e = e + 1;
    }
}
