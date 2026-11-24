#include "types.h"

typedef struct {
    f32 x, y, z, w;
} Vec4;

typedef struct {
    f32 x, y, z;
} Vec;

typedef struct {
    f32 x, y, z;
    u16 a8;
    u16 id;
    u16 f10;
    u16 flags;
} Rec;

typedef struct {
    u8 top : 1;
    u8 rest : 7;
} Bits;

extern u8 lbl_16_data_0[];
extern u8 lbl_16_bss_260[];
extern Vec4 lbl_16_rodata_70[];
extern f32 lbl_16_rodata_148[];
extern Rec lbl_16_rodata_150[];
extern Vec lbl_80223470;
extern Vec lbl_80223480;
extern const f32 lbl_16_rodata_23C;
extern const f32 lbl_16_rodata_244;
extern const f32 lbl_16_rodata_27C;
extern const f32 lbl_16_rodata_2DC;
extern const f32 lbl_16_rodata_338;
extern Vec lbl_802A2B50;
extern u8 lbl_802B2900[];
extern u8 lbl_80385C90;
extern u8 *lbl_80386450;

extern void *fn_8003D1D4(void *, void *, s32, s32);
extern void fn_8002010C(void *, s32, s32);
extern s32 fn_80067D2C(u32, void *, s32, void *, u32);
extern void fn_8001F4C0(void *, s32);
extern void fn_8015D1C4();
extern void fn_8015D484(s32);
extern void fn_8015EAE8(void *, void *);
extern void fn_80032044(void *, void *, void *);
extern void fn_16_53A0(void *, void *, void *, void *);
extern void fn_16_22D0(void *, s32);
extern void fn_16_1040(void *);
extern void fn_16_1E70();
extern void fn_16_1E78();
extern void fn_16_1F1C();
extern void fn_16_20D8();
extern void fn_16_18A4();
extern void fn_16_14B4();
extern void fn_16_1B9C();
extern void fn_16_260C();
extern void fn_16_24C8();

#define MAKE_SUB(dst, par, idx, post) do { \
    dst = fn_8003D1D4(lbl_802B2900, (par), -1, 0x400); \
    if (dst != 0) { \
        fn_8002010C(dst, 2, lbl_16_rodata_150[idx].id); \
        *(f32 *)(dst + 0x80) = lbl_16_rodata_150[idx].x; \
        *(f32 *)(dst + 0x84) = lbl_16_rodata_150[idx].y; \
        *(f32 *)(dst + 0x88) = lbl_16_rodata_150[idx].z; \
        *(u32 *)(dst + 0xA8) = lbl_16_rodata_150[idx].a8; \
        *(s16 *)(dst + 0xDC) = fn_80067D2C(lbl_16_rodata_150[idx].f10, dst, 0, \
                                           dst + 0x40, lbl_16_rodata_150[idx].flags | 0x1000); \
        *(u16 *)(dst + 0xC8) |= 0x2000; \
        *(void **)(dst + 0xC4) = fn_16_1E70; \
        *(void **)(dst + 0xE0) = (par); \
        if ((par) != 0) { \
            *(u32 *)(dst + 0xE4) = *(u32 *)(par); \
        } \
        ((Bits *)(dst + 0xB0))->top = 1; \
        post; \
    } \
} while (0)

