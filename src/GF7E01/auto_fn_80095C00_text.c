#include "types.h"

typedef struct {
    f32 x, y, z;
    f32 f0C;
    f32 f10, f14, f18;
    f32 f1C;
    f32 f20, f24;
    f32 f28, f2C;
    f32 f30, f34, f38;
    f32 f3C;
    f32 f40, f44, f48;
    f32 f4C;
    f32 f50, f54;
    f32 f58, f5C;
} Particle;

typedef struct {
    u32 a, b;
} W8;

extern f32 *lbl_80385190;
extern const f32 lbl_80388680;
extern const f32 lbl_80388684;
extern f64 lbl_80388688;
extern const f32 lbl_80388690;
extern const f32 lbl_80388694;
extern u8 lbl_802CD9C0[4800];

extern s32 fn_8015F1BC(f32, f32);
extern void fn_800139B8(f32 *, s16 *, s32, f32 *);
extern f32 fn_8015F068(u32);
extern f32 fn_8015EFD0(s32);
extern void fn_8015D1C4(void);
extern void fn_801723C0(u32, u32, u32, u32);
extern void fn_80177604(void);
extern void fn_801775E4(void);

extern f64 __frsqrte(f64);
extern f32 __fres(f32);

void fn_80095C00(f32 *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 farg0, f32 farg1, f32 farg2) {
    f32 mtx[12];
    f32 pos[3];
    s16 ang[3];
    Particle *e;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f8;
    f32 temp_f9;
    f32 temp_f9_2;
    f32 temp_f23;
    f32 temp_f24;
    f32 temp_f25;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f27_2;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    f32 var_f1;
    f32 var_f5;
    f64 var_f0;
    f64 var_f0_2;
    s32 i;
    u32 j;

    temp_f4 = lbl_80385190[0];
    temp_f5 = lbl_80385190[1];
    temp_f28 = arg0[0] - temp_f4;
    temp_f6 = lbl_80385190[2];
    temp_f7 = arg0[1] - temp_f5;
    temp_f29 = arg0[2] - temp_f6;
    temp_f9 = temp_f28 * temp_f28;
    temp_f8 = temp_f29 * temp_f29;
    temp_f9_2 = temp_f9 + temp_f8;
    temp_f3 = temp_f8 + ((temp_f7 * temp_f7) + temp_f9);
    temp_f27 = lbl_80388684 - ((farg0 * farg0) / temp_f3);
    pos[0] = (temp_f28 * temp_f27) + temp_f4;
    pos[1] = (temp_f7 * temp_f27) + temp_f5;
    pos[2] = (temp_f29 * temp_f27) + temp_f6;
    if (lbl_80388680 == temp_f9_2) {
        var_f0 = lbl_80388688;
    } else {
        var_f0 = (f64) temp_f9_2 * __frsqrte(temp_f9_2);
    }
    ang[0] = fn_8015F1BC(-temp_f7, (f32) var_f0);
    temp_f26 = __fres(farg0);
    ang[1] = fn_8015F1BC(temp_f28, temp_f29);
    ang[2] = 0;
    if (lbl_80388680 == temp_f27) {
        var_f0_2 = lbl_80388688;
    } else {
        var_f0_2 = (f64) temp_f27 * __frsqrte(temp_f27);
    }
    temp_f0 = (f32) var_f0_2;
    temp_f24 = farg0 * temp_f0;
    temp_f30 = farg1 / temp_f0;
    temp_f25 = farg2 / temp_f0;
    fn_800139B8(mtx, ang, 4, pos);
    temp_f27_2 = temp_f24 + temp_f30;
    temp_f28 = lbl_80388680;
    temp_f29 = lbl_80388684;
    temp_f30 = lbl_80388690;
    temp_f31 = lbl_80388694;
    i = 0;
    j = 0;
    e = (Particle *) lbl_802CD9C0;
    do {
        temp_f23 = fn_8015F068(j);
        temp_f1 = fn_8015EFD0(j);
        temp_f3 = (temp_f1 * mtx[0]) + (temp_f23 * mtx[3]);
        temp_f4 = (temp_f1 * mtx[1]) + (temp_f23 * mtx[4]);
        temp_f2 = (temp_f1 * mtx[2]) + (temp_f23 * mtx[5]);
        e->x = (temp_f3 * temp_f24) + mtx[9];
        e->y = (temp_f4 * temp_f24) + mtx[10];
        e->z = (temp_f2 * temp_f24) + mtx[11];
        temp_f7 = temp_f26 * ((arg2[0] * (e->x - arg0[0])) + (arg2[1] * (e->y - arg0[1])) + (arg2[2] * (e->z - arg0[2])));
        if (temp_f7 < temp_f28) {
            temp_f7 = temp_f28;
        }
        if (temp_f7 > temp_f29) {
            temp_f7 = temp_f29;
        }
        temp_f3 = temp_f30 * temp_f7;
        e->f1C = (arg3[3] * (temp_f29 - temp_f7)) + (arg1[3] * temp_f7);
        e->f10 = (arg1[0] * temp_f3) + arg3[0];
        e->f14 = (arg1[1] * temp_f3) + arg3[1];
        e->f18 = (arg1[2] * temp_f3) + arg3[2];
        if (e->f10 < temp_f28) {
            e->f10 = temp_f28;
        }
        if (e->f14 < temp_f28) {
            e->f14 = temp_f28;
        }
        if (e->f18 < temp_f28) {
            e->f18 = temp_f28;
        }
        temp_f6 = e->f10;
        var_f5 = lbl_80388680;
        if (temp_f6 > temp_f29) {
            var_f5 += temp_f6 - temp_f29;
        }
        if (e->f14 > temp_f29) {
            var_f5 += e->f14 - temp_f29;
        }
        if (e->f18 > temp_f29) {
            var_f5 += e->f18 - temp_f29;
        }
        if (e->f10 < temp_f29) {
            e->f10 += var_f5;
            if (e->f10 > temp_f29) {
                e->f10 = temp_f29;
            }
        }
        if (e->f14 < temp_f29) {
            e->f14 += var_f5;
            if (e->f14 > temp_f29) {
                e->f14 = temp_f29;
            }
        }
        if (e->f18 < temp_f29) {
            e->f18 += var_f5;
            if (e->f18 > temp_f29) {
                e->f18 = temp_f29;
            }
        }
        e->f20 = temp_f31;
        e->f24 = temp_f31;
        e->f30 = (temp_f3 * temp_f27_2) + mtx[9];
        e->f34 = (temp_f4 * temp_f27_2) + mtx[10];
        e->f38 = (temp_f2 * temp_f27_2) + mtx[11];
        e->f4C = temp_f28;
        e->f40 = (arg1[0] * temp_f3) + arg3[0];
        e->f44 = (arg1[1] * temp_f3) + arg3[1];
        e->f48 = (arg1[2] * temp_f3) + arg3[2];
        if (e->f40 < temp_f28) {
            e->f40 = temp_f28;
        }
        if (e->f44 < temp_f28) {
            e->f44 = temp_f28;
        }
        if (e->f48 < temp_f28) {
            e->f48 = temp_f28;
        }
        temp_f2_2 = e->f40;
        var_f1 = lbl_80388680;
        if (temp_f2_2 > temp_f29) {
            var_f1 += temp_f2_2 - temp_f29;
        }
        if (e->f44 > temp_f29) {
            var_f1 += e->f44 - temp_f29;
        }
        if (e->f48 > temp_f29) {
            var_f1 += e->f48 - temp_f29;
        }
        if (e->f40 < temp_f29) {
            e->f40 += var_f1;
            if (e->f40 > temp_f29) {
                e->f40 = temp_f29;
            }
        }
        if (e->f44 < temp_f29) {
            e->f44 += var_f1;
            if (e->f44 > temp_f29) {
                e->f44 = temp_f29;
            }
        }
        if (e->f48 < temp_f29) {
            e->f48 += var_f1;
            if (e->f48 > temp_f29) {
                e->f48 = temp_f29;
            }
        }
        e->f50 = temp_f31;
        i += 1;
        j += 0x555;
        e->f54 = temp_f31;
        e += 1;
    } while (i < 0x30);
    *(W8 *) ((u8 *) e + 0x00) = *(W8 *) (lbl_802CD9C0 + 0x00);
    *(u32 *) ((u8 *) e + 0x08) = *(u32 *) (lbl_802CD9C0 + 0x08);
    *(u32 *) ((u8 *) e + 0x0C) = *(u32 *) (lbl_802CD9C0 + 0x0C);
    *(W8 *) ((u8 *) e + 0x10) = *(W8 *) (lbl_802CD9C0 + 0x10);
    *(W8 *) ((u8 *) e + 0x18) = *(W8 *) (lbl_802CD9C0 + 0x18);
    *(f32 *) ((u8 *) e + 0x20) = *(f32 *) (lbl_802CD9C0 + 0x20);
    *(f32 *) ((u8 *) e + 0x24) = *(f32 *) (lbl_802CD9C0 + 0x24);
    *(W8 *) ((u8 *) e + 0x28) = *(W8 *) (lbl_802CD9C0 + 0x28);
    *(W8 *) ((u8 *) e + 0x30) = *(W8 *) (lbl_802CD9C0 + 0x30);
    *(u32 *) ((u8 *) e + 0x38) = *(u32 *) (lbl_802CD9C0 + 0x38);
    *(u32 *) ((u8 *) e + 0x3C) = *(u32 *) (lbl_802CD9C0 + 0x3C);
    *(W8 *) ((u8 *) e + 0x40) = *(W8 *) (lbl_802CD9C0 + 0x40);
    *(W8 *) ((u8 *) e + 0x48) = *(W8 *) (lbl_802CD9C0 + 0x48);
    *(f32 *) ((u8 *) e + 0x50) = *(f32 *) (lbl_802CD9C0 + 0x50);
    *(f32 *) ((u8 *) e + 0x54) = *(f32 *) (lbl_802CD9C0 + 0x54);
    *(W8 *) ((u8 *) e + 0x58) = *(W8 *) (lbl_802CD9C0 + 0x58);
    fn_8015D1C4();
    fn_801723C0((u32) lbl_802CD9C0, 0x62, 0x100001B5, 0x01000754);
    temp_f23 = temp_f24 - temp_f25;
    i = 0;
    j = 0;
    e = (Particle *) lbl_802CD9C0;
    do {
        temp_f24 = fn_8015F068(j);
        temp_f1 = fn_8015EFD0(j);
        temp_f3 = (temp_f1 * mtx[0]) + (temp_f24 * mtx[3]);
        temp_f4 = (temp_f1 * mtx[1]) + (temp_f24 * mtx[4]);
        temp_f2 = (temp_f1 * mtx[2]) + (temp_f24 * mtx[5]);
        e->f30 = (temp_f3 * temp_f23) + mtx[9];
        e->f34 = (temp_f4 * temp_f23) + mtx[10];
        e->f38 = (temp_f2 * temp_f23) + mtx[11];
        i += 1;
        j += 0x555;
        e += 1;
    } while (i < 0x30);
    *(W8 *) ((u8 *) e + 0x00) = *(W8 *) (lbl_802CD9C0 + 0x00);
    *(u32 *) ((u8 *) e + 0x08) = *(u32 *) (lbl_802CD9C0 + 0x08);
    *(u32 *) ((u8 *) e + 0x0C) = *(u32 *) (lbl_802CD9C0 + 0x0C);
    *(W8 *) ((u8 *) e + 0x10) = *(W8 *) (lbl_802CD9C0 + 0x10);
    *(W8 *) ((u8 *) e + 0x18) = *(W8 *) (lbl_802CD9C0 + 0x18);
    *(f32 *) ((u8 *) e + 0x20) = *(f32 *) (lbl_802CD9C0 + 0x20);
    *(f32 *) ((u8 *) e + 0x24) = *(f32 *) (lbl_802CD9C0 + 0x24);
    *(W8 *) ((u8 *) e + 0x28) = *(W8 *) (lbl_802CD9C0 + 0x28);
    *(W8 *) ((u8 *) e + 0x30) = *(W8 *) (lbl_802CD9C0 + 0x30);
    *(u32 *) ((u8 *) e + 0x38) = *(u32 *) (lbl_802CD9C0 + 0x38);
    *(u32 *) ((u8 *) e + 0x3C) = *(u32 *) (lbl_802CD9C0 + 0x3C);
    *(W8 *) ((u8 *) e + 0x40) = *(W8 *) (lbl_802CD9C0 + 0x40);
    *(W8 *) ((u8 *) e + 0x48) = *(W8 *) (lbl_802CD9C0 + 0x48);
    *(f32 *) ((u8 *) e + 0x50) = *(f32 *) (lbl_802CD9C0 + 0x50);
    *(f32 *) ((u8 *) e + 0x54) = *(f32 *) (lbl_802CD9C0 + 0x54);
    *(W8 *) ((u8 *) e + 0x58) = *(W8 *) (lbl_802CD9C0 + 0x58);
    fn_801723C0((u32) lbl_802CD9C0, 0x62, 0x100001B5, 0x01000754);
    fn_80177604();
    fn_801775E4();
}
