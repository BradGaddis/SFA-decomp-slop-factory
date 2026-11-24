#include "types.h"

typedef struct {
    u8 pad00[6];
    u16 f06;
    u8 pad08[0x10 - 0x08];
    void *f10;
    u8 pad14[0x20 - 0x14];
    void *f20;
    void *f24;
    void *f28;
    void *f2C;
    u8 pad30[0xA8 - 0x30];
    u32 fA8;
    u8 fAC;
    u8 padAD[0xB0 - 0xAD];
    union {
        u8 fB0;
        struct {
            u8 top : 1;
            u8 rest : 7;
        } bf;
    } uB0;
    u8 padB1[0xCC - 0xB1];
    u8 fCC;
    u8 padCD[0xE4 - 0xCD];
    u16 fE4;
    u8 padE6[0x104 - 0xE6];
    u32 f104;
    u8 pad108[0x12C - 0x108];
    f32 f12C;
    void *f130;
    void *f134;
    u8 pad138[0x168 - 0x138];
    f32 f168;
    u8 f16C;
    u8 f16D;
    u8 f16E;
    u8 f16F;
    u8 f170;
    u8 pad171[0x17C - 0x171];
    s16 f17C;
    u8 pad17E[0x194 - 0x17E];
    u32 f194;
} Obj;

typedef struct {
    u8 pad00[6];
    u16 f06;
    u8 pad08[0x10 - 0x08];
    void *f10;
    u8 pad14[0x20 - 0x14];
    void *f20;
    void *f24;
    void *f28;
    void *f2C;
    u8 pad30[0x80 - 0x30];
    f32 f80;
    f32 f84;
    f32 f88;
    u32 f8C;
    s32 f90;
    s32 f94;
    s32 f98;
    u8 pad9C[0xA8 - 0x9C];
    u32 fA8;
    u8 padAC[0xB0 - 0xAC];
    union {
        u8 fB0;
        struct {
            u8 top : 1;
            u8 rest : 7;
        } bf;
    } uB0;
    u8 padB1[0xC4 - 0xB1];
    u32 fC4;
    u16 fC8;
    u8 padCA[0xCC - 0xCA];
    u8 fCC;
    u8 padCD[0xDC - 0xCD];
    s16 fDC;
    s16 fDE;
    s16 fE0;
    s16 fE2;
    u16 fE4;
    u8 padE6[0x100 - 0xE6];
    f32 f100;
} Sub;

typedef struct {
    u8 pad00[6];
    u16 f06;
    u8 pad08[0x20 - 0x08];
    void *f20;
    u8 pad24[0x28 - 0x24];
    void *f28;
    u8 pad2C[0x80 - 0x2C];
    f32 f80;
    f32 f84;
    f32 f88;
    u32 f8C;
    s32 f90;
    s32 f94;
    s32 f98;
    u8 pad9C[0xA8 - 0x9C];
    u32 fA8;
    u8 padAC[0xB0 - 0xAC];
    union {
        u8 fB0;
        struct {
            u8 top : 1;
            u8 rest : 7;
        } bf;
    } uB0;
    u8 padB1[0xC0 - 0xB1];
    u32 fC0;
    u32 fC4;
    u32 fC8;
    u32 fCC;
    u8 padD0[0xD4 - 0xD0];
    u8 fD4;
    u8 padD5[0xE4 - 0xD5];
    u32 fE4;
    u32 fE8;
} Sub3;

typedef struct {
    u8 pad00[6];
    u16 f06;
    u8 pad08[0x20 - 0x08];
    void *f20;
    void *f24;
    void *f28;
    void *f2C;
    u8 pad30[0x80 - 0x30];
    f32 f80;
    f32 f84;
    f32 f88;
    u32 f8C;
    s32 f90;
    s32 f94;
    s32 f98;
    u8 pad9C[0xA8 - 0x9C];
    u32 fA8;
    u8 padAC[0xC4 - 0xAC];
    u32 fC4;
    u8 padC8[0xCC - 0xC8];
    u8 fCC;
    u8 padCD[0xE4 - 0xCD];
    u16 fE4;
    u8 padE6[0x100 - 0xE6];
    f32 f100;
    u32 f104;
} Sub4;

