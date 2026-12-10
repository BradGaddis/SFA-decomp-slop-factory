#pragma scheduling on
#include "types.h"

typedef struct {
    u8 pad50[0x50];
    u8 unk50;
    u8 pad51[0x0B];
    f32 unk5C;
    u8 pad60[0x28];
    s32 unk88;
    u8 pad8C[0x0C];
    s32 unk98;
    u8 pad9C[0x18];
    f32 unkB4;
    f32 unkB8;
    u8 padBC[0x43];
    u8 unkFF;
    u8 pad100[0x28];
    f32 unk128;
    u8 pad12C[0xA8];
    u32 unk1D4;
} Obj;

typedef struct {
    u8 pad6[6];
    s8 unk6;
    u8 pad7;
    s8 unk8;
    u8 pad9[4];
    s8 unkD;
    s8 unkE;
    s8 unkF;
    u8 pad10[0x10];
    s8 unk20;
} Cfg;

extern void fn_80180218(s32, f32, f32, f32);
extern void fn_8018079C(f32, f32, f32, f32, f32, f32);
extern void fn_800A7134(f32, f32, f32, f32);
extern void fn_800A70F4(f32, f32);
extern void fn_800A8DF0(f32, f32);
extern void fn_800A6CF4(s32, void *, ...);
extern void fn_800A719C(s32, s32);
extern void fn_800A8E6C(u32, u32);
extern void fn_800A8D94(s32, s32);
extern void fn_800A8DA8(s32);
extern u32 fn_800A8E98(u32, u32, u32);
extern void fn_800A8278(u32, u32, s32);
extern void fn_800A1160(s32, s32, s32, f32);
extern void fn_800A0FF0(s32, s32, s32, f32, f32, f32);
extern s32 fn_6_9F14(void *);
extern void fn_6_A540(s32, f32);
extern void fn_6_AD04(s32, s32, f32);

extern f32 lbl_6_rodata_510;
extern f32 lbl_6_rodata_514;
extern f32 lbl_6_rodata_588;
extern f32 lbl_6_rodata_58C;
extern f32 lbl_6_rodata_590;
extern f32 lbl_6_rodata_59C;
extern u8 lbl_6_rodata_594[];
extern u8 lbl_6_rodata_5A0[];
extern f32 lbl_6_rodata_5A4;
extern f32 lbl_6_rodata_5A8;
extern f32 lbl_6_rodata_5AC;
extern f32 lbl_6_rodata_5B0;
extern f32 lbl_6_rodata_5B4;
extern f32 lbl_6_rodata_5B8;
extern u8 *lbl_6_bss_260;
__declspec(section ".data") extern u8 lbl_6_data_0[];
extern Cfg lbl_802995E0;
extern u8 lbl_802A2D0C[];


typedef struct { u32 f0; u32 f4; u32 f8; } EntC;

