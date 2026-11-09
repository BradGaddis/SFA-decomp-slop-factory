#include "types.h"

typedef struct { s32 a; s32 b; } Pair;

extern void fn_800D22B4(Pair *, f32, f32);
extern const f32 lbl_803899B0;
extern const f32 lbl_803899B4;
extern const f32 lbl_803899DC;
extern const f32 lbl_803899F8;
extern Pair lbl_802D3D40[];

void fn_800F27C4(s32 idx, u32 flag, f32 x) {
    f32 scale;
    Pair out;
    Pair chosen;
    Pair *p;
    if (x == lbl_803899B0) {
        scale = lbl_803899F8;
    } else {
        scale = lbl_803899DC / x;
    }
    if (flag == 0) {
        scale *= lbl_803899B4;
    }
    if (idx < 0 || idx >= 5) {
        chosen.a = 0;
        chosen.b = -1;
        p = &chosen;
    } else {
        chosen.a = lbl_802D3D40[idx].a;
        chosen.b = lbl_802D3D40[idx].b;
        p = &chosen;
    }
    out = *p;
    fn_800D22B4(&out, lbl_803899B4, scale);
}
