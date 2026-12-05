#include "types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    void *p;
    u32 guard;
} Glob450;

typedef struct {
    u8 _00[0x80];
    f32 f80;
    f32 f84;
    f32 f88;
    u8 _8C[0x90 - 0x8C];
    u32 f90;
    s32 f94;
    u8 _98[0xDE - 0x98];
    s16 fDE;
    u8 _E0[0xF6 - 0xE0];
    s16 fF6;
    u8 _F8[0x100 - 0xF8];
    f32 f100[8];
    f32 f120;
    f32 f124;
    f32 f128;
    u8 _12C[4];
    f32 f130;
    f32 f134;
    f32 f138;
    u8 _13C[0x1A4 - 0x13C];
    f32 f1A4;
    f32 f1A8;
} Obj;

extern void fn_8003CFD0(void *, void *);
extern void fn_8001FDE0(void *);
extern void fn_8015E8A8(Vec *, void *, void *);
extern f32 fn_80020510(Vec *, Vec *);
extern f32 fn_8015ECE4(Vec *);
extern void fn_8015E8DC(void *, void *, f32);
extern void fn_8015E874(void *, void *, Vec *);
extern void fn_8015E904(void *, void *);
extern void fn_800D335C(void *, u32, u32, u32, void *, u32, u32, u32, f32);
extern s32 fn_8002731C(void *, u32);
extern void fn_13_4CE0(void *, void *, f32);
extern void fn_800319F0(void *, void *, void *);
extern void fn_800FE83C(s32, s32, f32, f32, f32);

extern Glob450 lbl_13_bss_450;
extern u8 lbl_13_bss_460[];
extern f32 lbl_13_rodata_6B0;
extern f32 lbl_13_rodata_6BC;
extern f32 lbl_13_rodata_6D0;
extern f32 lbl_13_rodata_728;
extern f32 lbl_13_rodata_72C;
extern u8 lbl_802B2900[];
extern f32 lbl_80385B08;

void fn_13_88E8(Obj *a) {
    u8 sp[0x40] __attribute__((aligned(16)));
#define o10 (sp + 0x00)
#define o18 (sp + 0x08)
#define o20 (sp + 0x10)
#define v30 (*(Vec *)(sp + 0x20))
#define v40 (*(Vec *)(sp + 0x30))
    void *p;
    f32 t;

    p = lbl_13_bss_450.p;
    if ((p != NULL) && (*(u32 *) p == lbl_13_bss_450.guard)) {
        p = p;
    } else {
        p = NULL;
    }
    if (p == NULL) {
        fn_8003CFD0(lbl_802B2900, a);
        return;
    }
    a->f1A8 = a->f1A8 + lbl_80385B08;
    fn_8001FDE0(a);
    fn_8015E8A8(&v40, (u8 *) p + 0x80, &a->f120);
    t = fn_80020510(&v40, &v40);
    if (t >= lbl_13_rodata_6BC) {
        fn_8015E8A8(&v30, &v40, &a->f130);
        t = fn_8015ECE4(&v30);
        if (t < lbl_13_rodata_728) {
            a->f130 = v40.x;
            a->f134 = v40.y;
            a->f138 = v40.z;
        } else {
            t = a->f1A4 * lbl_80385B08 / t;
            fn_8015E8DC(&v30, &v30, t);
            fn_8015E874(&a->f130, &a->f130, &v30);
            fn_8015E904(&a->f130, &a->f130);
        }
    }
    if (a->fDE <= 0) {
        if (a->fF6 == 0x7C) {
            fn_800D335C(o20, 0, 0, 0x221, &a->f80, 0, 0, 1, lbl_13_rodata_6BC);
        } else {
            fn_800D335C(o18, 0, 0, 0x231, &a->f80, 0, 0, 1, lbl_13_rodata_6B0);
        }
        fn_8003CFD0(lbl_802B2900, a);
        return;
    }
    if (fn_8002731C(&a->f120, 0) != 0) {
        fn_800D335C(o10, 0, 0, 0xAA, &a->f80, 0, 0, 1, lbl_13_rodata_6D0);
        fn_8003CFD0(lbl_802B2900, a);
        return;
    }
    fn_13_4CE0(&a->f100, lbl_13_bss_460, lbl_13_rodata_72C);
    fn_8015E8DC(&v40, &a->f100, lbl_80385B08);
    a->f120 = a->f120 + v40.x;
    a->f124 = a->f124 + v40.y;
    a->f128 = a->f128 + v40.z;
    a->f80 = a->f120;
    a->f84 = a->f124;
    a->f88 = a->f128;
    fn_800319F0(&a->f90, &a->f94, &a->f130);
    fn_800FE83C(a->f94, 2, a->f80, a->f84, a->f88);
}