typedef struct {
    u32 *p;
    s32 id;
} Handle;

extern u8 lbl_802B2900[];
extern u8 lbl_15_data_44[];
extern u8 lbl_80230734[];
extern u8 lbl_80232E38[];
extern const f32 lbl_15_rodata_C0;
extern const f32 lbl_15_rodata_EC;
extern const f32 lbl_15_rodata_17C;
extern const f32 lbl_15_rodata_180;
extern const f32 lbl_15_rodata_184;
extern f32 lbl_15_rodata_188;

extern u8 *fn_8003D1D4(u8 *, void *, s32, s32);
extern void *fn_8015FFD4(s32);
extern void fn_8002010C(u8 *, s32, s32);
extern void fn_8001F4C0(void *, s32);
extern void fn_8005E318(u8 *, s32, u8 *);
extern u8 lbl_15_data_8;
extern void fn_8005E430(u8 *, s16);
extern void fn_800950A4(u8 *, void *, u8 *, u8 *);
extern void fn_80094D18(u8 *, s16);
extern s32 fn_80067D2C(s32, u8 *, s32, u8 *, s32);
extern void fn_15_46D4(void *, s32);
extern void fn_8003CE84(u8 *, void *);
extern void fn_8003CFD0(u8 *, void *);
extern void fn_15_2CF8(void);
extern void fn_15_2C74(void);
extern void fn_15_2CAC(void);
extern void fn_15_2D18(void);
extern void fn_15_394C(void);
extern void fn_15_39F4(void);
extern void fn_15_38E0(void);
extern void fn_15_38E8(void);
extern void fn_15_3B54(void);
extern void fn_15_3B5C(void);
extern void fn_15_3B88(void);
extern void fn_15_3BCC(void);
extern void fn_15_3C38(void);
extern void fn_15_3C48(void);
extern void fn_15_3CB8(void);
extern void fn_15_521C(void);
extern void fn_15_535C(void);
extern void fn_15_53C0(void);
extern void fn_15_5440(void);
extern void fn_15_55B4(void);
extern void fn_15_55BC(void);
extern void fn_15_55E8(void);
extern void fn_15_562C(void);
extern void fn_15_5698(void);

