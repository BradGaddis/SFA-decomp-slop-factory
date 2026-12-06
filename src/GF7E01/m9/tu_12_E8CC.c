#include "types.h"

typedef struct M9Obj {
    u8 pad_00[0x8];
    u16 f_08;
    u8 pad_0A[0x6];
    struct M9Obj *f_10;
    u8 pad_14[0x5C];
    f32 f_70;
    f32 f_74;
    f32 f_78;
    u8 pad_7C[0x4];
    f32 f_80;
    f32 f_84;
    f32 f_88;
    u8 pad_8C[0x4];
    s32 f_90;
    s32 f_94;
    s32 f_98;
    u8 pad_9C[0xC];
    s32 f_A8;
    u8 pad_AC[0x4];
    union {
        u8 raw;
        struct {
            u8 b0 : 1;
            u8 b1 : 1;
            u8 b2 : 1;
            u8 b3 : 1;
            u8 b4 : 1;
            u8 b5 : 1;
            u8 b6 : 1;
            u8 b7 : 1;
        } bits;
    } f_B0;
    u8 pad_B1[0x13];
    u32 f_C4;
    u16 f_C8;
    u8 pad_CA[0x1A];
    u16 f_E4;
    u8 pad_E6[0x18];
    s8 f_FE;
    u8 f_FF;
    u16 f_100;
    u8 pad_102[0xA];
    s16 f_10C;
    s8 f_10E;
    s8 f_10F;
    s8 f_110;
    s8 f_111;
    s8 f_112;
    s8 f_113;
    s16 f_114;
    s16 f_116;
    f32 f_118;
    union { s32 i; f32 f; } f_11C;
    f32 f_120;
    f32 f_124;
    f32 f_128;
    u8 pad_12C[0x54];
    f32 f_180;
    u8 pad_184[0xC];
    f32 f_190[4];
    f32 f_1A0[4];
    f32 f_1B0[2];
    f32 f_1B8[4];
    u8 pad_1C8[0x14];
    u16 f_1DC;
    u8 pad_1DE[0x12];
    f32 f_1F0;
    f32 f_1F4;
    f32 f_1F8;
    u8 pad_1FC[0x4];
    f32 f_200;
    f32 f_204;
    f32 f_208;
    f32 f_20C;
    u8 pad_210[0x1];
    s8 f_211;
    s8 f_212;
    s8 f_213;
    struct M9Obj *f_214;
    u32 f_218;
} M9Obj;

typedef struct { s16 x; s16 y; s16 z; } M9S16Vec;

extern void fn_80106FBC(void *);
extern s32 fn_800F9BA4(s32 *, f32 *, f32, s32, s32);
extern void fn_80106DE0(void *, s32, f32);
extern void fn_8001295C(void *, M9S16Vec *, s32);
extern void fn_800131C4(f32 *, f32 *, void *);
extern void fn_8010E1E4(void *, s32, s32);
extern void fn_8003CFD0(void *, void *);
extern void *fn_8003D1D4(void *, void *, s32, s32);
extern void fn_8002010C(void *, s32, s32);
extern M9Obj *fn_12_EC9C(M9Obj *, s32, s32);
extern void fn_12_EF94(M9Obj *);
extern void *fn_80123238(void *, void *);
extern void fn_8001F4C0(void *, s32);
extern void fn_801243BC(void *);
extern f32 fn_8015ECE4(f32 *);
extern void fn_8015E904(f32 *, f32 *);
extern void fn_8015E8DC(f32 *, f32 *, f32);
extern void fn_800315D8(f32 *, f32 *, f32, s32);
extern void fn_8008C92C(f32 *, f32 *, f32 *, f32 *, M9Obj *, s32, s32);
extern void fn_8009145C(s32, f32 *, s32, s32, f32, f32);
extern void fn_800D335C(f32, void *, s32, s32, s32, f32 *, s32, s32, s32);
extern void fn_800D2044(void *, s32);

