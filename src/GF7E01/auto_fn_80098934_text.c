#include "types.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct { f32 m[12]; } Mtx;
typedef struct { s16 f00, f02, f04; } Shorts;
typedef struct { Vec3 a, b; } Ent;
typedef struct { Ent e[3]; } Ents;

extern volatile u32 lbl_803887A0;
extern volatile u16 lbl_803887A4;
extern u32 lbl_8020B818[];
extern u8 lbl_8020B824[];
extern const f32 lbl_803887EC;
extern const f32 lbl_803887F0;
extern const f64 lbl_803887E0;
extern const f32 lbl_803887F4;
extern const f32 lbl_803887B4;
extern const f32 lbl_803887A8;
extern const f32 lbl_803887F8;
extern const f32 lbl_803887FC;
extern const f32 lbl_80388800;
extern const f32 lbl_80388804;
extern const f32 lbl_803887C8;
extern const f32 lbl_80388808;
extern const f32 lbl_8038880C;
extern const f32 lbl_80388810;
extern const f32 lbl_80388814;
extern const f32 lbl_803887AC;
extern u8 *lbl_80385190;

extern void fn_80070C78(void*, f32, f32);
extern f32 fn_80070B80(void);
extern void fn_80162610(s32);
extern void fn_8008ABF4(f32, f32, f32, f32, void*);
extern void fn_80014854(void*);
extern f32 fn_8015F068(u32);
extern f32 fn_8015EFD0(u32);
extern void fn_800134B4(void*, void*, void*);
extern void fn_8001475C(void*, void*);
extern void fn_800139B8(void*, void*, s32, void*);
extern void fn_80016D70(s32, void*, f32);
extern void fn_8008ABB4(void);

void fn_80098934(u8 *arg) {
    Ents arr;
    Mtx mA;
    Mtx mB;
    s16 idsB[6];
    Shorts h;
    s16 idsA[3];
#define IDSA (idsA)
#define H (h)
#define IDSB (idsB)
#define MB (mB)
#define MA (mA)
#define ARR (arr)

    s32 i;
    f32 f31, fade, s;

    *(u32*)IDSA = lbl_803887A0;
    IDSA[2] = (s16)lbl_803887A4;
    *(u32*)(IDSB + 0) = lbl_8020B818[0];
    *(u32*)(IDSB + 2) = lbl_8020B818[1];
    *(u32*)(IDSB + 4) = lbl_8020B818[2];
    ARR = *(Ents*)lbl_8020B824;

    if (*(s16*)(arg + 0x17A) >= 7) {
        return;
    }
    fn_80070C78(arg + 0x100, lbl_803887EC, lbl_803887F0);
    f31 = fn_80070B80();
    if (*(s16*)(arg + 0x17A) == 6) {
        f31 = f31 * ((f32)(*(s32*)(arg + 0x16C)) / lbl_803887F4);
    }
    if (!(f31 > lbl_803887B4)) {
        return;
    }
    fn_80162610(1);
    if (*(s16*)(arg + 0x174) > 0) {
        fn_8008ABF4(lbl_803887A8, lbl_803887A8, lbl_803887A8, lbl_803887F8, arg + 0x148);
        f31 = f31 * lbl_803887FC;
    }
    fn_80014854(&MA);
    MA.m[0] = lbl_803887B4 * fn_8015F068(*(u32*)(arg + 0x170) << 4) + lbl_80388800;
    MA.m[4] = lbl_80388804 * fn_8015EFD0(*(u32*)(arg + 0x170) << 4) + lbl_80388800;
    MA.m[8] = lbl_80388800 - lbl_803887C8 * fn_8015F068(*(u32*)(arg + 0x170) << 3);
    fn_800134B4(&MA, &MA, arg + 0x124);
    if (*(s16*)(arg + 0x17A) == 0) {
        fn_8001475C(&MB, &MA);
        fn_800134B4(&MB, &MB, lbl_80385190 + 0x5C);
        s = lbl_80388808;
        for (i = 0; i < 12; i++) {
            MB.m[i] *= s;
        }
        fn_800134B4(&MB, &MB, lbl_80385190 + 0x2C);
        fade = f31;
        if (*(s32*)(arg + 0x16C) >= 0 && *(s32*)(arg + 0x16C) < 0x25800) {
            fade = f31 * (lbl_80388810 * ((f32)*(s32*)(arg + 0x16C) / lbl_80388814) + lbl_8038880C);
        }
        fn_80016D70(IDSA[*(s16*)(arg + 0x176)], &MB, fade);
        if (*(s32*)(arg + 0x16C) >= 0 && *(s32*)(arg + 0x16C) < 0x25800) {
            f31 = f31 * (lbl_803887A8 - (f32)*(s32*)(arg + 0x16C) / lbl_80388814);
        } else {
            f31 = lbl_803887AC;
        }
    }
    if (f31 > lbl_803887B4) {
        H.f00 = 0;
        H.f02 = 0;
        H.f04 = 0;
        fn_800139B8(&MB, &H, 4, &ARR.e[*(s16*)(arg + 0x176)].a);
        fn_800134B4(&MB, &MB, &MA);
        fn_80016D70(IDSB[*(s16*)(arg + 0x176) * 2], &MB, f31);
        H.f00 = *(s16*)(arg + 0x182);
        fn_800139B8(&MB, &H, 4, &ARR.e[*(s16*)(arg + 0x176)].b);
        fn_800134B4(&MB, &MB, &MA);
        fn_80016D70(IDSB[*(s16*)(arg + 0x176) * 2 + 1], &MB, f31);
    }
    if (*(s16*)(arg + 0x174) > 0) {
        fn_8008ABB4();
    }
}
