#include "types.h"

typedef struct Sub Sub;
typedef struct Obj Obj;
typedef struct Rec16 Rec16;

struct Rec16 {
    u8 pad_00[2];
    s16 f_02;
    u8 pad_04[0xC];
};

typedef struct {
    u8 pad_00[2];
    s16 f_02;
} T16;

typedef struct {
    u8 pad_00[1];
    u8 f_01;
    u8 f_02;
    u8 pad_03[1];
    u8 f_04;
    u8 pad_05[2];
} Rec7;

typedef struct {
    u32 f_00;
    u8 pad_04[0xE];
    u8 f_12;
    u8 pad_13[0x29];
} P3C;

typedef struct {
    u32 f_00;
    u32 f_04;
    s32 f_08;
    s32 f_0C;
    u8 pad_10[1];
    s8 f_11;
    u8 f_12;
    s8 f_13;
    u8 pad_14[8];
    f32 f_1C;
    u8 f_20;
    s8 f_21;
    s8 f_22;
    u8 pad_23[0x19];
} Elem;

typedef struct {
    u8 pad_000[0x1CC];
    T16 f_1CC[1];
    u8 pad_1D0[0x7C];
    T16 f_24C[1];
    u8 pad_250[0x38C];
    u8 f_5DC[0x60];
    u8 f_63C[];
} Dat;

struct Sub {
    u8 *f_00;
    u8 pad_04[0xC];
    Rec16 *f_10;
};

struct Obj {
    u8 pad_000[0x8];
    u16 f_008;
    u8 pad_00A[0x16];
    s32 f_020;
    u8 pad_024[0x2C];
    u8 f_050;
    u8 pad_051[0x2];
    u8 f_053;
    u8 pad_054[0x8];
    f32 f_05C;
    f32 f_060;
    u8 pad_064[0x8];
    f32 f_06C;
    u8 pad_070[0xC];
    s32 f_07C;
    u32 f_080;
    u8 pad_084[0x4];
    s32 f_088;
    u8 pad_08C[0x4];
    s32 f_090;
    u8 pad_094[0x4];
    s32 f_098;
    u8 pad_09C[0x10];
    s32 f_0AC;
    s32 f_0B0;
    f32 f_0B4;
    f32 f_0B8;
    u8 pad_0BC[0x42];
    u8 f_0FE;
    s8 f_0FF;
    u8 pad_100[0x4];
    s32 f_104;
    u8 pad_108[0x4];
    s32 f_10C;
    u8 pad_110[0x14];
    f32 f_124;
    f32 f_128;
    u8 pad_12C[0xC];
    s8 f_138;
    u8 f_139;
    u8 f_13A;
    u8 pad_13B[0x1];
    u8 f_13C;
    s8 f_13D;
    u8 pad_13E[0x96];
    Sub *f_1D4;
    u8 pad_1D8[0xD8];
    s32 f_2B0;
};

extern f32 fn_8015EFD0(s32);
extern s32 fn_6_4084(s32, s32, s32);
extern s32 fn_6_65C(u32, u32);
extern s32 fn_6_9D7C(Obj *);
extern s32 fn_6_C4F8(void);
extern s32 fn_6_C90C(s32);
extern s32 fn_6_CC68(s32);
extern s32 fn_6_CF40(s32);
extern s32 fn_8001AF34(void);
extern s32 fn_8001CC7C(void);
extern s32 fn_800A0DEC(void);
extern s32 fn_8_40D0(s32, s32);
extern void *fn_800A0984(s32, s32);
extern void fn_6_538(void *, void *, s32);
extern void fn_6_6F0(u32);
extern void fn_6_D218(Obj *);
extern void fn_6_D4AC(Obj *, s32);
extern void fn_6_D510(Obj *, s32);
extern void fn_8003CE84(s32, s32);
extern void fn_8003CFD0(s32, s32);
extern void fn_80091E9C(s32, s32, s32, s32, f32, f32);
extern void fn_800921F4(s32);
extern void fn_800A0D70(s8, s8);
extern void fn_800A0E08(u32);
extern void fn_800A0E4C(s32, s32);
extern void fn_8_4144(s32, s32, s32, s32);
extern void fn_8_4174(s32, s32, s32);
extern void fn_8_4DDC(u8 *);

extern const f32 lbl_6_rodata_510;
extern const f32 lbl_6_rodata_514;
extern f32 lbl_6_rodata_57C[];   /* non-const: retail reloads it after the call */
extern const f32 lbl_6_rodata_59C;
extern const f32 lbl_6_rodata_67C;
extern const f32 lbl_6_rodata_6BC;
extern const f32 lbl_6_rodata_734;
extern u8 jumptable_6_data_A00[];
extern u8 jumptable_6_data_A34[];
extern u8 *lbl_6_bss_260;
extern Dat lbl_6_data_0;
extern Rec7 lbl_8021D06C[];
extern u8 lbl_802995E0[];
extern u8 lbl_8029E460[];
extern u8 lbl_802A2D0C[];
extern u8 lbl_802B2900[];
extern u32 lbl_80385AE0;
extern const f32 lbl_80385AF8;
extern f32 lbl_80385B00[];
extern void fn_6_11B9C(s32, f32, f32);
extern void fn_6_FA40(s32, s32, s32, s32, s32, f32, f32);

