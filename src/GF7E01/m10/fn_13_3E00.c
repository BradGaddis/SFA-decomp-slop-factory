#include "types.h"

extern u8 lbl_13_bss_450[];
extern u8 lbl_802A3050[];
extern u8 lbl_802B2900[];
extern const f32 lbl_13_rodata_240[];
extern const f32 lbl_13_rodata_248[];
extern const f32 lbl_13_rodata_250[];
extern const f32 lbl_13_rodata_2C8[];
extern const f32 lbl_13_rodata_358[];
extern const f32 lbl_13_rodata_35C[];
extern const f32 lbl_13_rodata_360[];
extern const f32 lbl_13_rodata_364[];
extern const f32 lbl_13_rodata_368[];
extern const f32 lbl_13_rodata_36C[];
extern const f32 lbl_13_rodata_370[];
extern const f32 lbl_13_rodata_374[];
extern const f32 lbl_13_rodata_378[];
extern const f32 lbl_13_rodata_37C[];
extern const f32 lbl_13_rodata_380[];
extern const f32 lbl_13_rodata_384[];
extern const f32 lbl_13_rodata_388[];
extern const f32 lbl_13_rodata_390[];
extern const f32 lbl_13_rodata_398[];
extern const f32 lbl_13_rodata_3A0[];
extern const f32 lbl_13_rodata_3A4[];
extern const f32 lbl_13_rodata_3A8[];
extern const f32 lbl_13_rodata_3AC[];
extern const f32 lbl_13_rodata_3B0[];
extern const f32 lbl_13_rodata_3B4[];
extern const f32 lbl_13_rodata_3B8[];
extern const f32 lbl_13_rodata_3BC[];
extern const f32 lbl_13_rodata_3C0[];
extern s32 lbl_80385AF4[];
extern f32 lbl_80385AF8[];
extern f32 lbl_80385B08[];

extern void fn_8001FDE0(u8 *);
extern void fn_8003CFD0(u8 *, u8 *);
extern f32 fn_80020510(void *, void *);
extern void fn_80030D10(void *, s32, s32, f32);
extern u32 fn_80030E00(f32);
extern void fn_800319F0(void *, void *, void *);
extern s32 fn_80031934(s32, s32, s32, s32);
extern f32 fn_800317AC(s32, f32, f32, f32);
extern void fn_800D335C(void *, void *, u8 *, s32, void *, void *, u32, u32, f32);
extern void fn_800D1780(void *, u32, u32, u32, u32, s32);
extern void fn_800D32DC(void *, s32, f32, f32);
extern void fn_800D2EF8(void *, void *);
extern void fn_800D214C(void *, s32);
extern void fn_800D20C8(void *, s32);
extern void fn_800EFBD0(void *, u8, f32, f32);
extern void fn_800EFAA0(void *, u32, void *, void *);
extern void fn_800EF830(void *, s32, f32, f32);
extern void fn_80015884(void *, void *, void *);
extern f32 fn_13_2560(u8 *, void *, s32);
extern void fn_800CF3D0(u8 *, s32, void *, void *, s32, f32);
extern f32 fn_80065284(void *, void *, void *, s32, f32);
extern void fn_8009145C(s32, void *, u32, u32, f32, f32);
extern void fn_800FE83C(s32, s32, f32, f32, f32);
extern s32 fn_801F9500(void);
extern void fn_8015D214(void *);
extern void fn_8015E8A8(void *, void *, void *);
extern void fn_8015EA1C(void *, void *);
extern f32 fn_8015E8DC(void *, void *, f32);
extern void fn_8015E874(void *, void *, void *);
extern f32 fn_8015F068(s32);
extern void memcpy(void *, void *, u32);