void fn_15_2570(u8 *arg0) {
    u8 *s;
    u8 *q;
    Handle *h;
    f32 t;
    s32 i;
    s32 j;
    u32 b0;

    arg0 = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x300);
    if (arg0) {
        ((Obj *) arg0)->f130 = fn_8015FFD4(0x5e0);
        ((Obj *) arg0)->f134 = fn_8015FFD4(0x5e0);
        if ((((Obj *) arg0)->f130) && (((Obj *) arg0)->f134)) {
            fn_8002010C(arg0, 4, 0);
            ((Obj *) arg0)->fE4 = 0;
            ((Obj *) arg0)->fA8 = 0x1601;
            ((Obj *) arg0)->fAC = 2;
            ((Obj *) arg0)->uB0.bf.top = 1;
            ((Obj *) arg0)->fCC = 0x10;
            ((Obj *) arg0)->f104 = *(u32 *) ((u8 *) ((Obj *) arg0)->f10 + 0xC4);
            fn_8005E318((u8 *) arg0 + 0x138, 0, &lbl_15_data_8);
            fn_8005E430((u8 *) ((u32) arg0 + 0x138), *(s16 *) (lbl_15_data_44 + ((Obj *) arg0)->f104 * 6 + 2));
            fn_800950A4((u8 *) arg0 + 0x108, ((Obj *) arg0)->f130, lbl_80230734, lbl_80232E38);
            fn_80094D18((u8 *) ((u32) arg0 + 0x108), *(s16 *) (lbl_15_data_44 + ((Obj *) arg0)->f104 * 6));
            ((Obj *) arg0)->f12C = lbl_15_rodata_EC;
            ((Obj *) arg0)->f168 = lbl_15_rodata_C0;
            ((Obj *) arg0)->f16C = 0;
            ((Obj *) arg0)->f16D = 0;
            ((Obj *) arg0)->f16F = 0;
            ((Obj *) arg0)->f170 = 0;
            ((Obj *) arg0)->f17C = -1;
            ((Obj *) arg0)->f194 = 0;

            s = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x110);
            if (s != 0) {
                fn_8002010C((u8 *) s, 4, 0);
                ((Sub *) s)->fE4 = 0;
                ((Sub *) s)->fDC = (s16) fn_80067D2C(0x1eb, (u8 *) s, 0, (u8 *) s + 0x40, 0x1801);
                ((Sub *) s)->fC8 |= 0x2000;
                ((Sub *) s)->fC4 = (u32) fn_15_55B4;
                ((Sub *) s)->fCC = 0x10;
                ((Sub *) s)->fA8 = 0x1602;
                ((Sub *) s)->f80 = lbl_15_rodata_17C;
                ((Sub *) s)->f84 = lbl_15_rodata_180;
                ((Sub *) s)->f88 = lbl_15_rodata_184;
                ((Sub *) s)->f90 = -0x4000;
                ((Sub *) s)->f94 = 0;
                ((Sub *) s)->f98 = -0x4000;
                ((Sub *) s)->f100 = lbl_15_rodata_C0;
                ((Sub *) s)->f20 = fn_15_5698;
                ((Sub *) s)->f24 = fn_15_562C;
                ((Sub *) s)->f2C = fn_15_55E8;
                ((Sub *) s)->f28 = fn_15_55BC;
                ((Sub *) s)->f06 |= 1;
            }

            s = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x110);
            if (s != 0) {
                fn_8002010C((u8 *) s, 4, 0xbe);
                fn_8001F4C0(s, 0x1770);
                ((Sub *) s)->fE4 = 0xb;
                ((Sub *) s)->fDC = -1;
                ((Sub *) s)->fC4 = (u32) fn_15_521C;
                ((Sub *) s)->fA8 = 0x1603;
                ((Sub *) s)->uB0.bf.top = 1;
                *(s32 *) ((u8 *) (*(void **) ((u8 *) ((Sub *) s)->f10 + 0x10)) + 0x13C) += ((Sub *) s)->fDE;
                *(s32 *) ((u8 *) (*(void **) ((u8 *) ((Sub *) s)->f10 + 0x10)) + 0x140) += ((Sub *) s)->fE0;
                *(u32 *) ((u8 *) s + 0x100) = 0;
                ((Sub *) s)->f20 = fn_15_5440;
                ((Sub *) s)->f24 = fn_15_53C0;
                ((Sub *) s)->f2C = fn_15_535C;
                ((Sub *) s)->f06 |= 1;
            }

            for (i = 0; i < 8; i++) {
                fn_15_46D4(arg0, i);
            }

            s = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x100);
            if (s) {
                fn_8002010C((u8 *) s, 4, 0);
                ((Sub *) s)->fE4 = 0;
                ((Sub *) s)->fDC = (s16) fn_80067D2C(0x1ec, (u8 *) s, 0, (u8 *) s + 0x40, 0x1801);
                ((Sub *) s)->fC8 |= 0x2000;
                ((Sub *) s)->fCC = 0x10;
                ((Sub *) s)->fA8 = 0x1605;
                ((Sub *) s)->f80 = lbl_15_rodata_C0;
                ((Sub *) s)->f84 = lbl_15_rodata_C0;
                ((Sub *) s)->f88 = lbl_15_rodata_C0;
                ((Sub *) s)->f90 = 0x4000;
                ((Sub *) s)->f94 = 0;
                ((Sub *) s)->f98 = 0x4000;
                ((Sub *) s)->fC4 = (u32) fn_15_3B54;
                ((Sub *) s)->f20 = fn_15_3C38;
                ((Sub *) s)->f24 = fn_15_3BCC;
                ((Sub *) s)->f2C = fn_15_3B88;
                ((Sub *) s)->f28 = fn_15_3B5C;
                ((Sub *) s)->f06 |= 1;
            }

            s = fn_8003D1D4(lbl_802B2900, s, -1, 0xf0);
            if (s) {
                fn_8002010C((u8 *) s, 1, 0);
                ((Sub3 *) s)->fA8 = 0;
                t = lbl_15_rodata_C0;
                ((Sub3 *) s)->f80 = t;
                ((Sub3 *) s)->f84 = lbl_15_rodata_188;
                ((Sub3 *) s)->f88 = t;
                ((Sub3 *) s)->f90 = 0x4000;
                ((Sub3 *) s)->f94 = 0;
                ((Sub3 *) s)->f98 = 0;
                ((Sub3 *) s)->uB0.bf.top = 1;
                ((Sub3 *) s)->fC0 = 0;
                ((Sub3 *) s)->fC4 = ((Sub3 *) s)->fC0 ? *(u32 *) ((Sub3 *) s)->fC0 : (u32) -1;
                ((Sub3 *) s)->fC8 = 0;
                ((Sub3 *) s)->fCC = ((Sub3 *) s)->fC8 ? *(u32 *) ((Sub3 *) s)->fC8 : (u32) -1;
                ((Sub3 *) s)->fE4 = 0;
                ((Sub3 *) s)->fE8 = ((Sub3 *) s)->fE4 ? *(u32 *) ((Sub3 *) s)->fE4 : (u32) -1;
                ((Sub3 *) s)->fD4 = 0;
                ((Sub3 *) s)->f20 = fn_15_3CB8;
                ((Sub3 *) s)->f28 = fn_15_3C48;
            }

            s = fn_8003D1D4(lbl_802B2900, s, -1, 0x160);
            if (s != 0) {
                fn_8002010C((u8 *) s, 4, 0xc2);
                ((Sub4 *) s)->fE4 = 0;
                ((Sub4 *) s)->fA8 = 0;
                ((Sub4 *) s)->f80 = ((Sub4 *) s)->f84 = ((Sub4 *) s)->f88 = lbl_15_rodata_C0;
                ((Sub4 *) s)->f100 = lbl_15_rodata_C0;
                ((Sub4 *) s)->f98 = 0;
                ((Sub4 *) s)->f94 = 0;
                ((Sub4 *) s)->f90 = 0;
                ((Sub4 *) s)->fC4 = (u32) fn_15_38E0;
                ((Sub4 *) s)->fCC = 0x10;
                for (i = 0; i < 2; i++) {
                    h = (Handle *) ((u8 *) s + 0x104 + i * 0x28);
                    for (j = 0; j < 5; j++) {
                        h[j].p = 0;
                        h[j].id = h[j].p ? *(s32 *) h[j].p : -1;
                    }
                }
                ((Sub4 *) s)->f20 = fn_15_39F4;
                ((Sub4 *) s)->f24 = fn_15_394C;
                ((Sub4 *) s)->f2C = 0;
                ((Sub4 *) s)->f28 = fn_15_38E8;
                ((Sub4 *) s)->f06 &= 0xFFFE;
            }

            ((Obj *) arg0)->f20 = fn_15_2D18;
            ((Obj *) arg0)->f2C = fn_15_2CAC;
            ((Obj *) arg0)->f24 = fn_15_2CF8;
            ((Obj *) arg0)->f28 = fn_15_2C74;
        } else {
            fn_8003CE84(lbl_802B2900, arg0);
            fn_8003CFD0(lbl_802B2900, arg0);
        }
    }
}