void fn_6_6918(Obj * __restrict self) {
    Obj *self_ = self;
    Sub *sub;
    s32 i;
    s32 n;
    f32 t;
    s32 b;
    f32 f;
    void *p;
    Dat *dat;
    u32 v;
    u8 *q;
    Elem *e;
    u8 *s26;
    u8 *r27p;
    u8 mask;
    s32 k;
    s32 j;
    s8 flag;
    s8 m2c;
    s8 m1c;
    s32 idx;

    dat = &lbl_6_data_0;
    sub = self_->f_1D4;
    if (sub != NULL) {
        if (sub->f_00 != NULL) {
            idx = self_->f_098;
            n = sub->f_10[idx].f_02;
            if (self_->f_090 >= n - 1) {
                fn_8_4144((s32) sub->f_00, 0, n - 1, 0);
                fn_8_4174((s32) self_->f_1D4->f_00, 0, 0);
                if (self_->f_088 != 1 && self_->f_098 == 0) {
                    self_->f_0B8 = lbl_6_rodata_514;
                }
                self_->f_088 = 1;
            }
            self_->f_090 = fn_8_40D0((s32) self_->f_1D4->f_00, 0);
        }
    }
    if ((*self_).f_088 == 1) {
        t = self_->f_0B8 + lbl_80385B00[0] / lbl_6_rodata_59C;
        self_->f_0B8 = t;
        if (t > lbl_6_rodata_510) {
            self_->f_0B8 = lbl_6_rodata_510;
        }
    }
    b = self_->f_0B0 + (s32) (lbl_6_rodata_734 * (lbl_6_rodata_6BC / lbl_80385AF8));
    self_->f_0B0 = b;
    f = fn_8015EFD0(b);
    self_->f_0B4 = lbl_6_rodata_57C[0] * f + lbl_6_rodata_57C[0];
    self_->f_05C += lbl_80385B00[0];
    if (self_->f_06C != lbl_6_rodata_514) {
        t = self_->f_06C - lbl_80385B00[0];
        self_->f_06C = t;
        if (t < lbl_6_rodata_514) {
            self_->f_06C = lbl_6_rodata_514;
        }
    }
    if (self_->f_060 != lbl_6_rodata_514) {
        t = self_->f_060 - lbl_80385B00[0];
        self_->f_060 = t;
        if (t < lbl_6_rodata_514) {
            self_->f_060 = lbl_6_rodata_514;
        }
    }
    if (self_->f_10C != 0) {
        self_->f_124 += lbl_80385B00[0];
    }
    switch (self_->f_050) {
    case 0:
        if (fn_8001AF34() != 0) {
            break;
        }
        fn_6_6F0((s32) self_);
        self_->f_050 = 1;
    case 1:
        if (self_->f_008 != 0) {
            break;
        }
        fn_6_CF40((s32) self_);
        fn_6_CC68((s32) self_);
        fn_6_D218(self_);
        fn_800921F4((s32) self_);
        fn_800A0D70(0x1E, 0xA);
        switch (self_->f_0AC) {
        case 1:
            break;
        case 3:
            break;
        case 0xA:
        case 0xB:
        case 0xC:
        case 0xD:
            self_->f_020 = (s32) fn_6_FA40;
            break;
        case 0x1E:
            self_->f_020 = (s32) fn_6_11B9C;
            break;
        }
        self_->f_050 = 2;
        break;
    case 2:
        fn_6_C4F8();
        self_->f_050 = 5;
        if (lbl_802A2D0C[4] != 0 && fn_800A0DEC() != 5) {
            self_->f_053 = 1;
            fn_800A0E08(0xA);
            fn_800A0E4C(1, -1);
        }
    case 5:
        switch (self_->f_0AC) {
        case 0:
            fn_6_D4AC(self_, 1);
            self_->f_050 = 0x23;
            break;
        case 1:
            fn_6_D4AC(self_, 3);
            self_->f_050 = 0x2B;
            break;
        case 2:
            fn_6_D4AC(self_, 2);
            self_->f_050 = 9;
            break;
        }
        break;
    case 0x23:
        if (self_->f_088 == 1) {
            fn_6_D510(self_, 0);
            self_->f_050 = 0x24;
        }
        break;
    case 0x24:
        if (self_->f_088 == 1) {
            for (i = 0; i < 4; i++) {
                k = i;
                p = fn_800A0984(i, 4);
                if (p != NULL) {
                    *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
                }
                if (p != NULL) {
                    fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                    n = lbl_802995E0[0x10] + 1;
                    lbl_802995E0[0x10] = n;
                    lbl_802995E0[0x10] = (s8) n % 3;
                    break;
                }
                p = fn_800A0984(k, 8);
                if (p != NULL) {
                    *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
                }
                if (p != NULL) {
                    fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                    n = (s8) lbl_802995E0[0x10] + 2;
                    lbl_802995E0[0x10] = n % 3;
                    break;
                }
                p = fn_800A0984(k, 0x100);
                if (p != NULL) {
                    *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
                }
                if (p != NULL) {
                    fn_80091E9C(0xDF, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                    self_->f_050 = 0x25;
                    fn_6_D510(self_, 2);
                    break;
                }
                p = fn_800A0984(k, 0x200);
                if (p != NULL) {
                    *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
                }
                if (p != NULL) {
                    fn_80091E9C(0xED, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                    self_->f_0AC = 0x1E;
                    self_->f_050 = 3;
                    self_->f_020 = (s32) fn_6_11B9C;
                    break;
                }
            }
        }
        break;
    case 0x25:
        if (self_->f_088 == 1) {
            lbl_802995E0[0x11] = 0;
            switch ((s8) lbl_802995E0[0x10]) {
            case 0:
                self_->f_050 = 0x26;
                fn_6_D510(self_, 3);
                break;
            case 1:
                self_->f_050 = 0x27;
                fn_6_D510(self_, 5);
                break;
            case 2:
                self_->f_050 = 0x28;
                fn_6_D510(self_, 7);
                break;
            }
        }
        break;
    case 0x26:
        if (self_->f_088 == 1) {
            for (i = 0; i < 2; i++) {
                p = fn_800A0984(i, 0x100);
                if (p != NULL) {
                    *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
                }
                if (p != NULL) {
                    fn_80091E9C(0xDF, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                    self_->f_050 = 0x2A;
                    fn_6_D510(self_, 4);
                    break;
                }
                p = fn_800A0984(i, 0x200);
                if (p != NULL) {
                    *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
                }
                if (p != NULL) {
                    fn_80091E9C(0xED, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                    self_->f_050 = 0x29;
                    fn_6_D510(self_, 4);
                    break;
                }
            }
        }
        break;
    case 0x27:
        if (self_->f_088 == 1) {
            for (i = 0; i < 3; i++) {
                p = fn_800A0984(i, 0x100);
                if (p != NULL) {
                    *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
                }
                if (p != NULL) {
                    fn_80091E9C(0xDF, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                    self_->f_050 = 0x2A;
                    fn_6_D510(self_, 6);
                    break;
                }
                p = fn_800A0984(i, 0x200);
                if (p != NULL) {
                    *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
                }
                if (p != NULL) {
                    fn_80091E9C(0xED, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                    self_->f_050 = 0x29;
                    fn_6_D510(self_, 6);
                    break;
                }
                p = fn_800A0984(i, 4);
                if (p != NULL) {
                    *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
                }
                if (p != NULL) {
                    fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                    n = lbl_802995E0[0x11] + 1;
                    lbl_802995E0[0x11] = n;
                    lbl_802995E0[0x11] = (s8) n % 2;
                    break;
                }
                p = fn_800A0984(i, 8);
                if (p != NULL) {
                    *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
                }
                if (p != NULL) {
                    fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                    n = (s8) lbl_802995E0[0x11] + 1;
                    lbl_802995E0[0x11] = n % 2;
                    break;
                }
            }
        }
        break;
    case 0x28:
        if (self_->f_088 == 1) {
            for (i = 0; i < 4; i++) {
                p = fn_800A0984(i, 0x100);
                if (p != NULL) {
                    *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
                }
                if (p != NULL) {
                    fn_80091E9C(0xDF, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                    self_->f_050 = 0x2A;
                    fn_6_D510(self_, 8);
                    break;
                }
                p = fn_800A0984(i, 0x200);
                if (p != NULL) {
                    *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
                }
                if (p != NULL) {
                    fn_80091E9C(0xED, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                    self_->f_050 = 0x29;
                    fn_6_D510(self_, 8);
                    break;
                }
                p = fn_800A0984(i, 4);
                if (p != NULL) {
                    *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
                }
                if (p != NULL) {
                    fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                    n = lbl_802995E0[0x11] + 1;
                    lbl_802995E0[0x11] = n;
                    lbl_802995E0[0x11] = (s8) n % 4;
                    break;
                }
                p = fn_800A0984(i, 8);
                if (p != NULL) {
                    *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
                }
                if (p != NULL) {
                    fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                    n = (s8) lbl_802995E0[0x11] + 3;
                    lbl_802995E0[0x11] = n % 4;
                    break;
                }
            }
        }
        break;
    case 0x29:
        self_->f_050 = 0x24;
        fn_6_D4AC(self_, 1);
        fn_6_D510(self_, 1);
        break;
    case 0x2a:
        if (self_->f_088 == 1) {
            lbl_802995E0[0x1A] = lbl_802995E0[0x10] + 2;
            self_->f_050 = 9;
            fn_6_D510(self_, 9);
        }
        break;
    case 9:
        if (self_->f_088 == 1) {
            self_->f_050 = 0xA;
            fn_6_D4AC(self_, 2);
            fn_6_D510(self_, 0);
        }
        break;
    case 0xA:
        if (self_->f_090 >= dat->f_1CC[0].f_02 - 0x1E) {
            self_->f_050 = 0xB;
            self_->f_05C = lbl_6_rodata_514;
        }
        break;
    case 0xB:
        if (self_->f_088 == 1) {
            if (self_->f_05C >= lbl_6_rodata_59C) {
                self_->f_050 = 0xC;
                self_->f_128 = lbl_6_rodata_510;
            }
        }
        break;
    case 0xC:
        for (i = 0; i < (s8) lbl_802995E0[0x1A]; i++) {
            p = fn_800A0984(i, 0x200);
            if (p != NULL) {
                *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
            }
            if (p != NULL) {
                fn_80091E9C(0xED, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                self_->f_050 = 0x29;
                return;
            }
            p = fn_800A0984(i, 0x100);
            if (p != NULL) {
                *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
            }
            if (p != NULL) {
                if (self_->f_10C != 0) {
                    continue;
                }
                q = dat->f_5DC;
                v = q[(s8) lbl_802995E0[6] * 0xC];
                if ((v == 1 && (lbl_8021D06C[(s8) lbl_802995E0[4]].f_02 & 1) == 0)
                    || (v == 2 && (lbl_8021D06C[(s8) lbl_802995E0[4]].f_02 & 4) == 0)) {
                    fn_80091E9C(0xF1, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                    continue;
                }
                fn_80091E9C(0xDF, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                self_->f_139 = 0;
                for (j = 0; j < 4; j++) {
                    if (lbl_8021D06C[(s8) lbl_802995E0[4]].f_02 & (1 << j)) {
                        self_->f_139 = self_->f_139 + 1;
                    }
                }
                self_->f_13A = 0;
                for (j = 0; j < 4; j++) {
                    if (lbl_8021D06C[(s8) lbl_802995E0[4]].f_04 & (1 << j)) {
                        self_->f_13A = self_->f_13A + 1;
                    }
                }
                if (lbl_8021D06C[(s8) lbl_802995E0[4]].f_01 != 0) {
                    self_->f_138 = -1;
                    self_->f_050 = 0xF;
                    break;
                }
                self_->f_138 = 0;
                while ((lbl_8021D06C[(s8) lbl_802995E0[4]].f_02 & (1 << (s8) self_->f_138)) == 0
                       || (lbl_8021D06C[(s8) lbl_802995E0[4]].f_04 & (1 << (s8) self_->f_138)) != 0) {
                    n = ((u8 *) self_)[312] + 1;
                    self_->f_138 = n;
                    self_->f_138 = (s8) n % 4;
                }
                self_->f_050 = 0xE;
                break;
            }
            p = fn_800A0984(i, 0x400);
            if (p != NULL) {
                *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
            }
            if (p != NULL) {
                if (self_->f_10C != 0) {
                    continue;
                }
                fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                self_->f_07C = 1;
                self_->f_050 = 0xD;
                break;
            }
            p = fn_800A0984(i, 0x800);
            if (p != NULL) {
                *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
            }
            if (p != NULL) {
                if (self_->f_10C != 0) {
                    continue;
                }
                fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                self_->f_13D = i;
                self_->f_050 = 0x3C;
                break;
            }
            p = fn_800A0984(i, 1);
            if (p != NULL) {
                *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
            }
            if (p != NULL) {
                fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                self_->f_104 = 1;
                break;
            }
            p = fn_800A0984(i, 2);
            if (p != NULL) {
                *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
            }
            if (p != NULL) {
                fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                self_->f_104 = -1;
                break;
            }
        }
        break;
    case 0xD:
        if (fn_6_9D7C(self_) != 0) {
            self_->f_050 = 0xC;
        }
        break;
    case 0xE:
        for (i = 0; i < (s8) lbl_802995E0[0x1A]; i++) {
            mask = (u8) (1 << (s8) self_->f_138);
            p = fn_800A0984(i, 0x100);
            if (p != NULL) {
                *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
            }
            if (p != NULL) {
                if ((lbl_8021D06C[(s8) lbl_802995E0[4]].f_02 & mask) != 0
                    && (lbl_8021D06C[(s8) lbl_802995E0[4]].f_04 & mask) == 0) {
                    lbl_8021D06C[(s8) lbl_802995E0[4]].f_01 ^= mask;
                    if ((lbl_8021D06C[(s8) lbl_802995E0[4]].f_01 & mask) != 0) {
                        fn_80091E9C(0xEF, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                        break;
                    }
                    fn_80091E9C(0xF0, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                    break;
                }
                fn_80091E9C(0xF1, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                break;
            }
            p = fn_800A0984(i, 0x200);
            if (p != NULL) {
                *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
            }
            if (p != NULL) {
                fn_80091E9C(0xED, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                self_->f_050 = 0xC;
                break;
            }
            p = fn_800A0984(i, 1);
            if (p != NULL) {
                *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
            }
            if (p != NULL) {
                if ((s8) self_->f_139 < (s8) self_->f_13A + 2) {
                    fn_80091E9C(0xF1, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                    break;
                }
                fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                n = (s8) self_->f_138 + 3;
                self_->f_138 = n % 4;
                while ((lbl_8021D06C[(s8) lbl_802995E0[4]].f_02 & (1 << (s8) self_->f_138)) == 0
                       || (lbl_8021D06C[(s8) lbl_802995E0[4]].f_04 & (1 << (s8) self_->f_138)) != 0) {
                    n = (s8) self_->f_138 + 3;
                    self_->f_138 = n % 4;
                }
                break;
            }
            p = fn_800A0984(i, 2);
            if (p != NULL) {
                *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
            }
            if (p != NULL) {
                if ((s8) self_->f_139 < (s8) self_->f_13A + 2) {
                    fn_80091E9C(0xF1, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                    break;
                }
                fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                n = ((u8 *) self_)[312] + 1;
                self_->f_138 = n;
                self_->f_138 = (s8) n % 4;
                while ((lbl_8021D06C[(s8) lbl_802995E0[4]].f_02 & (1 << (s8) self_->f_138)) == 0
                       || (lbl_8021D06C[(s8) lbl_802995E0[4]].f_04 & (1 << (s8) self_->f_138)) != 0) {
                    n = ((u8 *) self_)[312] + 1;
                    self_->f_138 = n;
                    self_->f_138 = (s8) n % 4;
                }
                break;
            }
            p = fn_800A0984(i, 4);
            if (p != NULL) {
                *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
            }
            if (p != NULL) {
                if (lbl_8021D06C[(s8) lbl_802995E0[4]].f_01 != 0) {
                    fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                    self_->f_050 = 0xF;
                    break;
                }
                fn_80091E9C(0xF1, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
            }
        }
        break;
    case 0xF:
        for (i = 0; i < (s8) lbl_802995E0[0x1A]; i++) {
            p = fn_800A0984(i, 0x100);
            if (p != NULL) {
                *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
            }
            if (p != NULL) {
                fn_80091E9C(0xDF, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                self_->f_050 = 0x13;
                break;
            }
            p = fn_800A0984(i, 0x200);
            if (p != NULL) {
                *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
            }
            if (p != NULL) {
                fn_80091E9C(0xED, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                self_->f_050 = 0xC;
                break;
            }
            p = fn_800A0984(i, 8);
            if (p != NULL) {
                *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
            }
            if (p != NULL) {
                if ((s8) self_->f_139 > (s8) self_->f_13A) {
                    fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                    if ((s8) self_->f_138 < 0) {
                        self_->f_138 = 0;
                        while ((lbl_8021D06C[(s8) lbl_802995E0[4]].f_02 & (1 << (s8) self_->f_138)) == 0
                               || (lbl_8021D06C[(s8) lbl_802995E0[4]].f_04 & (1 << (s8) self_->f_138)) != 0) {
                            self_->f_138 = ((u8 *) self_)[312] + 1;
                        }
                    }
                    self_->f_050 = 0xE;
                    break;
                }
                fn_80091E9C(0xF1, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
            }
        }
        break;
    case 0x13:
        fn_6_D510(self_, 2);
        self_->f_050 = 0x14;
        self_->f_05C = lbl_6_rodata_514;
        break;
    case 0x14:
        if (self_->f_088 == 1) {
            self_->f_050 = 0x2B;
        }
        break;
    case 0x3C:
        if (self_->f_088 == 1) {
            self_->f_050 = 0x3D;
            fn_6_D4AC(self_, 6);
            fn_6_D510(self_, 0);
        }
        break;
    case 0x3D:
        if (self_->f_090 >= dat->f_24C[0].f_02 - 0x1E) {
            self_->f_05C = lbl_6_rodata_514;
            self_->f_050 = 0x3E;
            self_->f_0FE = lbl_802995E0[6];
        }
        break;
    case 0x3E:
        if (self_->f_05C >= lbl_6_rodata_59C) {
            if (self_->f_088 == 1) {
                self_->f_050 = 0x3F;
                self_->f_128 = lbl_6_rodata_510;
            }
        }
        break;
    case 0x3F:
        n = (s8) self_->f_13D;
        p = fn_800A0984(n, 0x100);
        if (p != NULL) {
            *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
        }
        if (p != NULL && self_->f_10C == 0) {
            fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
            self_->f_050 = 0x41;
            break;
        }
        p = fn_800A0984(n, 0x200);
        if (p != NULL) {
            *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
        }
        if (p != NULL) {
            fn_80091E9C(0xED, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
            fn_6_D510(self_, 1);
            lbl_802995E0[6] = self_->f_0FE;
            lbl_802995E0[7] = self_->f_0FE;
            self_->f_050 = 0x42;
            break;
        }
        p = fn_800A0984(n, 1);
        if (p != NULL) {
            *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
        }
        if (p != NULL) {
            fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
            self_->f_104 = 1;
            break;
        }
        p = fn_800A0984(n, 2);
        if (p != NULL) {
            *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
        }
        if (p != NULL) {
            fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
            self_->f_104 = -1;
            break;
        }
        break;
    case 0x40:
        k = (s8) self_->f_13D;
        p = fn_800A0984(k, 0x200);
        if (p != NULL) {
            *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
        }
        if (p != NULL) {
            fn_80091E9C(0xED, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
            self_->f_050 = 0x3F;
            break;
        }
        p = fn_800A0984(k, 8);
        if (p != NULL) {
            *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
        }
        if (p != NULL) {
            fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
            q = dat->f_5DC;
            v = *(u32 *) (q + (s8) lbl_802995E0[6] * 0xC + 4);
            if (v == 0x1002005A) {
                if ((s8) lbl_802995E0[0x20] == 0) {
                    self_->f_050 = 0x41;
                    break;
                }
                if (self_->f_0FF == 2) {
                    self_->f_050 = 0x41;
                    break;
                }
                self_->f_0FF = 2;
                break;
            }
            if ((s8) !self_->f_0FF) {
                self_->f_050 = 0x41;
                break;
            }
            self_->f_0FF = self_->f_0FF - 1;
            break;
        }
        p = fn_800A0984(k, 4);
        if (p != NULL) {
            *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
        }
        if (p != NULL) {
            fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
            q = dat->f_5DC;
            v = *(u32 *) (q + (s8) lbl_802995E0[6] * 0xC + 4);
            if (v == 0x1002005A) {
                if ((s8) lbl_802995E0[0x20] == 0) {
                    self_->f_050 = 0x41;
                    break;
                }
                if (self_->f_0FF == 4) {
                    self_->f_050 = 0x41;
                    break;
                }
                self_->f_0FF = 4;
                break;
            }
            if (((s8) lbl_802995E0[0x20] != 0 && self_->f_0FF == 4)
                || ((s8) lbl_802995E0[0x20] == 0 && self_->f_0FF == 3)) {
                self_->f_050 = 0x41;
                break;
            }
            self_->f_0FF = self_->f_0FF + 1;
            break;
        }
        p = fn_800A0984(k, 1);
        if (p != NULL) {
            *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
        }
        if (p != NULL) {
            fn_80091E9C(0xF2, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
            switch ((s8) self_->f_0FF) {
            case 0:
                n = (s8) lbl_802995E0[8] + 2;
                lbl_802995E0[8] = n % 3;
                break;
            case 1:
                switch ((s8) lbl_802995E0[8]) {
                case 0:
                    n = (s8) lbl_802995E0[0xD] + 4;
                    lbl_802995E0[0xD] = n % 5;
                    break;
                case 1:
                    n = (s8) lbl_802995E0[0xE] + 2;
                    lbl_802995E0[0xE] = n % 3;
                    break;
                case 2:
                    n = (s8) lbl_802995E0[0xF];
                    lbl_802995E0[0xF] = (n == 1) ? 9 : n - 1;
                    break;
                }
                break;
            case 2:
                lbl_802995E0[0xA] = 1 - lbl_802995E0[0xA];
                break;
            case 3:
                lbl_802995E0[0xB] = 1 - lbl_802995E0[0xB];
                break;
            case 4:
                lbl_802995E0[0xC] = 1 - lbl_802995E0[0xC];
                break;
            }
            break;
        }
        p = fn_800A0984(k, 2);
        if (p != NULL) {
            *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
        }
        if (p != NULL) {
            fn_80091E9C(0xF2, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
            switch ((s8) self_->f_0FF) {
            case 0:
                n = (s8) (lbl_802995E0[8] + 1);
                lbl_802995E0[8] = n;
                lbl_802995E0[8] = n % 3;
                break;
            case 1:
                switch ((s8) lbl_802995E0[8]) {
                case 0:
                    n = lbl_802995E0[0xD] + 1;
                    lbl_802995E0[0xD] = n;
                    lbl_802995E0[0xD] = (s8) n % 5;
                    break;
                case 1:
                    n = lbl_802995E0[0xE] + 1;
                    lbl_802995E0[0xE] = n;
                    lbl_802995E0[0xE] = (s8) n % 3;
                    break;
                case 2:
                    n = (s8) lbl_802995E0[0xF];
                    lbl_802995E0[0xF] = (n == 9) ? 1 : n + 1;
                    break;
                }
                break;
            case 2:
                lbl_802995E0[0xA] = 1 - lbl_802995E0[0xA];
                break;
            case 3:
                lbl_802995E0[0xB] = 1 - lbl_802995E0[0xB];
                break;
            case 4:
                lbl_802995E0[0xC] = 1 - lbl_802995E0[0xC];
                break;
            }
            break;
        }
        break;
    case 0x41:
        k = (s8) self_->f_13D;
        p = fn_800A0984(k, 0x100);
        if (p != NULL) {
            *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
        }
        if (p != NULL) {
            fn_80091E9C(0xDF, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
            fn_6_D510(self_, 1);
            self_->f_050 = 0x42;
            break;
        }
        p = fn_800A0984(k, 0x200);
        if (p != NULL) {
            *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
        }
        if (p != NULL) {
            fn_80091E9C(0xED, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
            self_->f_050 = 0x3F;
            break;
        }
        p = fn_800A0984(k, 8);
        if (p != NULL) {
            *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
        }
        if (p != NULL) {
            q = dat->f_5DC;
            v = *(u32 *) (q + (s8) lbl_802995E0[6] * 0xC + 4);
            if (v == 0x1002005A) {
                n = 2;
                if ((s8) lbl_802995E0[0x20] != 0) {
                    n = 4;
                }
                self_->f_0FF = n;
            } else {
                n = 3;
                if ((s8) lbl_802995E0[0x20] != 0) {
                    n = 4;
                }
                self_->f_0FF = n;
            }
            fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
            self_->f_050 = 0x40;
            break;
        }
        p = fn_800A0984(k, 4);
        if (p != NULL) {
            *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
        }
        if (p != NULL) {
            q = dat->f_5DC;
            v = *(u32 *) (q + (s8) lbl_802995E0[6] * 0xC + 4);
            if (v == 0x1002005A) {
                self_->f_0FF = 2;
            } else {
                self_->f_0FF = 0;
            }
            fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
            self_->f_050 = 0x40;
            break;
        }
        break;
    case 0x42:
        if (self_->f_088 == 1) {
            fn_6_C4F8();
            self_->f_050 = 0xA;
            fn_6_D4AC(self_, 2);
            fn_6_D510(self_, 1);
        }
        break;
    case 0x2B:
        if (self_->f_088 == 1) {
            e = (Elem *) ((u8 *) self_ + 0x2DC);
            for (i = 0; i < (s8) lbl_802995E0[0x1A]; i++) {
                e->f_00 = 1;
                e->f_12 = 0;
                e += 1;
            }
            self_->f_050 = 6;
            fn_6_D4AC(self_, 3);
            fn_6_D510(self_, ((s8) lbl_802995E0[0x1A] - 2) * 3);
        }
        break;
    case 0x2C:
        if (self_->f_088 == 1) {
            self_->f_050 = 6;
            fn_6_D4AC(self_, 3);
            fn_6_D510(self_, ((s8) lbl_802995E0[0x1A] - 2) * 3 + 1);
        }
        break;
    case 6:
        if (self_->f_088 == 1) {
            e = (Elem *) ((u8 *) self_ + 0x2DC);
            self_->f_050 = 7;
            for (i = 0; i < 4; i++) {
                if (e->f_00 == 1) {
                    b = fn_8001CC7C();
                    n = (s8) e->f_22;
                    if (n >= b || (n == -1 && fn_8001CC7C() >= 0x14)) {
                        e->f_22 = -2;
                    }
                    e->f_21 = -1;
                }
                e += 1;
            }
        }
        break;
    case 7:
        flag = 0;
        e = (Elem *) ((u8 *) self_ + 0x2DC);
        s26 = lbl_802995E0;
        for (i = 0; !flag && i < (s8) lbl_802995E0[0x1A]; i++) {
            if (self_->f_050 != 7) {
                break;
            }
            q = (u8 *) e;
            r27p = (u8 *) self_ + i * 0x3C;
            k = *(s32 *) q;
            if (k < 9 && k >= 4) {
                *(s32 *) (q + 4) = k;
            }
            switch (e->f_00) {
            case 1:
                p = fn_800A0984(i, 0x100);
                if (p != NULL) {
                    *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
                }
                if (p != NULL) {
                    if ((s8) e->f_22 == -1) {
                        fn_6_65C(i, 0xDF);
                        self_->f_13D = i;
                        self_->f_050 = 0x2D;
                        break;
                    }
                    n = (s8) lbl_802995E0[0x1A];
                    for (j = 0; j < n; j++) {
                        if (i == j) {
                            continue;
                        }
                        if ((s8) e->f_22 < 0) {
                            continue;
                        }
                        if ((s8) e->f_22 == (s8) ((u8 *) self_)[j * 0x3C + 0x2FD]) {
                            break;
                        }
                    }
                    if (j >= n) {
                        fn_6_65C(i, 0xDF);
                        e->f_21 = e->f_22;
                        e->f_00 = 3;
                        e->f_20 = 0;
                        e->f_1C = lbl_6_rodata_67C;
                        fn_6_538(self_, r27p + 0x2DC, 6);
                    } else {
                        fn_6_65C(i, 0xF1);
                    }
                    break;
                }
                p = fn_800A0984(i, 0x200);
                if (p != NULL) {
                    *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
                }
                if (p != NULL) {
                    fn_6_65C(i, 0xED);
                    fn_6_D4AC(self_, 2);
                    fn_6_D510(self_, 1);
                    self_->f_050 = 0xA;
                    flag = 1;
                    break;
                }
                p = fn_800A0984(i, 8);
                if (p != NULL) {
                    *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
                }
                if (p != NULL) {
                    fn_6_65C(i, 0xE0);
                    switch ((s8) e->f_22) {
                    case 0:
                        e->f_22 = -2;
                        break;
                    case -1:
                        if (fn_8001CC7C() != 0) {
                            e->f_22 = fn_8001CC7C() - 1;
                        } else {
                            e->f_22 = -2;
                        }
                        break;
                    case -2:
                        if (fn_8001CC7C() >= 0x14) {
                            e->f_22 = fn_8001CC7C() - 1;
                        } else {
                            e->f_22 = -1;
                        }
                        break;
                    default:
                        e->f_22 = ((s8) e->f_22 - 1) % fn_8001CC7C();
                        break;
                    }
                    break;
                }
                p = fn_800A0984(i, 4);
                if (p != NULL) {
                    *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
                }
                if (p != NULL) {
                    fn_6_65C(i, 0xE0);
                    switch ((s8) e->f_22) {
                    case -1:
                        e->f_22 = -2;
                        break;
                    case -2:
                        if (fn_8001CC7C() != 0) {
                            e->f_22 = 0;
                        } else {
                            e->f_22 = -1;
                        }
                        break;
                    default:
                        if ((s8) e->f_22 == fn_8001CC7C() - 1) {
                            if (fn_8001CC7C() >= 0x14) {
                                e->f_22 = -2;
                            } else {
                                e->f_22 = -1;
                            }
                        } else {
                            n = fn_8001CC7C();
                            j = (s8) ((u8) e->f_22 + 1);
                            e->f_22 = j;
                            e->f_22 = j % n;
                        }
                        break;
                    }
                    break;
                }
                p = fn_800A0984(i, 0x800);
                if (p != NULL) {
                    *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
                }
                if (p != NULL) {
                    if (fn_8001CC7C() < 0x14) {
                        fn_6_65C(i, 0xDF);
                        self_->f_13D = i;
                        self_->f_050 = 0x2D;
                    } else {
                        fn_6_65C(i, 0xF1);
                    }
                    break;
                }
                break;
            case 3:
                f = e->f_1C;
                if (f != lbl_6_rodata_514) {
                    f = f - lbl_80385B00[0];
                    e->f_1C = f;
                    if (f < lbl_6_rodata_514) {
                        e->f_1C = lbl_6_rodata_514;
                    }
                }
                p = fn_800A0984(i, 0x100);
                if (p != NULL) {
                    *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
                }
                if (p != NULL) {
                    fn_6_65C(i, 0xE0);
                    e->f_00 = e->f_04;
                    e->f_20 = 0;
                    break;
                }
                p = fn_800A0984(i, 0x200);
                if (p != NULL) {
                    *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
                }
                if (p != NULL) {
                    fn_6_65C(i, 0xED);
                    e->f_00 = 1;
                    e->f_20 = 0;
                    e->f_21 = -2;
                    break;
                }
                p = fn_800A0984(i, 0x400);
                if (p != NULL) {
                    *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
                }
                if (p != NULL) {
                    fn_6_65C(i, 0xE0);
                    e->f_20 = 1 - e->f_20;
                    break;
                }
                p = fn_800A0984(i, 1);
                if (p != NULL) {
                    *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
                }
                if (p != NULL) {
                    fn_6_65C(i, 0xE0);
                    n = (s8) e->f_11 + 5;
                    e->f_11 = n % 6;
                    if ((s8) e->f_11 == 5 && (s8) lbl_8029E460[0xC3] == 0) {
                        n = (s8) e->f_11 + 5;
                        e->f_11 = n % 6;
                    }
                    if ((s8) e->f_11 == 4 && (s8) lbl_8029E460[0xC2] == 0) {
                        n = (s8) e->f_11 + 5;
                        e->f_11 = n % 6;
                    }
                    fn_6_538(self_, r27p + 0x2DC, 6);
                    break;
                }
                p = fn_800A0984(i, 2);
                if (p != NULL) {
                    *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
                }
                if (p != NULL) {
                    fn_6_65C(i, 0xE0);
                    n = (u8) e->f_11 + 1;
                    e->f_11 = n;
                    e->f_11 = (s8) n % 6;
                    if (e->f_11 == 4 && (s8) lbl_8029E460[0xC2] == 0) {
                        n = (u8) e->f_11 + 1;
                        e->f_11 = n;
                        e->f_11 = (s8) n % 6;
                    }
                    if (e->f_11 == 5 && (s8) lbl_8029E460[0xC3] == 0) {
                        n = (u8) e->f_11 + 1;
                        e->f_11 = n;
                        e->f_11 = (s8) n % 6;
                    }
                    fn_6_538(self_, r27p + 0x2DC, 6);
                    break;
                }
                break;
            case 8:
                p = fn_800A0984(i, 0x100);
                if (p != NULL) {
                    *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
                }
                if (p != NULL) {
                    fn_6_65C(i, 0xE0);
                    e->f_00 = 9;
                    break;
                }
                p = fn_800A0984(i, 0x200);
                if (p != NULL) {
                    *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
                }
                if (p != NULL) {
                    fn_6_65C(i, 0xED);
                    e->f_00 = 3;
                    break;
                }
                p = fn_800A0984(i, 1);
                if (p != NULL) {
                    *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
                }
                if (p != NULL) {
                    fn_6_65C(i, 0xF2);
                    n = s26[0x13] - 1;
                    s26[0x13] = n;
                    if ((s8) n < 0) {
                        s26[0x13] = 2;
                    }
                    break;
                }
                p = fn_800A0984(i, 2);
                if (p != NULL) {
                    *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
                }
                if (p != NULL) {
                    fn_6_65C(i, 0xF2);
                    n = s26[0x13] + 1;
                    s26[0x13] = n;
                    if ((s8) n > 2) {
                        s26[0x13] = 0;
                    }
                    break;
                }
                break;
            case 9:
                n = (s8) e->f_11;
                b = fn_6_65C(i, (s8) dat->f_63C[n] + 0xE1);
                self_->f_2B0 = b;
                e->f_12 = e->f_12 + 1;
                *(u32 *) (q + 8) = 0;
                e->f_00 = 0xA;
                break;
            case 0xA:
                if (e->f_08 < e->f_0C) {
                    break;
                }
                e->f_12 = e->f_12 + 1;
                *(u32 *) (q + 8) = 0;
                e->f_00 = 0xB;
                break;
            case 0xB:
                p = fn_800A0984(i, 0x200);
                if (p != NULL) {
                    *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
                }
                if (p != NULL) {
                    n = (s8) e->f_11;
                    fn_6_65C(i, (s8) dat->f_63C[n] + 0xE7);
                    e->f_12 = 3;
                    *(u32 *) (q + 8) = 0;
                    e->f_00 = 0xC;
                    flag = 1;
                    break;
                }
                if (flag) {
                    break;
                }
                if (self_->f_080 == 0) {
                    break;
                }
                p = fn_800A0984(i, 0x1000);
                if (p != NULL) {
                    *(s32 *) (lbl_6_bss_260 + 0xB0) = 0;
                }
                if (p != NULL) {
                    flag = 1;
                    fn_80091E9C(0xEE, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                    fn_6_D510(self_, ((s8) lbl_802995E0[0x1A] - 2) * 3 + 2);
                    self_->f_050 = 8;
                    break;
                }
                break;
            case 0xC:
                if (e->f_08 < e->f_0C) {
                    break;
                }
                e->f_12 = 0;
                *(u32 *) (q + 8) = 0;
                e->f_00 = e->f_04;
                break;
            }
            e += 1;
            r27p += 0x3C;
            s26 += 1;
        }
        break;
    case 8:
        if (self_->f_088 == 1) {
            fn_80091E9C(0xEE, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
            fn_6_C90C((s32) self_);
            fn_800A0E08(0x1E);
            lbl_802995E0[0x1B] = 2;
            fn_8003CE84((s32) lbl_802B2900, (s32) self_);
            fn_8003CFD0((s32) (u8 *) lbl_802B2900, (s32) self_);
            return;
        }
        break;
    case 0x2D:
        self_->f_13C = 0x2D;
        self_->f_050 = 0x30;
    case 0x30:
        b = fn_6_4084((s32) self_, 1, 1);
        switch (b) {
        case 0x32:
        case 0x33:
            self_->f_050 = 0x2C;
            break;
        }
        break;
    case 0x3:
        break;
    case 0x4:
        break;
    case 0x10:
        break;
    case 0x11:
        break;
    case 0x12:
        break;
    case 0x15:
        break;
    case 0x16:
        break;
    case 0x17:
        break;
    case 0x18:
        break;
    case 0x19:
        break;
    case 0x1A:
        break;
    case 0x1B:
        break;
    case 0x1C:
        break;
    case 0x1D:
        break;
    case 0x1E:
        break;
    case 0x1F:
        break;
    case 0x20:
        break;
    case 0x21:
        break;
    case 0x22:
        break;
    case 0x2E:
        break;
    case 0x2F:
        break;
    case 0x31:
        break;
    case 0x32:
        break;
    case 0x33:
        break;
    case 0x34:
        break;
    case 0x35:
        break;
    case 0x36:
        break;
    case 0x37:
        break;
    case 0x38:
        break;
    case 0x39:
        break;
    case 0x3A:
        break;
    case 0x3B:
        break;
    default:
        break;
    }
    if (self_->f_1D4 != NULL) {
        if (self_->f_1D4->f_00 != NULL) {
            fn_8_4DDC(self_->f_1D4->f_00);
            if (lbl_80385AE0 & 1) {
                fn_8_4DDC(self_->f_1D4->f_00);
            }
        }
    }
}
