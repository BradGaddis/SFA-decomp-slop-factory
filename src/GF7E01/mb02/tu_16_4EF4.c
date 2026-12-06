#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec;

typedef f32 A16[4] __attribute__((aligned(16)));

typedef struct {
    s32 unk00;
    f32 x, y, z;
    f32 unk10;
    u8 unk14[0xC];
    u8 unk20;
    u8 unk21[3];
    s32 unk24;
    u16 unk28;
    u8 unk2A;
    u8 unk2B;
} Eff;

void fn_8015D214(void *);
void fn_8015EA1C(void *, void *);
void fn_8015E8DC(void *, void *, f32);
void fn_8015E8A8(void *, void *, void *);
f32 fn_8015ECE4(void *);
void fn_800319F0(void *, void *, void *);
void fn_80031490(s32 *, s32 *, f32, f32, f32);
s32 fn_80031F94(f32, f32);
f32 fn_80066520(void *, void *, s32, s32);
f32 fn_800317AC(s32, f32, f32, f32);
void fn_800CC16C(void *, u32, s32, s32, f32);
void fn_8009145C(s32, void *, s32, s32, f32, f32);
void fn_80025494(void *);
f64 fn_801FFB30(f64);

void fn_16_53A0(u8 *, u8 *, void *, void *);
f32 fn_16_55B8(s8 *, void *, f32);

extern const f32 lbl_16_rodata_340;
extern const f32 lbl_16_rodata_344;
extern const f32 lbl_16_rodata_348;
extern const f32 lbl_16_rodata_34C;
extern const f32 lbl_16_rodata_350;
extern const f32 lbl_16_rodata_354;
extern const f32 lbl_16_rodata_360;
extern const f32 lbl_16_rodata_364;
extern const f32 lbl_80385B08;