extern u8 lbl_802A2B60[];
extern u8 lbl_802A2D20[];
extern u8 lbl_802B2900[];
extern f32 lbl_80385B08;
extern f32 lbl_12_rodata_6E8;
extern f32 lbl_12_rodata_6EC;
extern const f32 lbl_12_rodata_6F0;
extern const f32 lbl_12_rodata_6F4;
extern f64 lbl_12_rodata_6F8;
extern f32 lbl_12_rodata_700;
extern f32 lbl_12_rodata_704;
extern f32 lbl_12_rodata_708;
extern const f32 lbl_12_rodata_70C;
extern const f32 lbl_12_rodata_710;
extern f32 lbl_12_rodata_714;
extern const f32 lbl_12_rodata_718;
extern f32 lbl_12_rodata_71C;
extern f32 lbl_12_rodata_720;
extern const f32 lbl_12_rodata_724;
extern f32 lbl_12_rodata_728;
extern s8 lbl_12_data_3D8[];
extern f32 lbl_12_bss_28;
extern s8 lbl_12_bss_2C;
extern void fn_801239BC(void);
extern void fn_80123034(void);

void fn_12_E8CC(M9Obj *self) {
    u8 sp_10[0x40] __attribute__((aligned(16)));
    u8 sp_d0[0x80];
    u8 sp_50[0x80];
    s32 dir;
    s32 i;
    M9Obj *obj;

    fn_80106FBC(sp_d0);
    ((u32 *)sp_d0)[8] = ((u32 *)sp_d0)[8] * (u32)-1;
    ((s32 *)sp_d0)[9] = ((s32 *)sp_d0)[9] + 0x10000 - 0x8000;
    ((u32 *)sp_d0)[10] = ((u32 *)sp_d0)[10] * (u32)-1;

    if ((s8)self->f_10E != 0) {
        f32 k = lbl_12_rodata_6E8 * lbl_80385B08;
        dir = -1;
        if ((s8)self->f_10E == 1) {
            dir = 1;
        }
        self->f_11C.i = (s32)(k * (f32)dir + (f32)self->f_11C.i);
        ((s32 *)sp_d0)[10] += self->f_11C.i;
    }

    self->f_90 = ((s32 *)sp_d0)[8];
    self->f_94 = ((s32 *)sp_d0)[9];
    self->f_98 = ((s32 *)sp_d0)[10];
    *(s32 *)(sp_10 + 0x4) = ((s32 *)sp_d0)[27];
    *(f32 *)sp_10 = ((f32 *)sp_d0)[28];

    if (fn_800F9BA4((s32 *)(sp_10 + 0x4), (f32 *)sp_10, lbl_12_rodata_6EC, 0, 1) == 0) {
        fn_80106DE0(sp_d0, *(s32 *)(sp_10 + 0x4), *(f32 *)sp_10);
        self->f_80 = ((f32 *)sp_d0)[0];
        self->f_84 = ((f32 *)sp_d0)[1];
        self->f_88 = ((f32 *)sp_d0)[2];
    } else {
        *(f32 *)(sp_10 + 0x18) = lbl_12_rodata_6F4;
        *(f32 *)(sp_10 + 0x10) = lbl_12_rodata_6F0;
        *(f32 *)(sp_10 + 0x14) = lbl_12_rodata_6F0;
        fn_80106FBC(sp_50);
        *(s16 *)(sp_10 + 0x08) = (s16)((s32 *)sp_50)[8];
        *(s16 *)(sp_10 + 0x0A) = (s16)((s32 *)sp_50)[9];
        *(s16 *)(sp_10 + 0x0C) = (s16)((s32 *)sp_50)[10];
        fn_8001295C(sp_10 + 0x1C, (M9S16Vec *)(sp_10 + 0x08), 5);
        fn_800131C4(&self->f_80, (f32 *)(sp_10 + 0x10), sp_10 + 0x1C);
        self->f_80 += ((f32 *)sp_50)[0];
        self->f_84 += ((f32 *)sp_50)[1];
        self->f_88 += ((f32 *)sp_50)[2];
    }

    {
    s8 f8 = (s8)self->f_08;
    if ((s8)self->f_10F != 0 && f8 == 0) {
        if ((s8)self->f_110 == 0) {
            fn_8010E1E4(&self->f_120, 10, 1);
            *(s32 *)(lbl_802A2D20 + 0xC) += 10;
        }
        self->f_110 = 0;
        self->f_10E = (s8)(self->f_10E + 1);
        if ((s8)self->f_10E >= 3) {
            self->f_10E = 0;
        }
    }
    }

    if ((s8)self->f_113 != 0 && self->f_08 == 0) {
        fn_8003CFD0(lbl_802B2900, self);
    } else {
        if ((s8)self->f_111 != 0 && self->f_08 == 0) {
            self->f_111 = 0;
        }
        if (*(s16 *)(lbl_802A2B60 + 0x18) <= 0) {
            self->f_111 = 1;
            self->f_113 = 1;
        }

        fn_80106FBC(sp_d0);
        if ((s8)self->f_112 != 0) {
            if (((s32 *)sp_d0)[27] >= (s32)self->f_114 &&
                ((f32 *)sp_d0)[28] >= self->f_118) {
                self->f_111 = 1;
                self->f_113 = 1;
            }
        } else if (self->f_FE == 1) {
            self->f_111 = 1;
            self->f_113 = 1;
        } else if (((s32 *)sp_d0)[27] - (s32)self->f_10C > 4) {
            self->f_111 = 1;
            self->f_113 = 1;
        }

        if ((s8)self->f_111 == 0 && self->f_08 == 0) {
            for (i = 0; i < 6; i++) {
                obj = fn_12_EC9C(self, (s8)i, (s8)self->f_10E);
                if (obj != NULL) {
                    obj->f_FE = 1;
                }
            }
            self->f_10F = (s8)(self->f_10F + 1);
        }
    }
}
M9Obj *fn_12_EC9C(M9Obj *self, s32 arg1, s32 arg2) {
    u8 sp_10[0x40] __attribute__((aligned(16)));
    u8 sp_50[0x80];
    s8 idx;
    M9Obj *obj;

    obj = (M9Obj *)fn_8003D1D4(lbl_802B2900, self, -1, 0x220);
    if (obj == 0) {
        goto done;
    }

    fn_8002010C(obj, 4, 0x80);
    obj->f_C8 = 0x9100;
    obj->f_C4 = (u32)fn_801239BC;
    *(u32 *)((u8 *)obj + 0x20) = (u32)fn_12_EF94;
    *(u32 *)((u8 *)obj + 0x2C) = (u32)fn_80123034;
    obj->f_B0.bits.b0 = 1;

    fn_80106FBC(sp_50);

    if ((s8)arg1 < 2) {
        *(f32 *)(sp_10 + 0x10) = *(f32 *)(sp_50 + 0x0C);
    } else if ((s8)arg1 > 3) {
        *(f32 *)(sp_10 + 0x10) = *(f32 *)(sp_50 + 0x10);
    } else {
        *(f32 *)(sp_10 + 0x10) = lbl_12_rodata_6F0;
    }

    {
        f32 t;
        if ((s8)arg1 & 1) {
            t = *(f32 *)(sp_50 + 0x18);
        } else {
            t = *(f32 *)(sp_50 + 0x14);
        }
        *(f32 *)(sp_10 + 0x14) = t;
    }

    *(f32 *)(sp_10 + 0x18) = lbl_12_rodata_6F4;
    *(s32 *)(sp_10 + 0x20) = 0;
    *(s32 *)(sp_10 + 0x24) = 0;
    *(s32 *)(sp_10 + 0x28) = 0;
    *(s16 *)(sp_10 + 0x0C) = 0;
    *(s16 *)(sp_10 + 0x0E) = 0;
    *(s32 *)(sp_10 + 0x30) = 0;

    idx = (s8)(((s8)arg1 + (s8)arg2 * 6) * 2);

    if (lbl_12_bss_2C == 0) {
        lbl_12_bss_2C = 1;
        lbl_12_bss_28 = lbl_12_rodata_700;
    }

    {
        f32 sc = lbl_12_rodata_704;
        f32 v0 = (f32)(s8)lbl_12_data_3D8[idx];
        f32 v1 = (f32)(s8)lbl_12_data_3D8[idx + 1];
        obj->f_200 = v0 * sc * lbl_12_bss_28;
        obj->f_204 = v1 * sc * lbl_12_bss_28;
    }
    obj->f_208 = lbl_12_rodata_6F0;

    if ((s8)arg2 == 2) {
        *(f32 *)(sp_10 + 0x10) = *(f32 *)(sp_50 + 0x0C);
        *(f32 *)(sp_10 + 0x14) = *(f32 *)(sp_50 + 0x18);
        *(f32 *)(sp_10 + 0x18) = lbl_12_rodata_6EC - lbl_12_rodata_708 * (f32)(s8)arg1;
    }

    if (fn_80123238(obj, sp_10) != 0) {
        obj->f_100 |= 0x80;
        obj->f_A8 = 0x87E;
        fn_8001F4C0(obj, 0x3C);
        obj->f_E4 = 1;
        obj->f_211 = (s8)arg2;
        obj->f_212 = (s8)arg1;
        obj->f_20C = lbl_12_rodata_70C;
        obj->f_1F0 = *(f32 *)((u8 *)obj + 0x110);
        obj->f_1F4 = *(f32 *)((u8 *)obj + 0x114);
        obj->f_1F8 = *(f32 *)((u8 *)obj + 0x118);
        obj->f_214 = self;
        obj->f_218 = *(s32 *)self;
    } else {
        fn_8003CFD0(lbl_802B2900, obj);
    }

done:
    return obj;
}

