#include "types.h"

typedef struct {
    f32 x, y, z;
} __attribute__((aligned(16))) Vec3;

typedef struct {
    s32 x, y, z;
} __attribute__((aligned(16))) Sph3;

extern u8 lbl_802B2900[];
extern const f32 lbl_12_rodata_AA0;
extern const f32 lbl_12_rodata_AA8;
extern const f32 lbl_12_rodata_AB4;
extern const f32 lbl_80385B08;
extern Vec3 lbl_12_data_950;
extern Vec3 lbl_12_data_960;

extern void fn_8003CFD0(void *, void *);
extern void fn_801243BC(void *);
extern void fn_8015D214(void *);
extern void fn_8015EA1C(Vec3 *, Vec3 *);
extern void fn_8001DA20(s32, void *);
extern void fn_80106CA8(void *);
extern void fn_8015E904(Vec3 *, Vec3 *);
extern void fn_8015E8A8(Vec3 *, Vec3 *, Vec3 *);
extern f32 fn_8015ECE4(void *);
extern void fn_8015E050(void);
extern void fn_8015EAE8(Vec3 *, Vec3 *);
extern void fn_80123F20(Sph3 *, Vec3 *);
extern void fn_8015D1C4(void);
extern void fn_8015D840(f32, f32, f32);
extern void fn_800FB880(void *);
extern void fn_8015D25C(void *);
extern void fn_8015D974(void *);
extern f32 fn_8015ECBC(Vec3 *, Vec3 *);
extern f32 fn_80028700(void *, void *, void *, s32);
extern void fn_800CF3D0(void *, s32, s32, void *, s32, f32);
extern void fn_8008C92C(void *, void *, void *, void *, s32, s32, s32, f32);

void fn_12_1A62C(u8 *arg0) {
    Vec3 sp80;
    Vec3 sp70;
    Vec3 sp60;
    Vec3 sp50;
    Vec3 sp40;
    Sph3 sp30;
    Vec3 sp20;
    Sph3 sp10;
    f32 f31;
    f32 var_f1;
    s32 d;
    s32 v;
    s32 r0;
    s32 clamp;

    if (*(u32 *) (*(u32 *) (arg0 + 0x10)) != *(u32 *) (arg0 + 0x15C)) {
        fn_8003CFD0(lbl_802B2900, arg0);
        return;
    }

    fn_801243BC(arg0 + 0x1F4);
    fn_8015D214(*(void **) (arg0 + 0x150));
    fn_8015EA1C(&sp70, &lbl_12_data_960);
    fn_8001DA20(0, &sp80);
    fn_80106CA8(&sp50);

    sp80.x += sp50.x;
    sp80.y += sp50.y;
    sp80.z += sp50.z;
    fn_8015E904(&sp50, &sp50);

    fn_8015E8A8(&sp60, &sp80, &sp70);
    f31 = fn_8015ECE4(&sp60);
    fn_8015E904(&sp60, &sp60);

    fn_8015D214(*(void **) (arg0 + 0x150));
    fn_8015E050();
    fn_8015EAE8(&sp60, &sp60);
    fn_80123F20(&sp30, &sp60);

    sp30.y = 0;
    sp30.z = 0;

    d = sp30.x - *(s32 *) (arg0 + 0x1A0);
    r0 = -0x100;
    if (d >= -0x100) {
        r0 = d;
    }
    if (r0 > 0x100) {
        clamp = 0x100;
    } else {
        clamp = -0x100;
        if (d >= -0x100) {
            clamp = d;
        }
    }

    v = *(s32 *) (arg0 + 0x90) + clamp;
    *(s32 *) (arg0 + 0x90) = v;

    r0 = -0x7FFF;
    if (v >= -0x7FFF) {
        r0 = v;
    }
    if (r0 > 0) {
        clamp = 0;
    } else {
        clamp = -0x7FFF;
        if (v >= -0x7FFF) {
            clamp = v;
        }
    }
    *(s32 *) (arg0 + 0x90) = clamp;

    *(f32 *) (arg0 + 0x80) = sp70.x;
    *(f32 *) (arg0 + 0x84) = sp70.y;
    *(f32 *) (arg0 + 0x88) = sp70.z;
    *(s32 *) (arg0 + 0x1A0) = *(s32 *) (arg0 + 0x90);
    *(s32 *) (arg0 + 0x1A4) = *(s32 *) (arg0 + 0x94);
    *(s32 *) (arg0 + 0x1A8) = *(s32 *) (arg0 + 0x98);

    fn_8015D1C4();
    fn_8015D840(lbl_12_data_960.x, lbl_12_data_960.y, lbl_12_data_960.z);

    sp10.x = *(s32 *) (arg0 + 0x90);
    sp10.y = *(s32 *) (arg0 + 0x94);
    sp10.z = *(s32 *) (arg0 + 0x98);
    fn_800FB880(&sp10);

    fn_8015D25C(arg0 + 0x40);
    fn_8015D214(*(void **) (arg0 + 0x150));
    fn_8015D974(arg0 + 0x40);
    fn_8015D25C(arg0 + 0x40);

    if (*(f32 *) (arg0 + 0x11C) > lbl_12_rodata_AA0) {
        *(f32 *) (arg0 + 0x11C) = *(f32 *) (arg0 + 0x11C) - lbl_80385B08;
    }

    fn_8015D214(arg0 + 0x40);
    fn_8015EAE8(&sp40, &lbl_12_data_950);
    fn_8015E904(&sp40, &sp40);

    var_f1 = fn_8015ECBC(&sp40, &sp50);
    if (var_f1 < lbl_12_rodata_AA0) {
        if (!(f31 > lbl_12_rodata_AB4)) {
            if (*(f32 *) (arg0 + 0x11C) == lbl_12_rodata_AA0) {
                fn_8015D214(arg0 + 0x40);
                fn_8015EAE8(&sp20, &lbl_12_data_950);
                sp20.x += sp70.x;
                sp20.y += sp70.y;
                sp20.z += sp70.z;
                *(f32 *) (arg0 + 0x11C) = fn_80028700(arg0, &sp20, &sp40, 0x34);
                fn_800CF3D0(arg0, 0x34, 0, &sp20, 1, lbl_12_rodata_AA8);
                var_f1 = fn_8015ECBC(&sp40, &sp50);
            }
        }
    }

    fn_8008C92C(arg0 + 0x80, arg0 + 0x1BC, arg0 + 0x1D4, arg0 + 0x1E0, 0, 6, 0, var_f1);
    fn_8001DA20(0, arg0 + 0x1B0);
}