void fn_16_4EF4(s8 *self, void *arg1, u32 arg2, f32 lim, f32 scale) {
    u32 hits;
    A16 acc;
    A16 clip;
    Vec tmp;
    Vec pos;
    Vec sep;
    u8 buf[0x38];
    f32 sum;
    f32 t;
    f32 b;
    f32 d;
    s32 i;
    s32 a;
    s32 c;
    s8 *p;

    sum = *(f32 *)(self + 0x1D0) + *(f32 *)(self + 0x1D4);
    t = (lbl_16_rodata_340 + (sum + *(f32 *)(self + 0x1D8) + *(f32 *)(self + 0x1DC)) / lbl_16_rodata_344) * scale;

    switch (*(s8 *)(self + 0x1E4)) {
    case 0:
        b = *(f32 *)(self + 0x1D8) + *(f32 *)(self + 0x1DC);
        if (sum > lim || b > lim) {
            if (sum > b) {
                *(s8 *)(self + 0x1E5) = 0;
            } else {
                *(s8 *)(self + 0x1E5) = 2;
            }
            p = self + *(s8 *)(self + 0x1E5) * 0x70 + 0x10;
            *(f32 *)(p + 0x34) = lbl_16_rodata_348;
            *(f32 *)(p + 0x40) = *(f32 *)(p + 0x20);
            *(f32 *)(p + 0x44) = *(f32 *)(p + 0x24);
            *(f32 *)(p + 0x48) = *(f32 *)(p + 0x28);
            self[*(s8 *)(self + 0x1E5) + 0x1E0] = 0;
            *(f32 *)(self + 0x1E8) = lbl_16_rodata_34C * scale;
            *(s8 *)(self + 0x1E4) = *(s8 *)(self + 0x1E4) + 1;
        }
        break;
    case 1:
        *(f32 *)(self + 0x1E8) = *(f32 *)(self + 0x1E8) - lbl_80385B08 * t;
        if (*(f32 *)(self + 0x1E8) <= lbl_16_rodata_348) {
            *(u8 *)(self + 0x1E5) = (*(u8 *)(self + 0x1E5) + 1) & 3;
            p = self + *(s8 *)(self + 0x1E5) * 0x70 + 0x10;
            *(f32 *)(p + 0x34) = lbl_16_rodata_348;
            *(f32 *)(p + 0x40) = *(f32 *)(p + 0x20);
            *(f32 *)(p + 0x44) = *(f32 *)(p + 0x24);
            *(f32 *)(p + 0x48) = *(f32 *)(p + 0x28);
            self[*(s8 *)(self + 0x1E5) + 0x1E0] = 0;
            *(s8 *)(self + 0x1E4) = *(s8 *)(self + 0x1E4) + 1;
        }
        break;
    case 2:
        if (self[*(s8 *)(self + 0x1E5) + 0x1E0] != 0) {
            self[0x1E4] = 0;
        }
        break;
    }

    fn_8015D214(*(void **)self);

    for (i = 0; i < 4; i++) {
        p = self + i * 0x70;
        fn_8015EA1C(p + 0x20, *(u8 **)(self + 4) + i * 0x30);
        fn_8015EA1C(acc, *(u8 **)(self + 4) + i * 0x30 + 0x10);
        fn_8015E8DC(clip, arg1, t);
        acc[0] = acc[0] + clip[0];
        acc[1] = acc[1] + clip[1];
        acc[2] = acc[2] + clip[2];
        if (*(s8 *)(self + i + 0x1E0) == 0) {
            *(s8 *)(self + i + 0x1E0) = fn_16_55B8(p + 0x10, acc, t);
            if (*(s8 *)(self + i + 0x1E0) != 0) {
                tmp.x = *(f32 *)(p + 0x60);
                tmp.y = *(f32 *)(p + 0x64) - lbl_16_rodata_350;
                tmp.z = *(f32 *)(p + 0x68);
                fn_800CC16C(&tmp, *(u32 *)(p + 0x7C), 0, 1, lbl_16_rodata_354);
                fn_8009145C(0x5E, p + 0x60, 0, 0, lbl_16_rodata_340, lbl_16_rodata_348);
            }
        } else {
            pos.x = *(f32 *)(p + 0x30);
            pos.y = *(f32 *)(p + 0x34);
            pos.z = *(f32 *)(p + 0x38);
            pos.y = lbl_16_rodata_350 + fn_80066520(&pos, buf, *(s32 *)(p + 0x10), 1);
            *(f32 *)(p + 0x34) = fn_800317AC(0x2F8, *(f32 *)(p + 0x34), pos.y, lbl_16_rodata_348);
            *(s32 *)(p + 0x7C) = *(s16 *)(buf + 6);
        }
        fn_8015E8A8(&sep, p + 0x30, p + 0x20);
        d = fn_8015ECE4(&sep);
        fn_800319F0(&hits, p + 0x74, &sep);
        fn_80031490((s32 *)(p + 0x6C), (s32 *)(p + 0x70), *(f32 *)(p + 0x3C),
                    *(f32 *)(p + 0x40), d);
        *(u32 *)(p + 0x6C) = (hits - *(u32 *)(p + 0x6C)) & 0xFFFF;
        *(s32 *)(p + 0x70) = -*(s32 *)(p + 0x70);
        fn_8015E8A8(acc, acc, p + 0x20);
        a = (u16)(fn_80031F94(acc[0], acc[2]) - *(u32 *)(p + 0x74));
        a = (a >= 0x8000) ? (0x10000 - a) : a;
        c = (u16)(*(s32 *)(p + 0x70) - 0x4000);
        c = (c >= 0x8000) ? (0x10000 - c) : c;
        *(f32 *)(self + i * 4 + 0x1D0) = (f32)(a + c);
    }
}

