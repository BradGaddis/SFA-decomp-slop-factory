#include "types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} IVec;

typedef struct {
    IVec i0;
    IVec i1;
    f32 a;
    f32 b;
} Params;

typedef struct {
    Vec pos;
    f32 lerp[4];
    u8 pad1C[0x20 - 0x1C];
    s32 a20;
    s32 a24;
    s32 a28;
    Params params;
    u8 a4C;
    u8 pad4D[0x64 - 0x4D];
    f32 a64;
    s16 a68;
    u8 pad6A[0x6C - 0x6A];
    s32 a6C;
    f32 a70;
} Dst;

extern u8 lbl_802B2900[];

void fn_80106FBC(Dst *);
void fn_8003CFD0(void *pool, void *arg1);

void fn_80124664(u8 *arg0) {
    Dst sp __attribute__((aligned(16)));
    s32 d;

    if (*(u32 *) (arg0 + 0x298) != *(u32 *) (arg0 + 0x10) ||
        *(u32 *) (arg0 + 0x29C) != **(u32 **) (arg0 + 0x10)) {
        fn_8003CFD0(lbl_802B2900, arg0);
        return;
    }
    fn_80106FBC(&sp);
    d = sp.a6C - *(s16 *) (arg0 + 0x292);
    if (d > 0 && *(s8 *) (arg0 + 0x295) == 0) {
        fn_8003CFD0(lbl_802B2900, arg0);
        return;
    }
    if (d > 4) {
        fn_8003CFD0(lbl_802B2900, arg0);
    }
}
