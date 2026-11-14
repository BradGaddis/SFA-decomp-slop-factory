#include "types.h"

extern "C" u8 lbl_802A2B60[];
extern "C" const f64 lbl_803870C0;
extern "C" const f32 lbl_803870C8;
extern "C" const f32 lbl_803870B8;
extern "C" const f32 lbl_803870E8;

extern "C" void *memset(void *, s32, u32);
extern "C" s32 fn_80025494(void *);
extern "C" void fn_8009145C(s32, f32 *, s32, s32, f32, f32);
extern "C" void fn_800CDEF4(s32, s32, s32, f32 *, f32, s32, s32);
extern "C" f32 fn_80026E94(u32, s32, f32 *, s32, s32, s32);

typedef struct {
    s32 a;
    f32 b;
    f32 c;
    f32 d;
    f32 e;
    u8 pad[12];
    u8 f;
    u8 pad2[3];
    s32 g;
    s16 h;
    u8 i;
    u8 pad3[1];
} T;

typedef struct {
    u8 pad00[6];
    s16 e;
    u8 pad08[0x18];
    s16 v;
    u8 pad22[6];
} Row;

extern "C" Row lbl_802A3050[];

extern "C" f32 fn_80026CA0(s32 arg0, f32 * __restrict arg1, s32 arg2, s32 arg3, s32 arg4) {
    f32 *self = arg1;
    T sp;
    f32 v;

    memset((void *)((void *)(&sp)), 0, sizeof(sp));
    sp.a = arg0;
    sp.b = *self;
    sp.c = self[1];
    sp.d = self[2];
    sp.e = (f32)lbl_802A3050[arg3].e;
    sp.f = 1;
    sp.g = 3952;
    sp.h = (s16)arg3;
    sp.i = 5;
    if (fn_80025494((void *)((void *)(&sp))) > 0) {
        fn_8009145C(130, self, 0, 0, lbl_803870C8, lbl_803870B8);
        fn_800CDEF4(0, arg3, 30, self, lbl_803870C8, 0, 1);
        v = (f32)lbl_802A3050[arg3].v;
        return v / lbl_803870E8;
    }
    return fn_80026E94(*(u32 *)(lbl_802A2B60 + 400), arg0, self, arg2, arg3, arg4);
}
