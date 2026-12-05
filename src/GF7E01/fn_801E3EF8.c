#include "types.h"

typedef struct GameState {
    u8 pad00[0x2a4];
    f32 f2a4;
    u8 pad2a8[0x58];
    f32 f2fc;
} GameState;

typedef struct Arg {
    f32 f0;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 f;
    s32 g;
} Arg;

typedef struct Pair {
    u32 a;
    u32 b;
} Pair;

typedef struct Sys {
    u8 pad00[0x90];
    u32 w90;
    u32 w94;
    u8 pad98[0x154 - 0x98];
    u8 sub[0x162c];
} Sys;

extern GameState lbl_8021B678;
extern Sys lbl_8037F0B0;
extern s32 lbl_8038083C[1];

extern void fn_801E0538(...);
extern void fn_801E0774();
extern s32 fn_801E092C();
extern void fn_80197CE8();
extern void fn_801AA4F8();
extern void fn_801A96C0();
extern void fn_801AA5CC();
extern void fn_801E53EC();
extern s32 fn_801CEE1C();
extern s32 fn_801CECFC();
extern s32 fn_801CEA70();
extern void fn_801E52B0();
extern void fn_801A894C();
extern void fn_801A8144();
extern void fn_801E1208();
extern void fn_801E070C();
extern void fn_801E0644();
extern void fn_801E06A8();
extern void fn_801E3C5C();
extern void fn_801E41E4();
extern void fn_801E585C();
extern void fn_801E5780();
extern void fn_801E5720();
extern void memset();

void fn_801E3EF8(u32 arg0) {
    GameState *g = &lbl_8021B678;
    u8 *s = (u8 *)&lbl_8037F0B0;
    Pair sp;
    Arg tmp;
    u32 r0v;
    Arg *pt;
    u8 *p;
    u8 *q;

    if (arg0 == 0) {
        fn_801E0538((u8 *)g + 0x2a8);
        return;
    }
    memset(&tmp, 0, 0x20);
    pt = &tmp;
    tmp.f0 = ((Arg *)arg0)->f0;
    tmp.a = ((Arg *)arg0)->a;
    tmp.b = ((Arg *)arg0)->b;
    tmp.c = ((Arg *)arg0)->c;
    tmp.d = ((Arg *)arg0)->d;
    tmp.e = ((Arg *)arg0)->e;
    tmp.f = ((Arg *)arg0)->f;
    tmp.g = ((Arg *)arg0)->g;
    *(u32 *)(s + 0x1780) = (u32)((GameState *)&lbl_8021B678 + 0);
    fn_801E0774();
    tmp.b -= 2;
    if (tmp.b < 0) {
        tmp.b = 0;
    }
    if (*(s32 *)s == 0) {
        fn_80197CE8();
        fn_801AA4F8();
        fn_801A96C0();
        fn_801AA5CC();
        if (fn_801E092C() != 0) {
            q = s + 0x154;
            *(s32 *)(q + 0x68) = -0x65;
            fn_801E0538((u8 *)g + 0x2d0);
        }
        p = s + 0x154;
        memset(p, 0, 0x162c);
        fn_801E53EC(0);
        *(s32 *)(p + 0x5c) = 0;
        {
            u8 *d = p;
            if (pt != 0) {
                *(f32 *)(d + 4) = tmp.f0;
                *(s32 *)(d + 8) = tmp.a;
                *(s32 *)(d + 0xc) = tmp.b;
                *(s32 *)(d + 0x10) = tmp.c;
            } else {
                *(s32 *)(d + 8) = 1;
                *(f32 *)(d + 4) = g->f2a4;
                *(s32 *)(d + 0xc) = 1;
                *(s32 *)(d + 0x10) = 0;
            }
        }
        sp.a = *(u32 *)((u8 *)g + 0x90);
        sp.b = *(u32 *)((u8 *)g + 0x94);
        *(s32 *)(p + 0x38) = 1;
        *(s32 *)(p + 0x3c) = 1;
        lbl_8038083C[0] = 0;
        sp.b = (s32)(*(f32 *)((u8 *)g + 0x2fc) * tmp.f0 + *(f32 *)((u8 *)g + 0x2f8));
        if (fn_801CEE1C((u8 *)g + 0x268, 0x3598) != 1) {
            fn_801E0538((u8 *)g + 0x270);
            r0v = -1;
        } else if (fn_801CECFC(&sp) != 0) {
            r0v = -0x12d;
            q = s + 0x154;
            *(s32 *)(q + 0x68) = -0x12d;
        } else if (fn_801CEA70(0, &fn_801E3C5C, 0) != 0) {
            r0v = -0x12f;
            q = s + 0x154;
            *(s32 *)(q + 0x68) = -0x12f;
        } else {
            r0v = 0;
        }
        if (r0v != 0) {
            fn_801E0538((u8 *)g + 0x300);
        }
        *(s32 *)(s + 4) = 1;
        fn_801E52B0(0, 0x1b, (s32)tmp.f0);
        fn_801E52B0(0, 7, 1);
        fn_801A894C();
        fn_801A8144(&fn_801E41E4, 0);
        fn_801E1208();
        fn_801E070C(2, &fn_801E585C, 0);
        fn_801E0644(&fn_801E5780, 0);
        fn_801E06A8(&fn_801E5720, 0);
    }
    *(s32 *)s += 1;
}
