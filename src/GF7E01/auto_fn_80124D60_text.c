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

extern u8 lbl_802A2D20[];
extern u8 lbl_802B2900[];

void fn_80106FBC(Dst *);
void fn_8003CFD0(void *, void *);
void fn_8001DD64(void);
void fn_80123EA4(void);
s8 fn_80114998(void);

void fn_80124D60(u8 *arg0) {
    Dst sp __attribute__((aligned(16)));
    s32 d;

    if (*(s8 *) (arg0 + 0xFE) == 1) {
        if (lbl_802A2D20[0xAE] == 0) {
            lbl_802A2D20[0xAE]++;
            lbl_802A2D20[0xAF] = (s8) *(s16 *) (arg0 + 0x100);
            lbl_802A2D20[0xB0] = fn_80114998();
            fn_8001DD64();
            fn_80123EA4();
        }
        fn_8003CFD0(lbl_802B2900, arg0);
        return;
    }
    fn_80106FBC(&sp);
    d = sp.a6C - *(s16 *) (arg0 + 0x100);
    if (d > 4) {
        fn_8003CFD0(lbl_802B2900, arg0);
    }
}
