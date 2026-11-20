#include "types.h"

/* 0x10-byte entry at arg0+0x190 */
typedef struct E190 {
    s16 f0;
    s16 f2;
    s16 f4;
    s8  f6;
    s8  pad7;
    s32 pad8;
    s32 padC;
} E190;

/* entry at arg0+0x1C0, stride 0x4C */
typedef struct E1C0 {
    u8  pad0[0x20];
    s32 f20;
    s32 f24;
    u8  pad28[0x30 - 0x28];
    s32 f30;
    s32 f34;
    u8  pad38[0x48 - 0x38];
    s32 f48;
} E1C0;

typedef struct Obj {
    u8 pad0[0x34];
    s32 f34;
    s32 *f38;
    s32 f3C;
    s32 f40;
    u8 pad44[0xBC - 0x44];
    u32 fBC;
    u8 padC0[0xE8 - 0xC0];
    s32 fE8;
    u8 padEC[0xF8 - 0xEC];
    f32 fF8;
    s32 fFC;
    u8 pad100[0x110 - 0x100];
    f32 f110;
    f32 f114;
    s32 f118;
    s32 f11C;
    s32 f120;
    s32 f124;
    s32 f128;
    s32 f12C;
    s32 f130;
    u8 pad134[0x138 - 0x134];
    s32 f138;
    u8 pad13C[0x140 - 0x13C];
    s32 f140;
    u8 pad144[0x148 - 0x144];
    s32 f148;
    s32 f14C;
    u32 f150;
    u32 f154;
    s32 f158;
    s32 f15C;
    s32 f160;
    u8 pad164[0x18C - 0x164];
    f32 f18C;
    E190 *f190;
    u8 pad194[0x1C0 - 0x194];
    struct E1C0 *f1C0;
} Obj;

extern s32 fn_8001AF34(void);
extern s32 *fn_9_170(void *);
extern void fn_8_4E04(void);
extern void fn_800A0E4C(u32, u32);
extern void fn_800AC958(s32);
extern s32 fn_800C3A04(void *);
extern void fn_800C3AF8(s32);
extern void fn_800C3B24(s32, s32, s32);
extern s32 fn_8_7CC0(void);
extern s32 fn_8_40D0(u32, s32);
extern void fn_8_4144(u32, s32, s32, s32);
extern void fn_8_4174(u32, s32, s32);
extern void fn_8_4DDC(u32);
extern void fn_800A0E08(s32);
extern void fn_8003CE84(void *, void *);
extern void fn_8003CFD0(void *, void *);
extern u32 fn_801EFB1C(f32);

extern s8 lbl_80386148;
extern s32 lbl_80385AF4;
extern f32 lbl_80385B00;
extern s32 lbl_9_bss_274;
extern s32 lbl_9_bss_2E8;
extern f64 lbl_9_rodata_128;
extern f32 lbl_9_rodata_160;
extern f32 lbl_9_rodata_170;
extern f32 lbl_9_rodata_CC;
extern f32 lbl_9_rodata_D0;
extern f64 lbl_9_rodata_D8;

typedef struct D0C { u8 pad0[4]; u8 b4; u8 b5; } D0C;
extern D0C lbl_802A2D0C;
typedef struct B60 { u8 pad0[0x140]; u8 b140; } B60;
extern B60 lbl_802A2B60;
typedef struct A8B0 { u8 pad0[0x10]; s32 w10; } A8B0;
extern A8B0 lbl_8029A8B0;
extern u8 lbl_802B2900;

