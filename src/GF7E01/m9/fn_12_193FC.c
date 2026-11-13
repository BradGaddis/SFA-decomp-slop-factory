#include "types.h"

/* ---- m9:fn_12_193FC  712 B  matched ---- */
typedef struct {
    f32 x, y, z;
} __attribute__((aligned(16))) Vec3;

typedef struct {
    s32 x, y, z;
} __attribute__((aligned(16))) Sph3;
typedef struct {
    s32 x, y, z;
} Raw3;

typedef struct {
    u32 a, b, c;
} UV3;

#define MAX(a, b) (((a) < (b)) ? (b) : (a))
#define MIN(a, b) (((a) > (b)) ? (b) : (a))

extern u8 lbl_802B2900[];
extern u8 lbl_80223CE8[];
extern UV3 lbl_8021D22C;
extern f32 lbl_12_rodata_A78;
extern const f32 lbl_12_rodata_A80;
extern const f32 lbl_12_rodata_A94;
extern const Vec3 lbl_12_data_940;

extern void fn_8003CFD0(void *, void *);
extern void fn_8001DA20(s32, void *);
extern void fn_8008C92C(void *, void *, void *, void *, s32, s32, s32);
extern void fn_8009145C(s32, void *, f32, f32, s32, s32);
extern void fn_800D335C(void *, s32, s32, s32, void *, s32, s32, s32, f32);
extern void fn_800131C4(void *, void *, void *);
extern void fn_80121C0C(void *, void *, s32);
extern void fn_80123974(void *, void *, u32);
extern void fn_80124060(void *, void *, s32, f32);
extern void fn_801243BC(void *);
extern void fn_80123F20(Sph3 *, const Vec3 *);
extern f32 fn_8015D214();
extern void fn_8015E050(void);
extern void fn_8015E8A8(Vec3 *, const Vec3 *, const Vec3 *);
extern void fn_8015E904(Vec3 *, const Vec3 *);
extern void fn_8015EA1C(Vec3 *, const Vec3 *);
extern void fn_8015EAE8(Vec3 *, Vec3 *);
extern f32 fn_8015ECE4();

void fn_12_193FC(u8 *self) {
    f32 hdr[2];
    u8 buf[0x30];
    Vec3 pos;
    Vec3 v;
    Vec3 dir;
    Sph3 sph;
    UV3 uv;
    s32 d;
    u16 flags;

    if (**(u32 **) (self + 0x10) != *(u32 *) (self + 0x15C)) {
        fn_8003CFD0(lbl_802B2900, self);
        return;
    }
    fn_801243BC(self + 0x1F8);
    fn_8015D214(*(void **) (self + 0x150));
    fn_8015EA1C(&v, &lbl_12_data_940);
    fn_8001DA20(0, &pos);
    fn_80124060(self, self + 0x80, 0x3F, *(f32 *) (lbl_80223CE8 + 0xED8));
    fn_8015E8A8(&dir, &pos, &v);
    fn_8015ECE4(&dir);
    fn_8015E904(&dir, &dir);
    fn_8015D214(*(void **) (self + 0x150));
    fn_8015E050();
    fn_8015EAE8(&dir, &dir);
    fn_80123F20(&sph, &dir);
    sph.x = 0;
    sph.z = 0;
    d = sph.y - *(s32 *) (self + 0x1A4);
    *(s32 *) (self + 0x94) = *(s32 *) (self + 0x94) + MIN(MAX(d, -0x50), 0x50);
    *(s32 *) (self + 0x90) = MIN(MAX(*(s32 *) (self + 0x90), -0x7FFF), 0);
    *(f32 *) (self + 0x80) = v.x;
    *(f32 *) (self + 0x84) = v.y;
    *(f32 *) (self + 0x88) = v.z;
    *(s32 *) (self + 0x1A0) = *(s32 *) (self + 0x90);
    *(s32 *) (self + 0x1A4) = *(s32 *) (self + 0x94);
    *(s32 *) (self + 0x1A8) = *(s32 *) (self + 0x98);
    fn_8008C92C(self + 0x80, self + 0x1D0, self + 0x1E8, self + 0x1C0, 0, 6, 0);
    flags = *(u16 *) (self + 0x100);
    if (flags & 0x4000) {
        if (flags & 0x2000) {
            fn_800D335C(&hdr, 0, 0, 0x230, self + 0x80, 0, 0, 1, lbl_12_rodata_A94);
            fn_8009145C(0x38, self + 0x80, lbl_12_rodata_A80, lbl_12_rodata_A78, 0, 0);
            uv = lbl_8021D22C;
            fn_80123974(&buf, *(u8 **) (self + 0x10) + 0x180, 5);
            fn_800131C4(&uv, &uv, &buf);
            fn_80121C0C(self + 0x70, &uv, 0x15);
            *(u16 *) (self + 0x100) &= ~0x2000;
            *(u16 *) (*(u32 *) (self + 0x10) + 0x100) |= 0x4000;
            *(s8 *) (*(u32 *) (self + 0x10) + 0xFE) = 2;
        } else {
            *(s32 *) (self + 0x158) = 1;
        }
    }
    fn_8001DA20(0, self + 0x1B0);
}

/* ---- m9:fn_12_196C4  4 B  matched (inter-unit padding, owns the gap) ---- */
void fn_12_196C4(void) {
}

/* ---- m9:fn_12_196C8  212 B  matched ---- */
extern f32 fn_80070990(u32, void *, f32);
extern void fn_80019BE0(f32);
extern void fn_80019A1C(s32);
extern void fn_80019C50(void *);
extern void fn_80019808(s32, void *, void *);
extern void fn_80124374(void *);
extern void fn_801621B0(u32, f32);
extern void fn_80124254(void);
extern void fn_800198B8(void);
extern void fn_80019B90(void);
extern f32 lbl_12_rodata_A84[];

