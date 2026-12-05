#include "types.h"

extern f32 lbl_13_data_B8[];
extern const f32 lbl_13_rodata_2C8[];
extern const f32 lbl_13_rodata_2F8[];
extern const f32 lbl_13_rodata_328[];
extern const f32 lbl_13_rodata_240[];
extern const f32 lbl_13_rodata_35C[];
extern const f32 lbl_13_rodata_360[];
extern const f32 lbl_13_rodata_398[];
extern const f32 lbl_13_rodata_3A8[];
extern const f32 lbl_13_rodata_3B8[];
extern const f32 lbl_13_rodata_3C4[];
extern const f32 lbl_13_rodata_3C8[];
extern u8 lbl_802B2900[];
extern s32 lbl_80385AF4[];

extern u8 *fn_8003D1D4(void *, void *, s32, s32);
extern void fn_8002010C(u8 *, s32, s32);
extern s32 fn_8001DB04(s32);
extern void fn_8003CFD0(void *, void *);
extern void fn_8001F4C0(void *, u16);
extern s32 fn_800203E4(s32);
extern u32 fn_80030E00(f32);
extern void fn_800D335C(void *, void *, void *, s32, void *, void *, s32, s32, f32);
extern void fn_800D2EF8(void *, void *);
extern void fn_13_3BC0(void *);
extern void fn_13_3E00(void *);

typedef struct {
    s32 a;
    u16 b;
} P6;

typedef struct {
    s32 a;
    s32 b;
} P8;