void fn_9_19B0(Obj *arg0)
{
    s32 temp_r0;
    s32 i;
    s32 j;
    s32 v;
    u32 u;
    s32 idx118;
    E1C0 *e;

    temp_r0 = arg0->f34;
    if (temp_r0 == 1) {
        goto block_9;
    }
    if (temp_r0 < 1) {
        if (temp_r0 >= 0) {
            goto block_6;
        }
        goto block_27;
    }
    if (temp_r0 >= 3) {
        goto block_27;
    }
    goto block_26;

block_6:
    if (fn_8001AF34() == 0) {
        arg0->f38 = fn_9_170(arg0);
        arg0->f34 = arg0->f34 + 1;
        goto block_9;
    }
    return;

block_9:
    if ((u32)(*arg0->f38 + 0x10000) != 0xFFFFU) {
        return;
    }
    lbl_80386148 = 0;
    lbl_80385AF4 = 0x1E;
    if (arg0->fBC != 0U) {
        fn_8_4E04();
    }
    if (lbl_802A2D0C.b4 != 0) {
        s32 b = (s32)lbl_802A2B60.b140;
        if (b < 5) {
            if (b == 0) goto b_8;
            if (b < 0) goto b_7;
            if (b >= 3) goto b_8;
            goto b_7;
        } else {
            if (b == 8) goto b_7;
            if (b >= 8) goto b_7;
            if (b >= 7) goto b_8;
            goto b_7;
        }
    b_8:
        fn_800A0E4C(8U, 1U);
        goto after_b;
    b_7:
        fn_800A0E4C(7U, 1U);
    }
after_b:
    arg0->f34 = arg0->f34 + 1;
    goto block_27;

block_26:
    fn_800AC958(fn_800C3A04(arg0));
    arg0->f34 = arg0->f34 + 1;

block_27:
    if (arg0->f160 != 0) {
        arg0->f114 += lbl_80385B00;
    } else {
        if (arg0->f110 >= lbl_9_rodata_170) {
            arg0->f160 = 1;
        }
    }
    arg0->f110 += lbl_80385B00;

    if (arg0->fBC != 0U) {
        s32 thr;
        v = fn_8_7CC0();
        if (v > lbl_9_bss_2E8) {
            lbl_9_bss_2E8 = v;
        }
        arg0->fE8 = fn_8_40D0(arg0->fBC, 0);
        thr = (s32)(arg0->f190[lbl_9_bss_274].f2 - 1);
        if (arg0->fE8 >= thr) {
            fn_8_4144(arg0->fBC, 0, thr, 0);
            fn_8_4174(arg0->fBC, 0, 0);
            arg0->fFC = 1;
        }
        if (arg0->f148 == 0) {
            i = 0;
            j = 0;
            do {
                E190 *p = (E190 *)((u8 *)arg0->f190 + j);
                if ((s8)p->f6 == 0) {
                    if (arg0->f110 >= (f32)p->f4) {
                        lbl_9_bss_274 = i;
                        fn_8_4144(arg0->fBC, 0, (s32)((s16 *)((u8 *)arg0->f190 + j))[0] - 1, 0);
                        fn_8_4174(arg0->fBC, 0, 0);
                        arg0->fE8 = (s32)arg0->f190[lbl_9_bss_274].f0 - 1;
                        arg0->f190[lbl_9_bss_274].f6 = 1;
                        arg0->fFC = 0;
                        if (i == 0) {
                            arg0->fF8 = lbl_9_rodata_CC;
                        }
                    }
                }
                i++;
                j += 0x10;
            } while (i < 8);
        }
    }

    if (arg0->f148 != 0) {
        fn_800A0E08(0x5A);
        if (arg0->fFC == 0) {
            goto block_123;
        }
        fn_8003CE84(&lbl_802B2900, arg0);
        fn_8003CFD0(&lbl_802B2900, arg0);
        return;
    }

    if (lbl_8029A8B0.w10 & 0x1000) {
        fn_800C3AF8(arg0->f40);
        arg0->f148 = 1;
        lbl_9_bss_274 = 7;
        fn_8_4144(arg0->fBC, 0, (s32)arg0->f190[7].f0 - 1, 0);
        fn_8_4174(arg0->fBC, 0, 0);
        arg0->fE8 = (s32)arg0->f190[lbl_9_bss_274].f0 - 1;
        arg0->f190[lbl_9_bss_274].f6 = 1;
        arg0->fFC = 0;
        goto block_78;
    }

    if (lbl_8029A8B0.w10 & 0x100) {
        u32 v20w;
        if (lbl_9_bss_274 == 0) {
            if (arg0->fFC == 0) {
                goto block_64;
            }
        }
        fn_800C3AF8(arg0->f40);
        arg0->f118 = arg0->f118 + 1;
        goto loop_54_entry;
    loop_52:
        if ((u16)v20w == 2U) {
            goto block_55;
        }
        arg0->f118 = arg0->f118 + 1;
    loop_54_entry:
        v20w = *(u32 *)((u8 *)arg0->f1C0 + arg0->f118 * 0x4C + 0x20);
        if ((u16)v20w != 0U) {
            goto loop_52;
        }
    block_55:
        idx118 = arg0->f118;
        if (arg0->f148 != 0) {
            goto block_78;
        }
        arg0->f11C = idx118;
        e = (&arg0->f1C0[arg0->f118]);
        if ((u16)e->f20 == 2U) {
            arg0->f150 = (u32)e->f24;
            arg0->f110 = (f32)arg0->f150;
            arg0->f128 = -1;
            arg0->f12C = -1;
            arg0->f14C = 0;
            arg0->f140 = 1;
            arg0->f130 = 2;
            arg0->f118 = arg0->f118 - 1;
            goto block_78;
        } else {
            arg0->f128 = e->f30;
            arg0->f12C = arg0->f1C0[arg0->f118].f34;
            e = (&arg0->f1C0[arg0->f118]);
            arg0->f14C = *(s32 *)((u8 *)e + 0x70) - e->f24;
            arg0->f11C = arg0->f11C + 1;
            arg0->f140 = 1;
            if (arg0->f128 == -1 && arg0->f12C == -1) {
                goto block_78;
            }
            if (arg0->f128 == arg0->f120 && arg0->f12C == arg0->f124) {
                arg0->f110 = (f32)(u32)arg0->f1C0[arg0->f118].f24;
                arg0->f118 = arg0->f118 - 1;
                arg0->f150 = fn_801EFB1C(arg0->f110);
                arg0->f130 = 0;
                goto block_78;
            } else {
                u32 f154v = arg0->f154;
                s32 f128v = arg0->f128;
                arg0->f120 = f128v;
                arg0->f124 = arg0->f12C;
                {
                    f32 f110v;
                    f110v = (f32)f154v;
                    f110v += (f32)(u32)arg0->f1C0[arg0->f118].f24;
                    arg0->f110 = f110v;
                }
                arg0->f114 = (f32)arg0->f154;
                arg0->f150 = fn_801EFB1C(arg0->f110 - (f32)arg0->f154);
                arg0->f138 = arg0->f1C0[arg0->f118].f48;
                arg0->f130 = 4;
                goto block_78;
            }
        }
    }

block_64:
    if (arg0->f148 == 0) {
        f32 f110 = arg0->f110;
        E1C0 *e11c = (&arg0->f1C0[(arg0->f11C)]);
        u32 t24 = (u32)e11c->f24;
        if (f110 >= (f32)t24) {
            if ((u16)e11c->f20 == 2U) {
                goto block_78;
            }
            arg0->f140 = 1;
            arg0->f128 = arg0->f1C0[arg0->f11C].f30;
            arg0->f12C = arg0->f1C0[arg0->f11C].f34;
            if (arg0->f11C == 0) {
                arg0->f118 = arg0->f11C;
                {
                    E1C0 *e118 = &arg0->f1C0[arg0->f118];
                    arg0->f14C = *(s32 *)((u8 *)e118 + 0x70) - e118->f24;
                }
                arg0->f120 = arg0->f128;
                arg0->f124 = arg0->f12C;
                arg0->f150 = fn_801EFB1C(arg0->f110 - (f32)(arg0->f154 * 2));
                {
                    f32 cc = lbl_9_rodata_CC;
                    arg0->f130 = 4;
                    arg0->f114 = cc;
                }
                arg0->f138 = arg0->f1C0[arg0->f118].f48;
            } else {
                arg0->f150 = fn_801EFB1C(arg0->f110);
                arg0->f130 = 0;
            }
            arg0->f11C = arg0->f11C + 1;
            goto block_78;
        } else {
            if (f110 >= (f32)(t24 - 0x14)) {
                arg0->f128 = e11c->f30;
                arg0->f12C = arg0->f1C0[arg0->f11C].f34;
                if (arg0->f128 == arg0->f120 && arg0->f12C == arg0->f124) {
                    goto block_78;
                }
                arg0->f140 = 1;
                arg0->f150 = fn_801EFB1C(arg0->f110);
                arg0->f130 = 0;
                if (arg0->f128 == -1 && arg0->f12C == -1) {
                    arg0->f138 = 0;
                }
                arg0->f158 = 0xE;
                arg0->f15C = 0x1C;
                arg0->f11C = arg0->f11C + 1;
            }
        }
    }

block_78:
    if (arg0->f148 == 0 && arg0->f140 != 0) {
        f32 f110b = arg0->f110;
        u32 r31 = fn_801EFB1C(f110b - (f32)arg0->f150);
        s32 s130 = arg0->f130;
        if (s130 == 3) {
            goto case_3;
        }
        if (s130 >= 3) {
            goto s130_ge3;
        }
        if (s130 == 1) {
            goto case_1;
        }
        if (s130 >= 1) {
            goto case_2;
        }
        if (s130 >= 0) {
            goto case_0;
        }
        goto block_123;
    s130_ge3:
        if (s130 == 5) {
            goto case_5;
        }
        if (s130 >= 5) {
            goto block_123;
        }
        goto case_4;
    case_0:
        if (arg0->f128 == arg0->f120 && arg0->f12C == arg0->f124) {
            f32 cc = lbl_9_rodata_CC;
            arg0->f118 = arg0->f118 + 1;
            {
                E1C0 *e2 = &arg0->f1C0[arg0->f118];
                arg0->f14C = *(s32 *)((u8 *)e2 + 0x70) - e2->f24;
            }
            arg0->f114 = cc;
            arg0->f138 = arg0->f1C0[arg0->f118].f48;
            if (lbl_802A2D0C.b5 != 0) {
                fn_800C3B24(arg0->f40, arg0->f138 - 1, 0);
            }
            arg0->f140 = 0;
            goto block_123;
        } else {
            if (lbl_802A2D0C.b5 != 0) {
                if (arg0->f1C0[arg0->f118 + 1].f20 & 0x40000) {
                    fn_800C3B24(arg0->f40, arg0->f138, 0);
                }
            }
            arg0->f130 = arg0->f130 + 1;
        }
    case_1:
        if (r31 >= arg0->f154) {
            arg0->f18C = lbl_9_rodata_D0;
            arg0->f130 = arg0->f130 + 1;
        } else {
            arg0->f18C = lbl_9_rodata_D0 - ((f32)(arg0->f154 - r31) / (f32)arg0->f154);
            goto block_123;
        }
    case_2:
        arg0->f118 = arg0->f118 + 1;
        if ((u16)arg0->f1C0[arg0->f118].f20 == 2U) {
            if (arg0->f148 == 0) {
                lbl_9_bss_274 = 7;
                fn_8_4144(arg0->fBC, 0, (s32)arg0->f190[7].f0 - 1, 0);
                fn_8_4174(arg0->fBC, 0, 0);
                arg0->fE8 = (s32)arg0->f190[lbl_9_bss_274].f0 - 1;
                arg0->f190[lbl_9_bss_274].f6 = 1;
                arg0->fFC = 0;
                arg0->f148 = 1;
            }
        } else {
            if (arg0->f128 != arg0->f120) {
                arg0->f120 = arg0->f128;
                arg0->f128 = -1;
            } else {
                arg0->f120 = arg0->f128;
            }
            if (arg0->f12C != arg0->f124) {
                arg0->f124 = arg0->f12C;
                arg0->f12C = -1;
            } else {
                arg0->f124 = arg0->f12C;
            }
            {
                E1C0 *e3 = (&arg0->f1C0[arg0->f118]);
                arg0->f14C = *(s32 *)((u8 *)e3 + 0x70) - e3->f24;
            }
            arg0->f114 = lbl_9_rodata_CC;
            arg0->f130 = arg0->f130 + 1;
        }
    case_3:
        if (r31 >= arg0->f154 * 2) {
            arg0->f18C = lbl_9_rodata_CC;
            arg0->f130 = arg0->f130 + 1;
        } else {
            arg0->f18C = (f32)((f32)(arg0->f154 * 2 - r31) / (f32)arg0->f154);
            goto block_123;
        }
    case_4:
        if (r31 >= (u32)(arg0->f158 + arg0->f154 * 2)) {
            arg0->f138 = arg0->f1C0[arg0->f118].f48;
            arg0->f130 = arg0->f130 + 1;
        } else {
            goto block_123;
        }
    case_5:
        if (r31 >= (u32)(arg0->f15C + arg0->f154 * 2)) {
            if (lbl_802A2D0C.b5 != 0) {
                if (!(arg0->f1C0[arg0->f118].f20 & 0x40000)) {
                    fn_800C3B24(arg0->f40, arg0->f138 - 1, 0);
                }
            }
            if (arg0->f118 == 0) {
                arg0->f110 -= lbl_9_rodata_160;
            }
            arg0->f140 = 0;
        }
    }

block_123:
    if (arg0->fBC != 0U) {
        fn_8_4DDC(arg0->fBC);
        if (lbl_80385AF4 < 0x32) {
            fn_8_4DDC(arg0->fBC);
        }
    }
    return;
}