void fn_12_EF94(M9Obj *self) {
    s32 sp_10[6];
    u8 sp_30[0x80] __attribute__((aligned(16)));
    M9Obj *parent;

    if (self->f_214 != self->f_10 || self->f_218 != *(s32 *)self->f_10) {
        fn_8003CFD0(lbl_802B2900, self);
        return;
    }

    fn_80106FBC(sp_30);
    parent = self->f_10;
    fn_801243BC((u8 *)self + 0xE8);

    self->f_11C.f += lbl_80385B08;
    if (self->f_11C.f > lbl_12_rodata_710) {
        self->f_213 = 1;
    }

    if ((s8)parent->f_111 != 0) {
        self->f_213 = parent->f_111;
    }

    if ((s8)self->f_213 != 0) {
        f32 f2;
        f32 f3;
        s8 p212 = (s8)self->f_212;

        if (p212 < 2) {
            f2 = *(f32 *)(sp_30 + 0x0C);
        } else if (p212 > 3) {
            f2 = *(f32 *)(sp_30 + 0x10);
        } else {
            f2 = lbl_12_rodata_6F0;
        }

        if (p212 & 1) {
            f3 = *(f32 *)(sp_30 + 0x18);
        } else {
            f3 = *(f32 *)(sp_30 + 0x14);
        }

        {
            f32 s = lbl_12_rodata_714;
            self->f_200 = s * f2;
            self->f_204 = s * f3;
        }
        self->f_208 = lbl_12_rodata_718;

        if (!(self->f_100 & 0x0100)) {
            self->f_100 |= 0x4000;
            parent->f_110 = -1;
        }
    }

    fn_800315D8(&self->f_80, &self->f_200, lbl_12_rodata_71C, 0x96);
    self->f_1DC = 0x4000;

    if ((s8)self->f_211 != 0) {
        self->f_98 = -parent->f_11C.i;
    }

    self->f_1F0 = self->f_200 - self->f_80;
    self->f_1F4 = self->f_204 - self->f_84;
    self->f_1F8 = self->f_208 - self->f_88;

    if (fn_8015ECE4(&self->f_1F0) != lbl_12_rodata_6F0) {
        fn_8015E904(&self->f_1F0, &self->f_1F0);
    }

    self->f_180 += self->f_20C * lbl_80385B08;
    if (self->f_180 > self->f_20C) {
        self->f_180 = self->f_20C;
    }

    fn_800315D8((f32 *)&self->f_110, &self->f_1F0, lbl_12_rodata_71C, 0x1AE);
    fn_8015E904((f32 *)&self->f_110, (f32 *)&self->f_110);
    fn_8015E8DC((f32 *)&self->f_110, (f32 *)&self->f_110, lbl_12_rodata_720);

    fn_8008C92C(&self->f_70, self->f_1A0, self->f_1B8, self->f_190, self, 6, 0);

    if (self->f_100 & 0x4000) {
        if (self->f_100 & 0x2000) {
            self->f_10->f_120 = self->f_70;
            self->f_10->f_124 = self->f_74;
            self->f_10->f_128 = self->f_78;
            fn_8009145C(0x39, &self->f_70, 0, 0, lbl_12_rodata_724, lbl_12_rodata_6F0);
            fn_800D335C(lbl_12_rodata_728, sp_10 + 2, 0, 0, 1, &self->f_70, 0, 0, 1);
            sp_10[4] = sp_10[2];
            sp_10[5] = sp_10[3];
            sp_10[0] = sp_10[2];
            sp_10[1] = sp_10[3];
            fn_800D2044(sp_10, 1);
            self->f_100 &= ~0x2000;
        } else {
            fn_8003CFD0(lbl_802B2900, self);
        }
    }
}