void fn_6_CFC(Obj *self) {
    u8 *data;
    u8 *p;
    s32 r;
    u8 *p2;
    s32 i;
    u32 t;
    u32 t2;
    f32 f;

    data = lbl_6_data_0;
    p = (u8 *)(*(u32 *)(self->unk1D4 + 0x10)) + (self->unk98 * 0x10);
    *(u8 *)(p + 8) = 1;
    if (self->unk88 != 1) {
        return;
    }
    fn_80180218(0x2000, lbl_6_rodata_588, lbl_6_rodata_58C, lbl_6_rodata_590);
    fn_800A7134(lbl_6_rodata_510, lbl_6_rodata_510, lbl_6_rodata_510,
                lbl_6_rodata_510);
    fn_800A7134(lbl_6_rodata_510, lbl_6_rodata_510, lbl_6_rodata_510,
                self->unkB8);
    fn_800A8E6C(0, 9);
    switch (*(s8 *)(lbl_802A2D0C + 6)) {
    case 1:
        fn_800A8D94(0, 0);
        fn_800A8DA8(0x27);
        break;
    default:
        fn_800A8D94(-2, 0);
        fn_800A8DA8(0x18);
        break;
    }
    fn_800A8278(0x280,
                fn_800A8E98(*(u32 *)(lbl_6_bss_260 + 0x4C),
                            (u32)lbl_6_rodata_594, *(u8 *)(lbl_802A2D0C + 6) != 1),
                3);
    fn_800A8DA8(0);
    fn_800A7134(lbl_6_rodata_510, lbl_6_rodata_510, lbl_6_rodata_510,
                lbl_6_rodata_510);
    switch (self->unk50) {
    case 0x3E:
        f = self->unk5C / lbl_6_rodata_59C;
        self->unk128 = f;
        if (fn_6_9F14(self) != 0) {
            break;
        }
        fn_6_A540(lbl_802995E0.unk6, self->unk128);
        fn_6_AD04(lbl_802995E0.unk6, 0, self->unk128);
        switch ((s8) self->unk50) {
        case 0x3F:
            break;
        default:
            goto cend;
        }
            fn_800A1160(0x1002001F, 0xE0, 0x58,
                        self->unk128 * self->unkB4);
            fn_800A1160(0x10020010, 4, 0x95,
                        self->unk128 * self->unkB4);
            fn_800A1160(0x10020011, 0x267, 0x95,
                        self->unk128 * self->unkB4);
        break;
    case 0x3F:
        if (fn_6_9F14(self) != 0) {
            break;
        }
        fn_6_A540(lbl_802995E0.unk6, self->unk128);
        fn_6_AD04(lbl_802995E0.unk6, 0, self->unk128);
        switch ((s8) self->unk50) {
        case 0x3F:
            break;
        default:
            goto cend;
        }
            fn_800A1160(0x1002001F, 0xE0, 0x58,
                        self->unk128 * self->unkB4);
            fn_800A1160(0x10020010, 4, 0x95,
                        self->unk128 * self->unkB4);
            fn_800A1160(0x10020011, 0x267, 0x95,
                        self->unk128 * self->unkB4);
        break;
    case 0x41:
    case 0x40:
        if (fn_6_9F14(self) == 0) {
            fn_6_A540(lbl_802995E0.unk6, self->unk128);
            fn_6_AD04(lbl_802995E0.unk6, 0,
                      self->unk128);
            switch ((s8) self->unk50) {
            case 0x3F:
                break;
            default:
                goto c40after;
            }
                fn_800A1160(0x1002001F, 0xE0, 0x58,
                            self->unk128 * self->unkB4);
                fn_800A1160(0x10020010, 4, 0x95,
                            self->unk128 * self->unkB4);
                fn_800A1160(0x10020011, 0x267, 0x95,
                            self->unk128 * self->unkB4);
        }
    c40after:
        fn_800A1160(0x10020071, 0xA4, 0x32, lbl_6_rodata_510);
        i = 0;
        p2 = (u8 *)&lbl_802995E0;
        r = 0x5E;
        do {
            fn_800A719C(0x143, r);
            fn_800A8E6C(0x143, r);
            fn_800A70F4(lbl_6_rodata_510, lbl_6_rodata_510);
            fn_800A8DF0(lbl_6_rodata_510, lbl_6_rodata_510);
            switch (i) {
            case 0:
                if (*(s8 *)(p2 + 8) != 1) {
                    fn_800A8DF0(lbl_6_rodata_510, lbl_6_rodata_510);
                }
                t = *(u32 *)((u8 *)data + 0x9A4 +
                             ((s8) * (p2 + 8) * 4));
                fn_800A8E6C(0x143, r);
                switch (*(s8 *)(lbl_802A2D0C + 6)) {
                case 1:
                    fn_800A8D94(0, 0);
                    fn_800A8DA8(0x27);
                    break;
                default:
                    fn_800A8D94(-2, 0);
                    fn_800A8DA8(0x18);
                    break;
                }
                fn_800A8278(0x86,
                            fn_800A8E98(*(u32 *)(lbl_6_bss_260 + 0x4C), t,
                                        *(u8 *)(lbl_802A2D0C + 6) != 1),
                            3);
                fn_800A8DA8(0);
                break;
            case 1:
                switch (lbl_802995E0.unk8) {
                case 0:
                    fn_800A6CF4(0x86, lbl_6_rodata_5A0,
                                (s32) * ((s8 *)data + 0x9B0 +
                                         lbl_802995E0.unkD));
                    break;
                case 1:
                    fn_800A6CF4(0x86, lbl_6_rodata_5A0,
                                (s32) * ((s8 *)data + 0x9B8 +
                                         lbl_802995E0.unkE));
                    break;
                case 2:
                    fn_800A6CF4(0x86, lbl_6_rodata_5A0,
                                (s32) lbl_802995E0.unkF);
                    break;
                }
                break;
            case 2:
            case 3:
            case 4:
                t2 = *(u32 *)((u8 *)data + 0x9BC +
                              ((s8) * (p2 + 8) * 4));
                fn_800A8E6C(0x143, r);
                switch (*(s8 *)(lbl_802A2D0C + 6)) {
                case 1:
                    fn_800A8D94(0, 0);
                    fn_800A8DA8(0x27);
                    break;
                default:
                    fn_800A8D94(-2, 0);
                    fn_800A8DA8(0x18);
                    break;
                }
                fn_800A8278(0x86,
                            fn_800A8E98(*(u32 *)(lbl_6_bss_260 + 0x4C), t2,
                                        *(u8 *)(lbl_802A2D0C + 6) != 1),
                            3);
                fn_800A8DA8(0);
                break;
            }
            if (self->unk50 == 0x40 &&
                i == (s8) self->unkFF) {
                fn_800A1160(0x10020010, 0x146, r - 1, self->unkB4);
                fn_800A1160(0x10020011, 0x1AF, r - 1, self->unkB4);
            }
            i++;
            r += 0x1F;
            p2++;
        } while (i < 5);
        if (lbl_802995E0.unk20 == 0) {
            fn_800A0FF0(0x10020077, 0xB0, 0xD8, lbl_6_rodata_510,
                        lbl_6_rodata_5A4, lbl_6_rodata_5A8);
        }
        {
        u32 *rp = (u32 *)((u8 *)data + 0x5DC);
        rp = (u32 *)((u8 *)rp + lbl_802995E0.unk6 * 0xC);
        if ((u32)(rp[1] - 0x10020000) == 0x5A) {
            fn_800A0FF0(0x10020077, 0xB0, 0x5C, lbl_6_rodata_510,
                        lbl_6_rodata_5A4, lbl_6_rodata_5A8);
            fn_800A0FF0(0x10020077, 0xB0, 0x7B, lbl_6_rodata_510,
                        lbl_6_rodata_5A4, lbl_6_rodata_5A8);
            fn_800A0FF0(0x10020077, 0xB0, 0xB9, lbl_6_rodata_510,
                        lbl_6_rodata_5A4, lbl_6_rodata_5A8);
        }
        }
        if (self->unk50 == 0x41) {
            fn_800A1160(0x1002003C, 0xFC, 0x100, self->unkB4);
        }
        break;
    case 0x42:
        if (self->unk5C >= lbl_6_rodata_59C) {
            f = lbl_6_rodata_514;
        } else {
            f = lbl_6_rodata_510 - (self->unk5C / lbl_6_rodata_59C);
        }
        self->unk128 = f;
        if (fn_6_9F14(self) != 0) {
            break;
        }
        fn_6_A540(lbl_802995E0.unk6, self->unk128);
        fn_6_AD04(lbl_802995E0.unk6, 0, self->unk128);
        switch ((s8) self->unk50) {
        case 0x3F:
            break;
        default:
            goto cend;
        }
            fn_800A1160(0x1002001F, 0xE0, 0x58,
                        self->unk128 * self->unkB4);
            fn_800A1160(0x10020010, 4, 0x95,
                        self->unk128 * self->unkB4);
            fn_800A1160(0x10020011, 0x267, 0x95,
                        self->unk128 * self->unkB4);
        break;
    }
cend:
    fn_8018079C(lbl_6_rodata_514, lbl_6_rodata_5AC, lbl_6_rodata_5B0,
                lbl_6_rodata_514, lbl_6_rodata_5B4, lbl_6_rodata_5B8);
}
