#include "types.h"

typedef struct {
    f32 f00;
    f32 f04;
    f32 f08;
} Vec3;

typedef struct {
    u8 pad00[0x02];
    s16 f02;
    Vec3 f04[4];
    u8 pad34[0x54 - 0x34];
} E;

typedef struct {
    u8 pad00[0x06];
    u16 f06;
    u8 pad08[0x0E - 0x08];
    u16 f0e;
    u8 pad10[0x1C - 0x10];
    void *f1c;
    void *f20;
    void *f24;
    void *f28;
    void *f2c;
    u8 pad30[0xE0 - 0x30];
    u16 fE0;
    s16 fE2;
    u16 fE4;
    u16 fE6;
    u8 padE8[0xEC - 0xE8];
    f32 fEC;
    f32 fF0;
    f32 fF4;
    s16 fF8;
    s16 fFA;
    s16 fFC;
    u8 padFE[0x100 - 0xFE];
    f32 f100;
    u8 pad104[0x108 - 0x104];
    Vec3 f108[4];
    u8 f138[0x170 - 0x138];
} S;

extern "C" u8 lbl_802B2900[];
extern "C" u8 lbl_80234558[];
extern "C" __declspec(section ".sdata") u8 lbl_80388798[];

extern "C" f32 lbl_80388780;

extern "C" S *fn_8003D1D4(void *, u32, s32, u32);
extern "C" void fn_8002010C(void *, s32, s32);
extern "C" void fn_800139B8(Vec3 *, s16 *, s32, f32 *);
extern "C" void fn_800134B4(Vec3 *, Vec3 *, void *);
extern "C" void fn_80011CCC(void *, void *);
extern "C" u32 fn_80067D2C(s32, void *, void *, s32, s32);
extern "C" void fn_80098028(void);
extern "C" void fn_80098024(void);
extern "C" void fn_80097F80(void);
extern "C" void fn_80097F84(void);

extern "C" S *fn_800983A8(u32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    Vec3 tmp[4];
    E *e;
    S *p;
    s16 id;

    if (arg1 < 0 || arg1 >= 3) {
        return 0;
    }
    e = &((E *)lbl_80234558)[arg1];
    p = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);
    if (p != 0) {
        p->f0e = 0x170;
        p->f1c = lbl_80388798;
        p->f20 = (void *)fn_80098028;
        fn_8002010C(p, 2, 0);
        p->f24 = (void *)fn_80098024;
        p->f28 = (void *)fn_80097F80;
        p->f2c = (void *)fn_80097F84;
        p->fE0 = arg1;
        arg2 &= 1;
        p->fE4 = arg2;
        p->fE6 = 0;
        p->f06 |= 1;
        fn_800139B8((Vec3 *)p->f138, (s16 *)arg4, arg5, (f32 *)arg3);
        p->fEC = e->f04[arg2].f00;
        p->fF0 = e->f04[arg2].f04;
        p->fF4 = e->f04[arg2].f08;
        p->fF8 = (s16)e->f04[arg2 + 2].f00;
        p->fFA = (s16)e->f04[arg2 + 2].f04;
        p->fFC = (s16)e->f04[arg2 + 2].f08;
        p->f100 = lbl_80388780 - (f32)arg2;
        fn_800139B8(tmp, &p->fF8, 4, &p->fEC);
        fn_800134B4(p->f108, tmp, p->f138);
        fn_80011CCC((u8 *)p + 0x40, p->f108);
        p->fE2 = -1;
        id = e->f02;
        if (id != 0) {
            p->fE2 = (u16)fn_80067D2C(id, p, p->f108, 0, 0x11FF);
        }
    }
    return p;
}
