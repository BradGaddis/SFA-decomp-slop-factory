#include "types.h"

typedef struct Blob {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fC;
    u32 rest[30];
} Blob;

typedef struct State {
    u8 _00[0x50];
    u32 f50;
    s32 f54;
    Blob f58;
    u8 _E0[4];
    u32 fE4[4];
    u32 fF4;
    u8 _F8[0x80];
    u32 f178;
    s32 f17C;
    s32 f180;
} State;

typedef struct Vtbl {
    u8 _00[0x20];
    s32 (*m20)(void *, void *);
} Vtbl;

extern State lbl_80335F60;
extern void (*lbl_80386B58)(s32);
extern s32 lbl_80386B5C;

void fn_801A5420(void);
s32 fn_801A6D80(s32);
void fn_801E42C0(u32, s32, u32);
void fn_801DFFC8(u32, void *);
void fn_801E0DF4(u32, u32, u32);
void fn_801E6234(u32, void *, u32);
void DCFlushRange(void *, u32);
void fn_8017BC00(void);
void fn_801DFCC4(u32);

void fn_80195A6C(void)
{
    Blob blob;
    Vtbl *vt;

    fn_801A5420();
    switch (lbl_80335F60.f17C) {
    case 0:
        if (fn_801A6D80(1) == 3) {
            fn_801E42C0(lbl_80335F60.f50, 1, lbl_80335F60.f178);
            lbl_80335F60.f17C = 1;
        }
        break;
    case 1:
    case 2:
    case 3:
        fn_801DFFC8(lbl_80335F60.f50, &blob);
        if (blob.f0 != 0) {
            lbl_80335F60.f58 = blob;
            if (lbl_80335F60.f17C != 3) {
                lbl_80335F60.f17C++;
            }
            fn_801E0DF4(lbl_80335F60.f50, blob.f8 * 4, blob.fC);
            fn_801E6234(lbl_80335F60.f50, &blob,
                        lbl_80335F60.fE4[lbl_80335F60.f180]);
            DCFlushRange(&lbl_80335F60.fE4[lbl_80335F60.f180],
                         lbl_80335F60.fF4);
            fn_8017BC00();
            lbl_80335F60.f180 = (lbl_80335F60.f180 == 0);
            fn_801DFCC4(lbl_80335F60.f50);
        }
        vt = (Vtbl *) *(void **) lbl_80335F60.f50;
        lbl_80335F60.f54 = vt->m20((void *) lbl_80335F60.f50, vt);
        break;
    }
    if (lbl_80335F60.f17C == 3 && lbl_80386B58 != 0) {
        lbl_80386B58(lbl_80386B5C);
    }
}
