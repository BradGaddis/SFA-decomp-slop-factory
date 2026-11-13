#include "types.h"

__declspec(section ".rodata") extern const f32 lbl_17_rodata_C0;
extern const f32 lbl_17_rodata_C8;
extern const f32 lbl_17_rodata_CC;
extern const f32 lbl_17_rodata_E0;
extern const f32 lbl_17_rodata_E4;
extern const f32 lbl_17_rodata_E8;
extern const f32 lbl_17_rodata_F4;
extern const f32 lbl_17_rodata_104;
extern const f32 lbl_17_rodata_1F4;
extern const f32 lbl_17_rodata_1F8;
extern const f32 lbl_17_rodata_1FC;
extern const f32 lbl_17_rodata_200;
extern f32 lbl_80385B00;
extern f32 lbl_80385B08;
extern u8 lbl_802B2900[];
extern u8 lbl_17_data_E8[];

extern void *fn_8003D1D4(void *, void *, s32, s32);
extern void fn_8002010C(void *, s32, s32);
extern s16 fn_80067D2C(s32, void *, s32, void *, s32);
extern f32 fn_8003C844(f32);
extern f32 fn_8003C180(s32, f32, f32, f32);
extern f32 fn_8003C890(f32);
extern void fn_17_A374(void *, s32, s32);

extern void fn_8003D75C();
extern void fn_17_B4B4();
extern void fn_17_B500();
extern void fn_17_B548();
extern void fn_17_A194();
extern void fn_17_A154();
extern void fn_17_A0B4();
extern void fn_17_9B88();
extern void fn_17_9D90(u8 *, s32);

typedef struct { u8 b7 : 1; u8 rest : 7; } BF_B0;

typedef struct {
    s32 unk0;
    s32 unk4;
    f32 x;
    f32 y;
    f32 z;
} Cfg;

void fn_17_99F8(void *arg0) {
    u8 *p;
    s32 i;
    u8 *d;
    p = (u8 *) fn_8003D1D4(lbl_802B2900, arg0, -1, 0x120);
    if (p != 0) {
        fn_8002010C(p, 4, 0);
        *(u16 *) (p + 0xe4) = 0;
        *(u32 *) (p + 0xc4) = (u32) fn_17_B500;
        *(u32 *) (p + 0x24) = (u32) fn_8003D75C;
        *(u32 *) (p + 0x2c) = (u32) fn_17_B4B4;
        d = lbl_17_data_E8;
        if (*(s32 *) (d + 0xf0) >= 0) {
            *(s32 *) (p + 0xa8) = *(s32 *) (d + 0xf0);
        } else {
            *(s32 *) (p + 0xa8) = 0;
            *(u32 *) (p + 0x2c) = 0;
            *(u16 *) (p + 6) &= ~1;
        }
        *(f32 *) (p + 0x80) = *(f32 *) (d + 0xf8);
        *(f32 *) (p + 0x84) = *(f32 *) (d + 0xfc);
        *(f32 *) (p + 0x88) = *(f32 *) (d + 0x100);
        *(s32 *) (p + 0x98) = 0;
        *(s32 *) (p + 0x94) = 0;
        *(s32 *) (p + 0x90) = 0;
        ((BF_B0 *) (p + 0xb0))->b7 = 1;
        if (*(s32 *) (d + 0xf4) >= 0) {
            *(s16 *) (p + 0xdc) = fn_80067D2C(*(s32 *) (d + 0xf4), p, 0, p + 0x40, 0x1801);
            *(u16 *) (p + 0xc8) |= 0x2000;
            *(u32 *) (p + 0x28) = (u32) fn_17_B548;
        }
        *(u8 *) (p + 0xcc) = 7;
    }
    if (p != 0) {
        *(u32 *) (p + 0x100) = (u32) arg0;
        *(s32 *) (p + 0x104) = *(s32 *) (*(u8 **) (p + 0x100) + 0xc8);
        *(s32 *) (p + 0x108) = 0;
        *(s32 *) (p + 0x10c) = 0;
        *(f32 *) (p + 0x110) = lbl_17_rodata_C0;
        *(f32 *) (p + 0x118) = lbl_17_rodata_C0;
        for (i = 0; i < 6; i++) { fn_17_9D90(p, i); }
        *(u32 *) (p + 0x20) = (u32) fn_17_9B88;
    }
}