u8 *fn_13_4E14(u8 *arg0, u8 *arg1, s32 arg2) {
    u8 *b;
    u8 *obj;
    P6 sp8;
    P8 sp10;
    P8 sp18;
    s32 t;
    s32 v;
    s32 i;

    b = (u8 *) lbl_13_data_B8 + arg2 * 0x28;
    obj = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);
    if (obj != 0) {
        fn_8002010C(obj, 4, *(s16 *) (b + 0x12));
        *(s32 *) (obj + 0xA8) = *(s16 *) (b + 0x10);
        *(void **) (obj + 0x20) = (void *) fn_13_3E00;
        *(void **) (obj + 0x2C) = (void *) fn_13_3BC0;
        *(u8 *) (obj + 0xAC) = 2;
        if (fn_8001DB04(0) == 0) {
            fn_8003CFD0(lbl_802B2900, obj);
            return 0;
        }
        *(u16 *) (obj + 0xC8) = *(u16 *) (obj + 0xC8) | 0xC000;
        *(f32 *) (obj + 0x154) = (f32) *(s16 *) (arg1 + 0x14) / lbl_13_rodata_398[0];
        *(s16 *) (obj + 0x12C) = (s16) ((lbl_13_rodata_3C4[0] * (f32) *(s16 *) (arg1 + 0x16)) / lbl_13_rodata_3C8[0]);
        *(s16 *) (obj + 0x12E) = (s16) ((lbl_13_rodata_3C4[0] * (f32) *(s16 *) (arg1 + 0x18)) / lbl_13_rodata_3C8[0]);
        *(f32 *) (obj + 0x130) = (f32) *(s16 *) (arg1 + 0x1A);
        *(f32 *) (obj + 0x80) = *(f32 *) (arg1 + 8);
        *(f32 *) (obj + 0x84) = *(f32 *) (arg1 + 0xC);
        *(f32 *) (obj + 0x88) = *(f32 *) (arg1 + 0x10);
        *(f32 *) (obj + 0x160) = *(f32 *) (obj + 0x80);
        *(f32 *) (obj + 0x164) = *(f32 *) (obj + 0x84);
        *(f32 *) (obj + 0x168) = *(f32 *) (obj + 0x88);
        t = fn_800203E4(0xC8);
        v = -(t + 0x1F4);
        if (t & 1) {
            v = t + 0x1F4;
        }
        *(s16 *) (obj + 0x13A) = (s16) ((v * 0x1E) / lbl_80385AF4[0]);
        t = fn_800203E4(0xC8);
        v = -(t + 0x1F4);
        if (t & 1) {
            v = t + 0x1F4;
        }
        *(s16 *) (obj + 0x13C) = (s16) ((v * 0x1E) / lbl_80385AF4[0]);
        t = fn_800203E4(0x32);
        v = -(t + 0x64);
        if (t & 1) {
            v = t + 0x64;
        }
        *(s16 *) (obj + 0x13E) = (s16) ((v * 0x1E) / lbl_80385AF4[0]);
        *(f32 *) (obj + 0x110) = *(f32 *) (obj + 0x80);
        *(f32 *) (obj + 0x114) = *(f32 *) (obj + 0x84);
        *(f32 *) (obj + 0x118) = *(f32 *) (obj + 0x88);
        *(s32 *) (obj + 0x170) = arg2;
        *(f32 *) (obj + 0x16C) = *(f32 *) (b + 0);
        *(f32 *) (obj + 0xEC) = lbl_13_rodata_3A8[0];
        *(s16 *) (obj + 0xF6) = *(s16 *) (b + 8);
        *(s16 *) (obj + 0x158) = *(s16 *) (b + 0xA);
        *(f32 *) (obj + 0x15C) = *(f32 *) (b + 4);
        fn_8001F4C0(obj, (u16) *(s16 *) (b + 0xC));
        *(s16 *) (obj + 0xE4) = *(s16 *) (b + 0xE);
        *(f32 *) (obj + 0x178) = lbl_13_rodata_360[0];
        *(f32 *) (obj + 0x17C) = lbl_13_rodata_360[0];
        *(f32 *) (obj + 0x180) = *(f32 *) (b + 0x24);
        *(f32 *) (obj + 0x194) = *(f32 *) (b + 0x18);
        *(f32 *) (obj + 0x198) = *(f32 *) (b + 0x1C);
        *(f32 *) (obj + 0x19C) = *(f32 *) (b + 0x20);
        *(s16 *) (obj + 0x190) = *(s16 *) (b + 0x14);
        if (*(s32 *) (obj + 0x170) != 2) {
            if (*(s32 *) (obj + 0x170) < 2) {
                if (*(s32 *) (obj + 0x170) >= 1) {
                    for (i = 0; i < 4; i++) {
                        *(f32 *) (obj + 0x1B0 + i * 0xC) = lbl_13_rodata_2F8[i * 3];
                        *(f32 *) (obj + 0x1B4 + i * 0xC) = lbl_13_rodata_2F8[i * 3 + 1];
                        *(f32 *) (obj + 0x1B8 + i * 0xC) = lbl_13_rodata_2F8[i * 3 + 2];
                        *(u32 *) (obj + 0x1E0 + i * 0xC) = fn_80030E00(lbl_13_rodata_2C8[i * 3]);
                        *(u32 *) (obj + 0x1E4 + i * 0xC) = fn_80030E00(lbl_13_rodata_2C8[i * 3 + 1]);
                        *(u32 *) (obj + 0x1E8 + i * 0xC) = fn_80030E00(lbl_13_rodata_2C8[i * 3 + 2]);
                    }
                }
            }
        } else {
            *(f32 *) (obj + 0x1B0) = lbl_13_rodata_328[0];
            *(f32 *) (obj + 0x1B4) = lbl_13_rodata_328[1];
            *(f32 *) (obj + 0x1B8) = lbl_13_rodata_328[2];
            *(s32 *) (obj + 0x1D0) = 0;
            *(s32 *) (obj + 0x1D4) = 0;
            *(s32 *) (obj + 0x1D8) = 0;
            *(f32 *) (obj + 0x1BC) = lbl_13_rodata_328[3];
            *(f32 *) (obj + 0x1C0) = lbl_13_rodata_328[4];
            *(f32 *) (obj + 0x1C4) = lbl_13_rodata_328[5];
            *(s32 *) (obj + 0x1DC) = 0;
            *(s32 *) (obj + 0x1E0) = 0;
            *(s32 *) (obj + 0x1E4) = 0;
        }
        sp8.a = *(s32 *) ((u8 *) lbl_13_rodata_240 + 0);
        sp8.b = *(u16 *) ((u8 *) lbl_13_rodata_240 + 4);
        fn_800D335C(&sp10, obj + 0x188, obj, *(s16 *) (obj + 0x190), obj + 0x194, &sp8, 2, 1, lbl_13_rodata_3B8[0]);
        sp18.a = *(s32 *) (obj + 0x188);
        sp18.b = *(s32 *) (obj + 0x18C);
        fn_800D2EF8(&sp18, obj + 0x40);
        *(f32 *) (obj + 0x1A0) = lbl_13_rodata_35C[0];
    }
    return obj;
}