void fn_12_196C8(u8 *arg0) {
    f32 t = fn_80070990(*(u32 *) (arg0 + 0xA8), arg0 + 0x40, lbl_12_rodata_A84[0]);
    f32 m = *(f32 *) (arg0 + 0x164);

    if (m < t) {
        t = m;
    }
    if (lbl_12_rodata_A78 != t) {
        fn_80019BE0(fn_8015D214(arg0 + 0x40));
        fn_80019A1C(0);
        if (lbl_12_rodata_A78 == *(f32 *) (arg0 + 0x1F8)) {
            fn_80019C50(arg0 + 0x1C0);
            fn_80019808(0, arg0 + 0x1E8, arg0 + 0x1D0);
        } else {
            fn_80124374(arg0 + 0x1F8);
        }
        fn_801621B0(*(u32 *) (arg0 + 0xA8), t);
        fn_80124254();
        fn_800198B8();
        fn_80019B90();
    }
}

/* ---- m9:fn_12_1979C  4 B  matched (inter-unit padding, owns the gap) ---- */
void fn_12_1979C(void) {
}

/* ---- m9:fn_12_197A0  addr 0x197A0  888 B  OPEN ---- */
extern Vec3 lbl_12_data_920;
extern const Vec3 lbl_12_data_930;
extern const f32 lbl_12_rodata_A98;
extern f32 lbl_80385B08;
extern void fn_80106CA8(Vec3 *);
extern void fn_8015D1C4(void);
extern void fn_8015D840(f32, f32, f32);
extern void fn_8015D25C(void *);
extern void fn_8015D974(void *);
extern f32 fn_8015ECBC(void *, void *);
extern f32 fn_80028700(void *, void *, void *, u32);
extern void fn_800CF3D0(void *, s32, s32, void *, f32, s32);
extern void fn_800FB880(void *);

void fn_12_197A0(u8 *self) {
    Vec3 pos;
    Vec3 v;
    Vec3 m;
    Vec3 dir;
    Vec3 tmp;
    Sph3 sph;
    Vec3 pos2;
    Raw3 vv;
    f32 f31;

    if (**(u32 **) (self + 0x10) != *(u32 *) (self + 0x15C)) {
        fn_8003CFD0(lbl_802B2900, self);
        return;
    }
    fn_801243BC(self + 0x1F8);
    fn_8015D214(*(void **) (self + 0x150));
    fn_8015EA1C(&v, &lbl_12_data_930);
    fn_8001DA20(0, &pos);
    fn_80106CA8(&dir);
    pos.x += dir.x;
    pos.y += dir.y;
    pos.z += dir.z;
    fn_8015E904(&dir, &dir);
    fn_8015E8A8(&m, &pos, &v);
    f31 = fn_8015ECE4(&m);
    fn_8015E904(&m, &m);
    fn_8015D214(*(void **) (self + 0x150));
    fn_8015E050();
    fn_8015EAE8(&m, &m);
    fn_80123F20(&sph, &m);
    sph.y = 0;
    sph.z = 0;
    {
        s32 d = sph.x - *(s32 *) (self + 0x1A0);

        *(s32 *) (self + 0x90) = *(s32 *) (self + 0x90) + MIN(MAX(d, -0x100), 0x100);
    }
    *(s32 *) (self + 0x90) = MIN(MAX(*(s32 *) (self + 0x90), -0x7FFF), 0);
    *(f32 *) (self + 0x80) = v.x;
    *(f32 *) (self + 0x84) = v.y;
    *(f32 *) (self + 0x88) = v.z;
    *(s32 *) (self + 0x1A0) = *(s32 *) (self + 0x90);
    *(s32 *) (self + 0x1A4) = *(s32 *) (self + 0x94);
    *(s32 *) (self + 0x1A8) = *(s32 *) (self + 0x98);
    fn_8015D1C4();
    fn_8015D840(((f32 *) &lbl_12_data_930)[0], ((f32 *) &lbl_12_data_930)[1],
                ((f32 *) &lbl_12_data_930)[2]);
    vv = *(Raw3 *) (self + 0x90);
    fn_800FB880(&vv);
    fn_8015D25C(self + 0x40);
    fn_8015D214(*(void **) (self + 0x150));
    fn_8015D974(self + 0x40);
    fn_8015D25C(self + 0x40);
    if (*(f32 *) (self + 0x11C) > lbl_12_rodata_A78) {
        *(f32 *) (self + 0x11C) -= lbl_80385B08;
    }
    fn_8015D214(self + 0x40);
    fn_8015EAE8(&tmp, &lbl_12_data_920);
    fn_8015E904(&tmp, &tmp);
    if (fn_8015ECBC(&tmp, &dir) < lbl_12_rodata_A78) {
        if (f31 <= lbl_12_rodata_A98 && *(f32 *) (self + 0x11C) <= lbl_12_rodata_A78) {
                fn_8015D214(self + 0x40);
                fn_8015EAE8(&pos2, &lbl_12_data_920);
                pos2.x += v.x;
                pos2.y += v.y;
                pos2.z += v.z;
                *(f32 *) (self + 0x11C) = fn_80028700(self, &pos2, &tmp, 0x31);
                fn_800CF3D0(self, 0x31, 0, &pos2, lbl_12_rodata_A80, 1);
        }
    }
    fn_8008C92C(self + 0x80, self + 0x1D0, self + 0x1E8, self + 0x1C0, 0, 6, 0);
    fn_8001DA20(0, self + 0x1B0);
}
