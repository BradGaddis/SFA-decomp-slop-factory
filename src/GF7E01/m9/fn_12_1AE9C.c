#include "types.h"

typedef struct {
    f32 x, y, z;
} __attribute__((aligned(16))) Vec3;

typedef struct {
    s32 x, y, z;
} __attribute__((aligned(16))) Sph3;

typedef struct {
    s32 a, b;
} Pair;



extern f32 lbl_80385B08;
extern u8 lbl_80223CE8[];
extern u8 lbl_802B2900[];
extern const f32 lbl_12_rodata_AC8;
extern const f32 lbl_12_rodata_ACC;
extern const f32 lbl_12_rodata_AD0;
extern const f32 lbl_12_rodata_AD4;
extern const f32 lbl_12_rodata_AD8;
extern const f32 lbl_12_rodata_ADC;

extern void fn_8003CFD0(void *, void *);
extern s32 fn_800F9FC0(u8, s32 *, u8 *, s32, s32, f32);
extern void fn_800FA944(Vec3 *, u8 *, u8 *, u8 *, u8 *, f32);
extern void fn_800131C4(Vec3 *, Vec3 *, u8 *);
extern void fn_8015E874(void *, void *, Vec3 *);
extern void fn_8001DA20(s32, void *);
extern void fn_8015E8A8(Vec3 *, Vec3 *, Vec3 *);
extern f32 fn_8015ECE4(void *);
extern void fn_8015E904(Vec3 *, Vec3 *);
extern s32 fn_8001DB04(s32);
extern f32 fn_80026DFC(void *, void *, void *, s32, s32);
extern f32 fn_800284DC(void *, void *, void *, s32);
extern void fn_800CF3D0(void *, s32, s32, void *, s32, f32);
extern f32 fn_80124060(void *, void *, s32, f32);
extern f32 fn_80065284(void *, void *, void *, s32, f32);
extern void fn_80123F20(Sph3 *, Vec3 *);
extern void fn_8015E8DC(Vec3 *, Vec3 *, f32);
extern void fn_800D335C(void *, u32, u32, u32, void *, void *, u32, u32, f32);
extern void fn_8009145C(s32, void *, u32, u32, f32, f32);
extern void fn_8008C92C(void *, void *, void *, void *, s32, s32, s32);

