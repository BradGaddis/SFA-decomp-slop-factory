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

typedef struct {
    u8 pad00[0x80];
    Vec pos;
    u8 pad8C[0x90 - 0x8C];
    s32 a90;
    s32 a94;
    s32 a98;
    u8 pad9C[0x13C - 0x9C];
    f32 p13C[4];
    f32 p14C[4];
    u8 pad15C[0x1C0 - 0x15C];
    s32 a1C0;
    f32 a1C4;
    u8 pad1C8[0x1D0 - 0x1C8];
    f32 a1D0;
    u8 pad1D4[0x24C - 0x1D4];
    Params params;
    u8 pad26C[0x28A - 0x26C];
    u8 a28A;
    u8 pad28B[0x294 - 0x28B];
    f32 a294;
    s16 a298;
} Cam;

extern Cam *lbl_80386360;

void fn_80106FBC(Dst *dst) {
    if (lbl_80386360 == NULL) {
        return;
    }
    {
        Vec *src = &lbl_80386360->pos;

        dst->pos.x = src->x;
        dst->pos.y = src->y;
        dst->pos.z = src->z;
    }
    dst->a20 = lbl_80386360->a90;
    dst->a24 = lbl_80386360->a94 + 0x8000;
    dst->a28 = -lbl_80386360->a98;
    dst->lerp[0] = lbl_80386360->p13C[0] + (lbl_80386360->p14C[0] - lbl_80386360->p13C[0]) * lbl_80386360->a1D0;
    dst->lerp[1] = lbl_80386360->p13C[1] + (lbl_80386360->p14C[1] - lbl_80386360->p13C[1]) * lbl_80386360->a1D0;
    dst->lerp[2] = lbl_80386360->p13C[2] + (lbl_80386360->p14C[2] - lbl_80386360->p13C[2]) * lbl_80386360->a1D0;
    dst->lerp[3] = lbl_80386360->p13C[3] + (lbl_80386360->p14C[3] - lbl_80386360->p13C[3]) * lbl_80386360->a1D0;
    dst->a6C = lbl_80386360->a1C0;
    dst->a70 = lbl_80386360->a1D0;
    dst->a4C = lbl_80386360->a28A;
    dst->a64 = lbl_80386360->a294;
    dst->a68 = lbl_80386360->a298;
    {
        Params *src = &lbl_80386360->params;

        dst->params.i0 = src->i0;
        dst->params.i1 = src->i1;
        dst->params.a = src->a;
        dst->params.b = src->b;
    }
}

void fn_80107104(f32 value) {
    if (lbl_80386360 != NULL) {
        lbl_80386360->a1C4 = value;
    }
}

void fn_80107118(f32 unused, f32 value) {
    if (lbl_80386360 != NULL) {
        lbl_80386360->a1C4 = value;
    }
}
