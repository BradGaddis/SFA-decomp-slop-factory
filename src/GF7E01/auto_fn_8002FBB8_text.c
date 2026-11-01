#include "types.h"

typedef struct {
    u8 pad0[6];
    u16 f_6;
    u8 pad1[0xF8 - 8];
    u8 f_F8;
    u8 pad2[0x330 - 0xF9];
    f32 f_330;
    f32 f_334;
    f32 f_338;
    f32 f_33C;
    f32 f_340;
    f32 f_344;
    f32 f_348;
    u8 pad3[0x3B0 - 0x34C];
    f32 f_3B0;
} Obj;

extern const f32 lbl_80387200;
extern const f32 lbl_803871EC;
extern const f32 lbl_803871F0;
extern f32 lbl_80385B08;
extern u8 lbl_80225880[];
extern u8 lbl_802B2900[];

void fn_8002FBB8(Obj *o) {
    o->f_F8 = 1;
    o->f_330 = lbl_80387200;
    o->f_334 = lbl_80387200;
    o->f_338 = lbl_80387200;
    o->f_33C = lbl_80387200;
    o->f_340 = lbl_803871EC;
    o->f_344 = lbl_803871EC;
    o->f_348 = lbl_803871EC;
    o->f_6 &= ~2;
    o->f_3B0 += lbl_80385B08;
    if (o->f_3B0 >= lbl_803871F0) {
        fn_800328A8(o, 0, lbl_80225880);
        fn_8003CE84(lbl_802B2900, o);
        fn_8003CFD0(lbl_802B2900, o);
    }
}