void fn_12_1AE9C(u8 *arg0) {
    Vec3 sp90[4];
    Vec3 sp80;
    Vec3 sp70;
    Vec3 sp60;
    Vec3 sp50;
    Vec3 sp40;
    Sph3 sp30;
    s16 arr[6];
    Pair sp1C;
    Pair sp14;
    s32 v;
    u32 id;
    u8 *p;
    s32 r;

    v = *(u8 *) (arg0 + 0x25B);
    if (*(s32 *) (arg0 + 0x34) != 0) {
        *(f32 *) (arg0 + 0x280) += lbl_80385B08;
        if (*(f32 *) (arg0 + 0x280) >= lbl_12_rodata_AD0) {
            fn_8003CFD0(lbl_802B2900, arg0);
        }
        return;
    }
    if (*(s8 *) (arg0 + 0xFE) != 1) {
        goto tail;
    }
    if (fn_800F9FC0(*(u8 *) (arg0 + 0x259), &v, arg0 + 0x25C, 2, 1, *(f32 *) (arg0 + 0x254)) != 0) {
        *(s32 *) (arg0 + 0x34) += 1;
        *(f32 *) (arg0 + 0x280) = lbl_12_rodata_ACC;
    }
    *(u8 *) (arg0 + 0x25B) = v;
    p = *(u8 **) (arg0 + 0x260) + *(u8 *) (arg0 + 0x25B) * 0x44;
    fn_800FA944(&sp80, p, p + 0xC, p + 0x18, p + 0x24, *(f32 *) (arg0 + 0x25C));
    sp60.x = sp80.x;
    sp60.y = sp80.y;
    sp60.z = sp80.z;
    fn_800131C4(&sp60, &sp60, arg0 + 0x120);
    sp80.x = sp60.x;
    sp80.y = sp60.y;
    sp80.z = sp60.z;
    fn_8015E874(arg0 + 0x80, arg0 + 0x150, &sp80);
    *(f32 *) (arg0 + 0x11C) -= lbl_80385B08;
    if (*(f32 *) (arg0 + 0x11C) < lbl_12_rodata_ACC) {
        fn_8001DA20(0, &sp50);
        fn_8015E8A8(&sp70, &sp50, (Vec3 *) (arg0 + 0x80));
        fn_8015ECE4(&sp70);
        fn_8015E904(&sp70, &sp70);
        r = fn_8001DB04(0);
        if (r != 0) {
            *(f32 *) (arg0 + 0x11C) = fn_80026DFC(arg0, arg0 + 0x80, &sp70, 0x2C, r);
        } else {
            *(f32 *) (arg0 + 0x11C) = fn_800284DC(arg0, arg0 + 0x80, &sp70, 0x2C);
        }
        fn_800CF3D0(arg0, 0x2C, 0, arg0 + 0x80, 1, lbl_12_rodata_AC8);
    }
    fn_80124060(arg0, arg0 + 0x80, 0x40, *(f32 *) (lbl_80223CE8 + 0x478));
    fn_80065284(arg0 + 0x80, &sp90, arg0, 2, *(f32 *) (lbl_80223CE8 + 0x1138));
    if (*(s16 *) ((u8 *) &sp90 + 0) >= 0) {
        if (*(s8 *) (arg0 + 0x26D) == 0) {
            fn_8015E8A8(&sp40, (Vec3 *) (arg0 + 0x80), (Vec3 *) (arg0 + 0x170));
            fn_8015E904(&sp40, &sp40);
            fn_80123F20(&sp30, &sp40);
            arr[0] = (s16) *(u32 *) ((u8 *) &sp30 + 0);
            arr[1] = (s16) *(u32 *) ((u8 *) &sp30 + 4);
            arr[2] = (s16) *(u32 *) ((u8 *) &sp30 + 8);
            switch (*(s8 *) (arg0 + 0x26E)) {
            case 0:
                id = 0x252;
                fn_8015E8DC(&sp40, &sp40, lbl_12_rodata_AD4);
                break;
            case 1:
                id = 0x253;
                fn_8015E8DC(&sp40, &sp40, lbl_12_rodata_AD8);
                break;
            }
            fn_8015E874(&sp40, arg0 + 0x80, &sp40);
            fn_800D335C(&sp1C, 0, 0, id, &sp40, arr, 4, 1, lbl_12_rodata_ADC);
            *(u8 *) (arg0 + 0x26D) = 1;
            *(u8 *) (arg0 + 0x26E) += 1;
        }
    } else {
        *(u8 *) (arg0 + 0x26D) = 0;
    }
tail:
    *(f32 *) (arg0 + 0x170) = *(f32 *) (arg0 + 0x80);
    *(f32 *) (arg0 + 0x174) = *(f32 *) (arg0 + 0x84);
    *(f32 *) (arg0 + 0x178) = *(f32 *) (arg0 + 0x88);
    fn_8008C92C(arg0 + 0x80, arg0 + 0x230, arg0 + 0x248, arg0 + 0x220, 0, 6, 0);
    if (*(u16 *) (arg0 + 0x100) & 0x4000) {
        if (*(u16 *) (arg0 + 0x100) & 0x2000) {
            fn_800D335C(&sp14, 0, 0, 0x109, arg0 + 0x80, 0, 0, 1, lbl_12_rodata_AD0);
            fn_8009145C(0x39, arg0 + 0x80, 0, 0, lbl_12_rodata_AC8, lbl_12_rodata_ACC);
            *(u16 *) (arg0 + 0x100) &= ~0x2000;
            return;
        }
        *(s32 *) (arg0 + 0x34) += 1;
    }
}