void fn_16_53A0(u8 *dst, u8 *src, void *arg2, void *arg3) {
    u32 hits;
    A16 ax;
    A16 tmp;
    Vec pos;
    Vec sep;
    u8 buf[0x40];
    f32 one;
    f32 five;
    f32 d;
    s32 i;
    u8 *p;

    *(void **)(dst + 0) = arg2;
    *(void **)(dst + 4) = src;
    fn_8015D214(*(void **)dst);
    one = lbl_16_rodata_340;
    five = lbl_16_rodata_350;
    p = dst;
    for (i = 0; i < 4; i++) {
        *(f32 *)(p + 0x3C) = *(f32 *)(*(u8 **)(dst + 4) + i * 0x30 + 0x1C);
        *(f32 *)(p + 0x40) = *(f32 *)(*(u8 **)(dst + 4) + i * 0x30 + 0x20);
        fn_8015EA1C(ax, *(u8 **)(dst + 4) + i * 0x30);
        fn_8015EA1C(tmp, *(u8 **)(dst + 4) + i * 0x30 + 0x10);
        *(void **)(p + 0x10) = arg3;
        *(f32 *)(p + 0x44) = one;
        *(f32 *)(p + 0x20) = ax[0];
        *(f32 *)(p + 0x24) = ax[1];
        *(f32 *)(p + 0x28) = ax[2];
        *(f32 *)(p + 0x30) = tmp[0];
        *(f32 *)(p + 0x34) = tmp[1];
        *(f32 *)(p + 0x38) = tmp[2];
        pos.x = tmp[0];
        pos.y = tmp[1];
        pos.z = tmp[2];
        pos.y = five + fn_80066520(&pos, buf, *(s32 *)(p + 0x10), 0x20);
        *(f32 *)(p + 0x60) = pos.x;
        *(f32 *)(p + 0x64) = pos.y;
        *(f32 *)(p + 0x68) = pos.z;
        *(f32 *)(p + 0x50) = pos.x;
        *(f32 *)(p + 0x54) = pos.y;
        *(f32 *)(p + 0x58) = pos.z;
        *(f32 *)(p + 0x30) = pos.x;
        *(f32 *)(p + 0x34) = pos.y;
        *(f32 *)(p + 0x38) = pos.z;
        *(s32 *)(p + 0x7C) = *(s16 *)(buf + 6);
        fn_8015E8A8(&sep, p + 0x30, p + 0x20);
        d = fn_8015ECE4(&sep);
        fn_800319F0(&hits, p + 0x74, &sep);
        fn_80031490((s32 *)(p + 0x6C), (s32 *)(p + 0x70), *(f32 *)(p + 0x3C),
                    *(f32 *)(p + 0x40), d);
        *(u32 *)(p + 0x6C) = (hits - *(u32 *)(p + 0x6C)) & 0xFFFF;
        *(s32 *)(p + 0x70) = -*(s32 *)(p + 0x70);
        *(u8 *)(dst + i + 0x1E0) = 1;
        p += 0x70;
    }
}

f32 fn_16_55B8(s8 *obj, void *arg1, f32 s2) {
    u8 buf[0x30];
    Eff eff;
    A16 v;
    f32 s1;
    Vec *src = arg1;

    if (*(f32 *)(obj + 0x34) >= lbl_16_rodata_340) {
        return lbl_16_rodata_340;
    }
    v[0] = src->x;
    v[1] = src->y;
    v[2] = src->z;
    v[1] = lbl_16_rodata_350 + fn_80066520(v, buf, *(s32 *)obj, 1);
    *(f32 *)(obj + 0x50) = v[0];
    *(f32 *)(obj + 0x54) = fn_800317AC(0x2F8, *(f32 *)(obj + 0x54), v[1], lbl_16_rodata_348);
    *(f32 *)(obj + 0x58) = v[2];
    *(s32 *)(obj + 0x6C) = *(s16 *)(buf + 6);
    *(f32 *)(obj + 0x34) = *(f32 *)(obj + 0x34) + s2 * lbl_80385B08;
    if (*(f32 *)(obj + 0x34) >= lbl_16_rodata_340) {
        *(f32 *)(obj + 0x34) = lbl_16_rodata_340;
        *(f32 *)(obj + 0x20) = *(f32 *)(obj + 0x50);
        *(f32 *)(obj + 0x24) = *(f32 *)(obj + 0x54);
        *(f32 *)(obj + 0x28) = *(f32 *)(obj + 0x58);
    } else {
        s1 = fn_801FFB30(lbl_16_rodata_360 * *(f32 *)(obj + 0x34) * lbl_16_rodata_34C);
        s2 = fn_801FFB30(lbl_16_rodata_360 * *(f32 *)(obj + 0x34));
        fn_8015E8A8(v, obj + 0x50, obj + 0x40);
    }
    v[0] = v[0] * s1;
    v[1] = v[1] * s1;
    v[2] = v[2] * s1;
    v[0] = v[0] + *(f32 *)(obj + 0x40);
    v[1] = v[1] + *(f32 *)(obj + 0x44);
    v[2] = v[2] + *(f32 *)(obj + 0x48);
    v[1] = v[1] + lbl_16_rodata_350 * s2;
    *(f32 *)(obj + 0x20) = v[0];
    *(f32 *)(obj + 0x24) = v[1];
    *(f32 *)(obj + 0x28) = v[2];
    eff.unk00 = 0;
    eff.unk24 = 0x50;
    eff.unk28 = 0x63;
    eff.unk2A = 5;
    eff.unk20 = 1;
    eff.x = v[0];
    eff.y = v[1];
    eff.z = v[2];
    eff.unk10 = lbl_16_rodata_364;
    fn_80025494(&eff);
    return lbl_16_rodata_348;
}