typedef struct { f32 x, y, z, w; } V4;
typedef struct { u32 a, b; } P8;
typedef struct { u32 w[34]; } Blob78;
typedef struct { s32 a; u16 b; u16 _pad; } P20;
void fn_13_3E00(u8 *arg0) {
    u8  v120[0x78] __attribute__((aligned(16)));
    u8  vF0[0x30]  __attribute__((aligned(16)));
    V4  vE0, vD0;
    u8  vC0[16]    __attribute__((aligned(16)));
    V4  vA8;
    P8  vA0, v98, v90, v88, v80, v78, v70, v68, v60, v58, v50, v48, v40, v38, v30, v28;
    P20 v20;
    s32 v1C, v18, v14, v10;

    u8 *var_r31;
    f32 d;
    f32 lim;
    f32 dist;
    f32 t;
    f32 t3;
    f32 v;
    f32 t4;
    s32 temp_r0;
    s32 temp_r0_2;
    u32 *hp;
    u8 ok;
    void **r29;
    s32 i;

    var_r31 = *(u8 **) lbl_13_bss_450;
    if (var_r31 != NULL && *(u32 *) var_r31 == *(u32 *) (lbl_13_bss_450 + 4)) {
        var_r31 = *(u8 **) lbl_13_bss_450;
    } else {
        var_r31 = NULL;
    }
    if (var_r31 == NULL) {
        fn_8003CFD0(lbl_802B2900, arg0);
        return;
    }

    fn_8001FDE0(arg0);
    vD0.x = *(f32 *) (arg0 + 0x160);
    vD0.y = *(f32 *) (arg0 + 0x164);
    vD0.z = *(f32 *) (arg0 + 0x168);
    fn_8015E8A8(&vE0.x, var_r31 + 0x80, arg0 + 0x110);
    *(f32 *) (arg0 + 0x110) = *(f32 *) (var_r31 + 0x80);
    *(f32 *) (arg0 + 0x114) = *(f32 *) (var_r31 + 0x84);
    *(f32 *) (arg0 + 0x118) = *(f32 *) (var_r31 + 0x88);
    lim = lbl_13_rodata_3A0[0] / lbl_80385AF8[0];
    fn_8015E8A8(&vA8.x, &vE0.x, arg0 + 0x100);
    d = fn_80020510(&vA8.x, &vA8.x);
    if (d > lim) {
        d = lim;
    }
    t3 = vA8.x * d;
    vA8.x = t3;
    vA8.y *= d;
    vA8.z *= d;
    *(f32 *) (arg0 + 0x100) = *(f32 *) (arg0 + 0x100) + t3;
    *(f32 *) (arg0 + 0x104) = *(f32 *) (arg0 + 0x104) + vA8.y;
    *(f32 *) (arg0 + 0x108) = *(f32 *) (arg0 + 0x108) + vA8.z;
    *(f32 *) (arg0 + 0x160) = *(f32 *) (arg0 + 0x160) + *(f32 *) (arg0 + 0x100);
    *(f32 *) (arg0 + 0x164) = *(f32 *) (arg0 + 0x164) + *(f32 *) (arg0 + 0x104);
    *(f32 *) (arg0 + 0x168) = *(f32 *) (arg0 + 0x168) + *(f32 *) (arg0 + 0x108);
    fn_8015D214(var_r31 + 0x40);
    fn_80030D10(&vE0.x, *(s16 *) (arg0 + 0x12C), *(s16 *) (arg0 + 0x12E), *(f32 *) (arg0 + 0x130));
    fn_8015EA1C(&vE0.x, &vE0.x);
    vE0.x = vE0.x - *(f32 *) (arg0 + 0x160);
    vE0.y = vE0.y - *(f32 *) (arg0 + 0x164);
    vE0.z = vE0.z - *(f32 *) (arg0 + 0x168);
    /* add `extern f32 fn_80020510(s32);` at file scope if retail shows a bare `bl` with no conversion */
    dist = fn_80020510(&vE0.x, &vE0.x);
    lim = dist * lbl_13_rodata_3A4[0];
    if (lim > *(f32 *) (arg0 + 0x15C) * lbl_80385B08[0]) {
        lim = *(f32 *) (arg0 + 0x15C) * lbl_80385B08[0];
    }
    fn_8015E8DC(&vE0.x, &vE0.x, lim);
    *(f32 *) (arg0 + 0x160) = *(f32 *) (arg0 + 0x160) + vE0.x;
    *(f32 *) (arg0 + 0x164) = *(f32 *) (arg0 + 0x164) + vE0.y;
    *(f32 *) (arg0 + 0x168) = *(f32 *) (arg0 + 0x168) + vE0.z;
    *(s16 *) (arg0 + 0x134) = *(s16 *) (arg0 + 0x134) + *(s16 *) (arg0 + 0x13A);
    *(s16 *) (arg0 + 0x136) = *(s16 *) (arg0 + 0x136) + *(s16 *) (arg0 + 0x13C);
    *(s16 *) (arg0 + 0x138) = *(s16 *) (arg0 + 0x138) + *(s16 *) (arg0 + 0x13E);
    vE0.x = *(f32 *) (arg0 + 0x16C) * fn_8015F068(*(s16 *) (arg0 + 0x134));
    vE0.y = *(f32 *) (arg0 + 0x16C) * fn_8015F068(*(s16 *) (arg0 + 0x136));
    vE0.z = *(f32 *) (arg0 + 0x16C) * fn_8015F068(*(s16 *) (arg0 + 0x138));
    fn_8015E874(arg0 + 0x80, arg0 + 0x160, &vE0.x);

    temp_r0 = *(s32 *) (arg0 + 0x34);
    if (temp_r0 == 2) {
        goto state2;
    }
    if (!(temp_r0 < 2)) {
        goto chk5;
    }
    if (temp_r0 == 0) {
        goto state0;
    }
    if (temp_r0 >= 0) {
        goto state1;
    }
    goto tail;

chk5:
    if (temp_r0 >= 5) {
        goto tail;
    }
    goto state3;

state0:
    v = lbl_13_rodata_35C[0];
    if (dist < lbl_13_rodata_3A8[0]) {
        *(f32 *) (arg0 + 0x15C) = *lbl_13_rodata_3AC;
        *(u8 *) (arg0 + 0x174) = 1;
        *(s32 *) (arg0 + 0x34) = *(s32 *) (arg0 + 0x34) + 1;
    }
    goto tail;

state1:
    v = lbl_13_rodata_35C[0];
    *(f32 *) (arg0 + 0x154) = *(f32 *) (arg0 + 0x154) - lbl_80385B08[0];
    t3 = *(f32 *) (arg0 + 0x1A0);
    if (t3 > lbl_13_rodata_360[0]) {
        *(f32 *) (arg0 + 0x1A0) = t3 - (lbl_80385B08[0] / lbl_13_rodata_384[0]);
        if (*(f32 *) (arg0 + 0x1A0) < lbl_13_rodata_360[0]) {
            *(f32 *) (arg0 + 0x1A0) = lbl_13_rodata_360[0];
        }
        v98.a = *(s32 *) (arg0 + 0x188);
        v98.b = *(s32 *) (arg0 + 0x18C);
        fn_800D1780(&v98.a, 0xFF, 0xFF, 0xFF, (s32) (lbl_13_rodata_3B0[0] * *(f32 *) (arg0 + 0x1A0)), 1);
    }
    if (*(s16 *) (arg0 + 0xF6) == 0x6D) {
        goto block46;
    }
    if (!(*(f32 *) (arg0 + 0x154) <= lbl_13_rodata_388[0])) {
        goto block46;
    }
    if (*(s8 *) (arg0 + 0x175) == 0) {
        *(u8 *) (arg0 + 0x175) = 1;
        vA0.a = 0;
        switch (vA0.a) {
        case 0:
            vA0.b = -1;
            break;
        }
        fn_800D335C(&v90, &vA0.a, arg0, 0x24A, arg0 + 0x178, 0, 0, 1,
                    (f32) *(s16 *) (lbl_802A3050 + *(s16 *) (arg0 + 0xF6) * 0x28 + 0x24) / lbl_13_rodata_398[0]);
        v88.a = vA0.a;
        v88.b = vA0.b;
        fn_800D2EF8(&v88.a, arg0 + 0x40);
        v80.a = vA0.a;
        v80.b = vA0.b;
        fn_800D32DC(&v80.a, 0, *(f32 *) (arg0 + 0x154), lbl_13_rodata_370[0] + *(f32 *) (arg0 + 0x154));
        v78.a = vA0.a;
        v78.b = vA0.b;
        fn_800D20C8(&v78.a, 1);
    }
    if (*(s32 *) (arg0 + 0xA8) != 0x60A) {
        goto block46;
    }
    *(f32 *) (arg0 + 0x184) = *(f32 *) (arg0 + 0x184) - lbl_80385B08[0];
    if (!(*(f32 *) (arg0 + 0x184) < lbl_13_rodata_360[0])) {
        goto block46;
    }
    *(f32 *) (arg0 + 0x184) = *(f32 *) (arg0 + 0x184)
        + (lbl_13_rodata_36C[0] + (lbl_13_rodata_370[0] * (f32) fn_801F9500()) / lbl_13_rodata_374[0]);
    v38.a = 0;
    switch (v38.a) {
    case 0:
        v38.b = (u32) -1;
        break;
    }
    fn_800D335C(&v48, &v38.a, arg0, 0x2A0, arg0 + 0x178, 0, 0, 1, lbl_13_rodata_35C[0]);
    hp = (u32 *) v38.a;
    ok = 0;
    if (hp == NULL) {
        goto hchk1;
    }
    if (*hp != v38.b) {
        goto hchk1;
    }
    ok = 1;
hchk1:
    if (ok == 0) {
        goto block46;
    }
    v50 = v38;
    fn_800D32DC(&v50.a, 1, lbl_13_rodata_360[0], lbl_13_rodata_378[0]);
    v58 = v38;
    fn_800D214C(&v58.a, 0);
    v60 = v38;
    fn_800D2EF8(&v60.a, arg0 + 0x40);
    v40.a = *(s32 *) (lbl_13_rodata_248 + 0);
    v40.b = *(s32 *) (lbl_13_rodata_248 + 1);
    *(Blob78 *)((u8 *)v120 + 4) = *(Blob78 *)lbl_13_rodata_250;
    hp = (u32 *) v38.a;
    ok = 0;
    if (hp == NULL) {
        goto hchk2;
    }
    if (*hp != v38.b) {
        goto hchk2;
    }
    ok = 1;
hchk2:
    if (ok == 0) {
        hp = NULL;
    }
    r29 = *(void ***) ((u8 *) hp + 0x1D8);
    fn_800EFBD0(r29, 3, lbl_13_rodata_37C[0], lbl_13_rodata_380[0]);
    fn_800EFAA0(r29, 2, &v40.a, ((u8*)v120 + 4));
    fn_800EF830(r29, 0xA, lbl_13_rodata_384[0], lbl_13_rodata_388[0]);
    (*(void (**)(void *, s32, s32, s32, s32)) (*(u32 *) r29 + 0x1C))(r29, 0x80, 0xA0, 0xFF, 0xFF);

block46:
    if (*(f32 *) (arg0 + 0x154) <= lbl_13_rodata_360[0]) {
        fn_80015884(vC0, arg0 + 0x178, arg0 + 0x40);
        *(f32 *) (arg0 + 0x154) = fn_13_2560(arg0, vC0, *(s16 *) (arg0 + 0xF6));
        fn_800CF3D0(arg0, *(s16 *) (arg0 + 0xF6), arg0 + 0x40, arg0 + 0x178, 1, lbl_13_rodata_35C[0]);
        *(s16 *) (arg0 + 0x158) = *(s16 *) (arg0 + 0x158) - 1;
        if (*(s16 *) (arg0 + 0x158) <= 0) {
            *(u8 *) (arg0 + 0x175) = 0;
            *(s32 *) (arg0 + 0x34) = *(s32 *) (arg0 + 0x34) + 1;
        }
    }
    temp_r0_2 = *(s32 *) (arg0 + 0x170);
    if (temp_r0_2 == 2) {
        goto tail;
    }
    if (temp_r0_2 >= 2) {
        goto tail;
    }
    if (temp_r0_2 >= 1) {
        *(u32 *) (arg0 + 0x1E0) = fn_80031934(*(u32 *) (arg0 + 0x1E0), fn_80030E00(lbl_13_rodata_364[0]), 0x1AE, 0);
        *(u32 *) (arg0 + 0x1EC) = fn_80031934(*(u32 *) (arg0 + 0x1EC), fn_80030E00(lbl_13_rodata_364[0]), 0x1AE, 0);
        *(u32 *) (arg0 + 0x1F8) = fn_80031934(*(u32 *) (arg0 + 0x1F8), fn_80030E00(lbl_13_rodata_368[0]), 0x1AE, 0);
        *(u32 *) (arg0 + 0x204) = fn_80031934(*(u32 *) (arg0 + 0x204), fn_80030E00(lbl_13_rodata_368[0]), 0x1AE, 0);
        *(f32 *) (arg0 + 0x210) = fn_800317AC(0x1AE, *(f32 *) (arg0 + 0x210), lbl_13_rodata_35C[0], lbl_13_rodata_360[0]);
    }
    goto tail;

state2:
    v = lbl_13_rodata_35C[0];
    *(f32 *) (arg0 + 0x154) = *(f32 *) (arg0 + 0x154) - lbl_80385B08[0];
    if (!(*(f32 *) (arg0 + 0x154) <= lbl_13_rodata_360[0])) {
        goto tail;
    }
    *(f32 *) (arg0 + 0x15C) = lbl_13_rodata_3B4[0];
    v20.a = *(s32 *) (lbl_13_rodata_240 + 0);
    v20.b = *(u16 *) (lbl_13_rodata_240 + 1);
    fn_800D335C(&v28, arg0 + 0x188, arg0, *(s16 *) (arg0 + 0x190), arg0 + 0x194, &v20.a, 2, 1, lbl_13_rodata_3B8[0]);
    v30.a = *(s32 *) (arg0 + 0x188);
    v30.b = *(s32 *) (arg0 + 0x18C);
    fn_800D2EF8(&v30.a, arg0 + 0x40);
    *(f32 *) (arg0 + 0x1A0) = lbl_13_rodata_35C[0];
    *(s32 *) (arg0 + 0x34) = *(s32 *) (arg0 + 0x34) + 1;
    goto tail;

state3:
    temp_r0_2 = *(s32 *) (arg0 + 0x170);
    if (temp_r0_2 == 2) {
        goto block63;
    }
    if (temp_r0_2 >= 2) {
        goto block63;
    }
    if (temp_r0_2 >= 1) {
        f32 *src = (f32 *) lbl_13_rodata_2C8;
        u8 *dst = arg0;
        for (i = 0; i < 4; i++) {
            *(u32 *) (dst + 0x1E0) = fn_80031934(*(u32 *) (dst + 0x1E0), fn_80030E00(-src[0]), 0x1AE, 0);
            src += 3;
            dst += 0xC;
        }
        *(f32 *) (arg0 + 0x210) = fn_800317AC(0x1AE, *(f32 *) (arg0 + 0x210), lbl_13_rodata_360[0], lbl_13_rodata_360[0]);
    }
block63:
    v = lbl_13_rodata_360[0];
    t3 = *(f32 *) (arg0 + 0x1A0);
    if (t3 < lbl_13_rodata_35C[0]) {
        *(f32 *) (arg0 + 0x1A0) = t3 + (lbl_80385B08[0] / lbl_13_rodata_384[0]);
        if (*(f32 *) (arg0 + 0x1A0) > lbl_13_rodata_35C[0]) {
            *(f32 *) (arg0 + 0x1A0) = lbl_13_rodata_35C[0];
        }
        v70.a = *(s32 *) (arg0 + 0x188);
        v70.b = *(s32 *) (arg0 + 0x18C);
        fn_800D1780(&v70.a, 0xFF, 0xFF, 0xFF, (s32) (lbl_13_rodata_3B0[0] * *(f32 *) (arg0 + 0x1A0)), -1);
    }
    if (*(s16 *) (arg0 + 0x12E) < 0x3E00) {
        *(s16 *) (arg0 + 0x12E) = *(s16 *) (arg0 + 0x12E) + (0xBB8 / lbl_80385AF4[0]);
    }
    t4 = *(f32 *) (arg0 + 0x130);
    if (t4 < lbl_13_rodata_3BC[0]) {
        *(f32 *) (arg0 + 0x130) = lbl_13_rodata_3C0[0] * lbl_80385B08[0] + t4;
        if (*(f32 *) (arg0 + 0x130) > lbl_13_rodata_398[0]) {
            *(s32 *) (arg0 + 0x34) = 4;
        }
    } else {
        fn_8003CFD0(lbl_802B2900, arg0);
        return;
    }
    goto tail;

tail:
    if (*(s32 *) (arg0 + 0x170) == 2) {
        *(u32 *) (arg0 + 0x1EC) = *(u32 *) (arg0 + 0x1EC) + (0x8000 / lbl_80385AF4[0]);
        fn_8015F068(*(s32 *) (arg0 + 0x1EC));
        *(s32 *) (arg0 + 0x1D4) = *(s32 *) (arg0 + 0x1D4) + (0x5555 / lbl_80385AF4[0]);
        *(u32 *) (arg0 + 0x1E0) = *(u32 *) (arg0 + 0x1E0) - (0x5555 / lbl_80385AF4[0]);
        *(s32 *) (arg0 + 0x1D0) = (s32) (lbl_13_rodata_358[0] * fn_8015F068(*(s32 *) (arg0 + 0x1EC) * 2));
        *(s32 *) (arg0 + 0x1D8) = *(s32 *) (arg0 + 0x1D8) + (0x5555 / lbl_80385AF4[0]);
        *(s32 *) (arg0 + 0x1DC) = (s32) (lbl_13_rodata_358[0] * fn_8015F068(*(s32 *) (arg0 + 0x1EC) * 2));
        *(s32 *) (arg0 + 0x1E4) = *(s32 *) (arg0 + 0x1E4) + (0x5555 / lbl_80385AF4[0]);
    }
    if (*(s8 *) (arg0 + 0x174) != 0) {
        if (fn_80065284(arg0 + 0x80, vF0, arg0, 1, *(f32 *) (arg0 + 0x9C)) > lbl_13_rodata_360[0]) {
            *(u16 *) (arg0 + 0xE2) = 1;
            *(s16 *) (arg0 + 0xDE) = 0;
        }
    }
    *(f32 *) (arg0 + 0x1A4) = fn_800317AC(0x1AE, *(f32 *) (arg0 + 0x1A4), v, lbl_13_rodata_360[0]);
    t = *(f32 *) (arg0 + 0x1A4);
    t3 = lbl_13_rodata_35C[0] - t;
    if (t3 > lbl_13_rodata_360[0]) {
        fn_8015E8A8(&vD0.x, arg0 + 0x160, &vD0.x);
        fn_800319F0(&v1C, &v18, &vD0.x);
        v1C = (s32) ((f32) v1C * t3);
        v18 = (s32) ((f32) v18 * t3);
    } else {
        v1C = 0;
        v18 = 0;
    }
    if (t > lbl_13_rodata_360[0]) {
        fn_8015E8A8(&vE0.x, var_r31 + 0x80, arg0 + 0x160);
        fn_800319F0(&v14, &v10, &vE0.x);
        v14 = (s32) ((f32) v14 * t);
        v10 = (s32) ((f32) v10 * t);
    } else {
        v14 = 0;
        v10 = 0;
    }
    v1C = v1C + v14;
    v18 = v18 + v10;
    *(s32 *) (arg0 + 0x90) = v1C;
    *(s32 *) (arg0 + 0x94) = v18;
    if (*(s16 *) (arg0 + 0xDE) <= 0) {
        fn_800D335C(&v68, 0, 0, 0x230, arg0 + 0x80, 0, 0, 1, lbl_13_rodata_35C[0]);
        fn_8009145C(0x38, arg0 + 0x80, 0, 0, lbl_13_rodata_35C[0], lbl_13_rodata_360[0]);
        fn_8003CFD0(lbl_802B2900, arg0);
        return;
    }
    if (*(u16 *) (arg0 + 0xE2) != 0) {
        fn_8009145C(0x36, arg0 + 0x80, 0, 0, lbl_13_rodata_35C[0], lbl_13_rodata_360[0]);
        *(u16 *) (arg0 + 0xE2) = 0;
    }
    if (*(s32 *) (arg0 + 0x34) < 4) {
        fn_800FE83C(0, 2, *(f32 *) (arg0 + 0x80), *(f32 *) (arg0 + 0x84), *(f32 *) (arg0 + 0x88));
    }
}