void fn_17_9B88(u8 *self) {
    u8 *q = *(u8 **)(self + 0x100);

    if (*(u8 *)(q + 0x1FF) == 2) {
        if (*(u8 *)(q + 0x20C) != 0) {
            *(f32 *)(self + 0x118) -= lbl_17_rodata_1F4;
            *(f32 *)(self + 0x118) = lbl_17_rodata_C0 > *(f32 *)(self + 0x118)
                ? lbl_17_rodata_C0 : *(f32 *)(self + 0x118);
        } else if (*(f32 *)(self + 0x118) < lbl_17_rodata_1F8) {
            *(f32 *)(self + 0x118) += lbl_17_rodata_1FC;
            if (*(f32 *)(self + 0x118) > lbl_17_rodata_1F8) {
                *(f32 *)(self + 0x118) = lbl_17_rodata_1F8;
                *(u8 *)(*(u8 **)(self + 0x100) + 0x23D) = 1;
            }
        }
        *(f32 *)(self + 0x114) -= *(f32 *)(self + 0x118) * lbl_80385B00;
        *(f32 *)(self + 0x114) = fn_8003C844(*(f32 *)(self + 0x114));
    } else {
        switch (*(s32 *)(self + 0x34)) {
        case 0:
            if (*(u8 *)(q + 0x19C) != 0) {
                *(s32 *)(self + 0x34) += 1;
            }
            break;
        case 1: {
            u8 *q2;

            *(f32 *)(q + 0x1A0) -= lbl_80385B08;
            q2 = *(u8 **)(self + 0x100);
            if (*(f32 *)(q2 + 0x1A0) <= lbl_17_rodata_C0) {
                *(f32 *)(q2 + 0x1A0) = lbl_17_rodata_CC;
                *(u8 *)(*(u8 **)(self + 0x100) + 0x19C) = 0;
                *(f32 *)(self + 0x110) += lbl_17_rodata_104;
                if (*(f32 *)(self + 0x110) >= lbl_17_rodata_C8) {
                    *(f32 *)(self + 0x110) = lbl_17_rodata_C0;
                }
                *(s32 *)(self + 0x34) -= 1;
            }
            break;
        }
        }
        *(f32 *)(self + 0x114) = fn_8003C180(
            1, lbl_17_rodata_104, lbl_17_rodata_C0,
            *(f32 *)(*(u8 **)(self + 0x100) + 0x1A0) * lbl_17_rodata_F4);
        *(f32 *)(self + 0x114) =
            fn_8003C844(*(f32 *)(self + 0x110) + *(f32 *)(self + 0x114));
    }
    *(s32 *)(self + 0x98) = -(s32)(lbl_17_rodata_E0 * *(f32 *)(self + 0x114));
}

static __inline u8 *fn_17_9D90_spawn(u8 *parent, Cfg *cfg, s32 size) {
    u8 *p = (u8 *)fn_8003D1D4(lbl_802B2900, parent, -1, size);

    if (p != NULL) {
        fn_8002010C(p, 4, 0);
        *(u16 *)(p + 0xE4) = 0;
        *(u32 *)(p + 0xC4) = (u32)fn_17_B500;
        *(u32 *)(p + 0x24) = (u32)fn_8003D75C;
        *(u32 *)(p + 0x2C) = (u32)fn_17_B4B4;
        if (cfg->unk0 >= 0) {
            *(s32 *)(p + 0xA8) = cfg->unk0;
        } else {
            *(s32 *)(p + 0xA8) = 0;
            *(u32 *)(p + 0x2C) = 0;
            *(u16 *)(p + 6) &= ~1;
        }
        *(f32 *)(p + 0x80) = cfg->x;
        *(f32 *)(p + 0x84) = cfg->y;
        *(f32 *)(p + 0x88) = cfg->z;
        *(s32 *)(p + 0x98) = 0;
        *(s32 *)(p + 0x94) = 0;
        *(s32 *)(p + 0x90) = 0;
        ((BF_B0 *)(p + 0xB0))->b7 = 1;
        if (cfg->unk4 >= 0) {
            *(s16 *)(p + 0xDC) = fn_80067D2C(cfg->unk4, p, 0, p + 0x40, 0x1801);
            *(u16 *)(p + 0xC8) |= 0x2000;
            *(u32 *)(p + 0x28) = (u32)fn_17_B548;
        }
        *(u8 *)(p + 0xCC) = 7;
    }
    return p;
}

void fn_17_9D90(u8 *self, s32 arg1) {
    u8 *p = fn_17_9D90_spawn(self, (Cfg *)(lbl_17_data_E8 + 0x104), 0x110);
    u8 *q;

    if (p != NULL) {
        s32 v = (s32)(lbl_17_rodata_E0
            * (lbl_17_rodata_E4 * (f32)arg1) / lbl_17_rodata_E8);

        *(u32 *)(p + 0x100) = *(u32 *)(self + 0x10);
        *(s32 *)(p + 0x104) = *(s32 *)(*(u8 **)(p + 0x100) + 0xC8);
        *(s32 *)(p + 0x108) = 0;
        *(s32 *)(p + 0x10C) = arg1;
        *(s32 *)(p + 0x98) = v;
        q = fn_17_9D90_spawn(p, (Cfg *)(lbl_17_data_E8 + 0x118), 0x120);
        if (q != NULL) {
            *(u32 *)(q + 0x100) = *(u32 *)(*(u8 **)(p + 0x10) + 0x10);
            *(s32 *)(q + 0x104) = *(s32 *)(*(u8 **)(q + 0x100) + 0xC8);
            *(s32 *)(q + 0x108) = 0;
            *(s32 *)(q + 0x10C) = arg1;
            *(s32 *)(q + 0x114) = -0x4000;
            *(u32 *)(q + 0x20) = (u32)fn_17_A194;
            *(u32 *)(q + 0x2C) = (u32)fn_17_A154;
        }
        *(u32 *)(p + 0x20) = (u32)fn_17_A0B4;
    }
}

void fn_17_A0B4(u8 *a) {
    u8 *p = *(u8 **)(a + 0x10);
    s32 t = *(s32 *)(a + 0x10C);
    s32 rem = (t - (s32)fn_8003C890(lbl_17_rodata_200 * *(f32 *)(p + 0x114)) + 0xB) % 6;

    if (*(u8 *)(*(s32 *)(a + 0x100) + 0x17E + rem) == 1) {
        fn_17_A374(a, rem, *(s32 *)(a + 0x10C) & 1);
    }
}