void fn_16_433C(u8 *arg0, Vec *pos) {
    u8 *self;
    u8 *child;
    u8 *q;
    f32 *rp;
    u32 idx;
    f32 f;
    s32 i;
    s32 j;
    Vec v;
    f32 fy;
    f32 fz;
    u8 *const data = lbl_16_data_0;

    idx = lbl_80385C90;
    f = lbl_16_rodata_70[idx].x;
    fy = lbl_16_rodata_70[idx].y;
    fz = lbl_16_rodata_70[idx].z;
    *(f32 *)(data + 0x234) = f;
    *(f32 *)(data + 0x220) = fy;
    *(f32 *)(data + 0x224) = fz;

    self = arg0;
    fn_8002010C(self, 4, -1);
    *(s16 *)(self + 0xE4) = 0xB;
    *(u8 *)(self + 0xAC) = 2;
    *(void **)(self + 0x20) = fn_16_260C;
    *(void **)(self + 0x2C) = fn_16_24C8;
    *(u32 *)(self + 0x24) = 0;
    *(s16 *)(self + 0x3CC) = fn_80067D2C(0x1F4, self, 0, self + 0x40, 0x100D);
    *(u16 *)(self + 0xC8) |= 0x2100;
    *(void **)(self + 0xC4) = fn_16_1E70;
    fn_8001F4C0(self, (u16) * (s16 *)(data + 0x240));

    *(f32 *)(self + 0x80) = pos->x;
    *(f32 *)(self + 0x84) = pos->y;
    *(f32 *)(self + 0x88) = pos->z;
    *(f32 *)(self + 0x314) = lbl_16_rodata_27C;
    *(f32 *)(self + 0x84) = lbl_16_rodata_2DC;
    f = lbl_80223470.x;
    fy = lbl_80223470.y;
    fz = lbl_80223470.z;
    *(f32 *)(self + 0x300) = f;
    *(f32 *)(self + 0x304) = fy;
    *(f32 *)(self + 0x308) = fz;
    *(f32 *)(self + 0x3C0) = f;
    *(f32 *)(self + 0x3C4) = fy;
    *(f32 *)(self + 0x3C8) = fz;
    fn_8015D1C4();
    fn_8015D484(*(u32 *)(self + 0x94));

    f = lbl_80223480.x;
    fy = lbl_80223480.y;
    fz = lbl_80223480.z;
    *(f32 *)(self + 0x2F0) = f;
    *(f32 *)(self + 0x2F4) = fy;
    *(f32 *)(self + 0x2F8) = fz;
    *(f32 *)(self + 0x3B0) = lbl_16_rodata_244;
    *(f32 *)(self + 0x3AC) = lbl_16_rodata_244;
    *(f32 *)(self + 0x3D4) = lbl_16_rodata_338;
    fn_80032044(self + 0x40, self + 0x300, self + 0x2F0);

    *(f32 *)(self + 0x4C) = lbl_16_rodata_23C;
    *(f32 *)(self + 0x5C) = lbl_16_rodata_23C;
    *(f32 *)(self + 0x6C) = lbl_16_rodata_23C;
    *(f32 *)(self + 0x7C) = lbl_16_rodata_244;
    *(f32 *)(self + 0x70) = *(f32 *)(self + 0x80);
    *(f32 *)(self + 0x74) = *(f32 *)(self + 0x84);
    *(f32 *)(self + 0x78) = *(f32 *)(self + 0x88);
    fn_16_53A0(self + 0x100, data + 0x250, self + 0x40, self);

    fn_16_22D0(self, 0);
    fn_16_22D0(self, 1);
    fn_16_22D0(self, 2);
    fn_16_22D0(self, 3);

    self = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);
    if (self != 0) {
        fn_8002010C(self, 2, 0x5A);
        *(u32 *)(self + 0xA8) = 0x1616;
        *(void **)(self + 0xC4) = fn_16_1F1C;
        *(u16 *)(self + 0xC8) |= 0x4100;
        *(u32 *)(self + 0xEC) = (u32) arg0;
        if (arg0 != 0) {
            *(u32 *)(self + 0xF0) = *(u32 *) arg0;
        }
        *(f32 *)(self + 0xE0) = lbl_802A2B50.x;
        *(f32 *)(self + 0xE4) = lbl_802A2B50.y;
        *(f32 *)(self + 0xE8) = lbl_802A2B50.z;
        *(u32 *)(self + 0x100) = 0;
        idx = *(u32 *)(self + 0x100);
        f = lbl_16_rodata_148[idx];
        *(f32 *)(self + 0x84) = f;
        *(f32 *)(self + 0xE4) = f;
        ((Bits *)(self + 0xB0))->top = 1;
        *(u32 *)(lbl_16_bss_260 + 0x00) = (u32) (self + 0x70);
        *(u32 *)(lbl_16_bss_260 + 0x10) = (u32) (self + 0x70);
        *(u32 *)(lbl_16_bss_260 + 0x20) = (u32) (self + 0x70);
        *(u32 *)(lbl_16_bss_260 + 0x30) = (u32) (self + 0x70);
    }

    self = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);
    if (self != 0) {
        fn_8002010C(self, 2, 0x5A);
        *(void **)(self + 0x20) = fn_16_20D8;
        *(void **)(self + 0xC4) = fn_16_1F1C;
        *(u32 *)(self + 0xA8) = 0x1619;
        *(u16 *)(self + 0xC8) |= 0x4100;
        *(u32 *)(self + 0xEC) = (u32) arg0;
        if (arg0 != 0) {
            *(u32 *)(self + 0xF0) = *(u32 *) arg0;
        }
        *(f32 *)(self + 0xE0) = lbl_802A2B50.x;
        *(f32 *)(self + 0xE4) = lbl_802A2B50.y;
        *(f32 *)(self + 0xE8) = lbl_802A2B50.z;
        *(u32 *)(self + 0x100) = 1;
        idx = *(u32 *)(self + 0x100);
        f = lbl_16_rodata_148[idx];
        *(f32 *)(self + 0x84) = f;
        *(f32 *)(self + 0xE4) = f;
        ((Bits *)(self + 0xB0))->top = 1;
        *(u32 *)(lbl_16_bss_260 + 0x00) = (u32) (self + 0x70);
        *(u32 *)(lbl_16_bss_260 + 0x10) = (u32) (self + 0x70);
        *(u32 *)(lbl_16_bss_260 + 0x20) = (u32) (self + 0x70);
        *(u32 *)(lbl_16_bss_260 + 0x30) = (u32) (self + 0x70);
    }

    MAKE_SUB(self, arg0, 0, (void) 0);
    MAKE_SUB(self, self, 1, (void) 0);
    MAKE_SUB(child, self, 2, *(void **)(child + 0x20) = fn_16_1E78);
    MAKE_SUB(child, self, 3, (void) 0);
    MAKE_SUB(child, self, 4, (void) 0);
    MAKE_SUB(child, self, 5, (void) 0);
    MAKE_SUB(child, self, 6, (void) 0);
    MAKE_SUB(child, self, 7, (void) 0);
    MAKE_SUB(child, self, 8, (void) 0);

    child = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);
    if (child != 0) {
        *(u32 *)(child + 0xC8) = 0;
        *(f32 *)(child + 0xC0) = lbl_16_rodata_23C;
        fn_8002010C(child, 1, 0);
        ((Bits *)(child + 0xB0))->top = 1;
        *(void **)(child + 0x20) = fn_16_18A4;
        *(u32 *)(child + 0x2C) = 0;
        *(u32 *)(child + 0xCC) = (u32) arg0;
        if (arg0 != 0) {
            *(u32 *)(child + 0xD0) = *(u32 *) arg0;
        }
    }

    child = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);
    if (child != 0) {
        *(void **)(child + 0x20) = fn_16_14B4;
        *(u32 *)(child + 0x21C) = (u32) arg0;
        if (arg0 != 0) {
            *(u32 *)(child + 0x220) = *(u32 *) arg0;
        }
        fn_8015D1C4();
        q = child + 0x38;
        for (i = 0; i < 8; i++) {
            rp = (f32 *) (data + 0x1D8);
            for (j = 0; j < 5; j++) {
                v.x = rp[0];
                v.y = rp[1];
                v.z = rp[2];
                fn_8015EAE8(q, &v);
                rp += 3;
                q += 0xC;
            }
            fn_8015D484(0x2000);
        }
    }

    child = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);
    if (child != 0) {
        *(void **)(child + 0x20) = fn_16_1B9C;
        *(u32 *)(child + 0x38) = (u32) arg0;
        if (arg0 != 0) {
            *(u32 *)(child + 0x3C) = *(u32 *) arg0;
        }
    }

    fn_16_1040(arg0);
    if (lbl_80386450 != 0) {
        *(u32 *)(lbl_80386450 + 0x6FC) = (u32) arg0;
    }
}
