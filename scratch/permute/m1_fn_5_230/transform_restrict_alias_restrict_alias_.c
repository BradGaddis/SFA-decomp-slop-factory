#include "types.h"

extern void fn_8015F4C0(u8, u8, u8);
extern s32 fn_8015F49C(s32, s32);
extern void fn_8015F4EC(const char *, ...);
extern u32 fn_80127DF4(u32);
extern void fn_5_1130(u32);
extern void fn_5_10E0(u8 *, void *);
extern u32 fn_8012BAC4(u32, u32, u32, u32, u32);
extern u32 fn_8012A2DC(u32, u32, u32, u32, u32);
extern u32 fn_801292EC(u32, u32, u32, u32, u32);
extern u32 fn_80128378(u32, u32, u32, u32, u32);
extern u32 fn_80127E34(u32, u32, u32);
extern u32 fn_80129BE4(u32, u32);
extern void fn_8003CFD0(void *, void *);
extern void *memset(void *, s32, u32);

extern u8 lbl_8029A8B0[];
extern u8 lbl_802B2900[];

extern u8 lbl_5_rodata_70[];
extern u8 lbl_5_rodata_84[];
extern u8 lbl_5_rodata_98[];
extern u8 lbl_5_rodata_AC[];
extern u8 lbl_5_rodata_C0[];
extern u8 lbl_5_rodata_CC[];
extern u8 lbl_5_rodata_D4[];
extern u8 lbl_5_rodata_E0[];
extern u8 lbl_5_rodata_EC[];
extern u8 lbl_5_rodata_F4[];
extern u8 lbl_5_rodata_104[];
extern u8 lbl_5_rodata_120[];
extern u8 lbl_5_rodata_130[];
extern u8 lbl_5_rodata_164[];
extern u8 lbl_5_rodata_178[];
extern u8 lbl_5_rodata_188[];
extern u8 lbl_5_rodata_190[];
extern u8 lbl_5_rodata_1AC[];
extern u8 lbl_5_rodata_1D0[];
extern u8 lbl_5_rodata_1EC[];
extern u8 lbl_5_rodata_204[];
extern u8 lbl_5_rodata_214[];
extern u8 lbl_5_rodata_230[];
extern u8 lbl_5_rodata_268[];
extern u8 lbl_5_rodata_280[];
extern u8 lbl_5_rodata_294[];
extern u8 lbl_5_rodata_2AC[];
extern u8 lbl_5_rodata_2D4[];
extern u8 lbl_5_rodata_2E4[];
extern u8 lbl_5_rodata_2FC[];
extern u8 lbl_5_rodata_32C[];
extern u8 lbl_5_rodata_344[];

void fn_5_230(u8 * __restrict self) {
    u8 *self_ = self;
    s32 nCheck;

    fn_8015F4C0(0xff, 0xff, 0xff);
    fn_8015F49C(10, 4);
    fn_8015F4EC((const char *)lbl_5_rodata_70);
    fn_8015F49C(10, 5);
    fn_8015F49C(10, 6);
    fn_8015F4EC((const char *)lbl_5_rodata_84, *(s32 *)(self_ + 0x98));
    fn_8015F49C(10, 7);
    *(s32 *)(self_ + 0x98) += 1;
    fn_8015F49C(10, 8);
    fn_5_1130(fn_80127DF4(0));
    fn_8015F49C(10, 9);
    nCheck = 10;
    switch (*(u32 *)(self_ + 0x34)) {
    case 0:
        *(u32 *)(self_ + 0x34) += 1;
        break;
    case 1: {
        s32 i;
        fn_8015F49C(10, 10);
        fn_8015F4EC((const char *)lbl_5_rodata_98);
        nCheck = 11;
        for (i = 0; i < 6; i++) {
            if (i == *(s32 *)(self_ + 0x40)) {
                fn_8015F4C0(0xff, 0, 0);
            } else {
                fn_8015F4C0(0xff, 0xff, 0xff);
            }
            fn_8015F49C(10, nCheck++);
            switch (i) {
            case 0:
                fn_8015F4EC((const char *)lbl_5_rodata_AC);
                break;
            case 1:
                fn_8015F4EC((const char *)lbl_5_rodata_C0);
                break;
            case 2:
                fn_8015F4EC((const char *)lbl_5_rodata_CC);
                break;
            case 3:
                fn_8015F4EC((const char *)lbl_5_rodata_D4);
                break;
            case 4:
                fn_8015F4EC((const char *)lbl_5_rodata_E0);
                break;
            case 5:
                fn_8015F4EC((const char *)lbl_5_rodata_EC);
                break;
            }
        }
        fn_8015F4C0(0xff, 0xff, 0xff);
        if (*(u32 *)(lbl_8029A8B0 + 0x10) & 0x8) {
            *(s32 *)(self_ + 0x40) -= 1;
        }
        if (*(s32 *)(self_ + 0x40) < 0) {
            *(s32 *)(self_ + 0x40) = 5;
        }
        if (*(u32 *)(lbl_8029A8B0 + 0x10) & 0x4) {
            *(s32 *)(self_ + 0x40) += 1;
        }
        if (*(s32 *)(self_ + 0x40) > 5) {
            *(s32 *)(self_ + 0x40) = 0;
        }
        if (*(u32 *)(lbl_8029A8B0 + 0x10) & 0x100) {
            switch (*(s32 *)(self_ + 0x40)) {
            case 0:
                *(u32 *)(self_ + 0x34) = 2;
                break;
            case 1:
                *(u32 *)(self_ + 0x34) = 0xb;
                break;
            case 2:
                *(u32 *)(self_ + 0x34) = 0x15;
                break;
            case 3:
                *(u32 *)(self_ + 0x34) = 0x1f;
                break;
            case 4:
                *(u32 *)(self_ + 0x34) = 0x29;
                break;
            case 5:
                fn_8003CFD0(&lbl_802B2900, self_);
                break;
            }
        }
        break;
    }
    case 2:
        memset(*(void **)(self_ + 0x38), 0, *(u32 *)(self_ + 0x3c));
        *(u32 *)(self_ + 0x78) = fn_8012BAC4((u32)self_, (u32)lbl_5_rodata_F4,
                                            *(u32 *)(self_ + 0x38),
                                            *(u32 *)(self_ + 0x3c),
                                            (u32)fn_5_10E0);
        *(u32 *)(self_ + 0x34) += 1;
        break;
    case 3: {
        s32 i;
        u8 *buf;
        if (*(u32 *)(self_ + 0x78) != 0) {
            fn_8015F49C(10, 11);
            fn_8015F4EC((const char *)lbl_5_rodata_104,
                        *(u32 *)(*(u32 *)(self_ + 0x78) + 0x34));
            nCheck = 12;
        }
        if (*(s32 *)(self_ + 0x84) == 0xf) {
            fn_8015F49C(10, nCheck++);
            fn_8015F4EC((const char *)lbl_5_rodata_120);
            fn_8015F49C(10, nCheck++);
            fn_8015F4EC((const char *)lbl_5_rodata_130);
            fn_8015F49C(10, nCheck++);
        }
        if (*(u32 *)(self_ + 0x78) == 0) {
            fn_8015F49C(10, nCheck++);
            fn_5_1130(*(u32 *)(self_ + 0x84));
            if (*(s32 *)(self_ + 0x84) == 0x11) {
                fn_8015F49C(10, nCheck++);
                fn_8015F4EC((const char *)lbl_5_rodata_164);
            } else if (*(s32 *)(self_ + 0x84) == 0) {
                fn_8015F4EC((const char *)lbl_5_rodata_178);
                buf = *(u8 **)(self_ + 0x38);
                fn_8015F49C(10, nCheck++);
                i = 0;
                while (i < *(s32 *)(self_ + 0x3c)) {
                    fn_8015F4EC((const char *)lbl_5_rodata_188, *buf);
                    if (i % 16 == 15) {
                        fn_8015F49C(10, nCheck++);
                    }
                    buf += 1;
                    if (i >= 0xff) {
                        break;
                    }
                    i += 1;
                }
            }
        }
        if (*(s32 *)(self_ + 0x84) == 7) {
            nCheck++;
            fn_8015F49C(10, nCheck);
            fn_8015F4EC((const char *)lbl_5_rodata_190);
            if (*(u32 *)(lbl_8029A8B0 + 0x10) & 0x100) {
                *(u32 *)(self_ + 0x34) = 0xb;
            } else if (*(u32 *)(lbl_8029A8B0 + 0x10) & 0x200) {
                *(u32 *)(self_ + 0x34) = 0;
            }
            break;
        }
        if (*(s32 *)(self_ + 0x84) == 5) {
            nCheck++;
            fn_8015F49C(10, nCheck++);
            fn_8015F4EC((const char *)lbl_5_rodata_1AC);
            fn_8015F49C(10, nCheck);
            fn_8015F4EC((const char *)lbl_5_rodata_190);
            if (*(u32 *)(lbl_8029A8B0 + 0x10) & 0x100) {
                *(u32 *)(self_ + 0x34) = 0x29;
            } else if (*(u32 *)(lbl_8029A8B0 + 0x10) & 0x200) {
                *(u32 *)(self_ + 0x34) = 0;
            }
            break;
        }
        if (*(s32 *)(self_ + 0x84) == 0x12) {
            nCheck++;
            fn_8015F49C(10, nCheck++);
            fn_8015F4EC((const char *)lbl_5_rodata_1D0);
            fn_8015F49C(10, nCheck++);
            fn_8015F4EC((const char *)lbl_5_rodata_1EC);
            fn_8015F49C(10, nCheck);
            fn_8015F4EC((const char *)lbl_5_rodata_190);
            if (*(u32 *)(lbl_8029A8B0 + 0x10) & 0x100) {
                *(u32 *)(self_ + 0x34) = 0x20;
            } else if (*(u32 *)(lbl_8029A8B0 + 0x10) & 0x200) {
                *(u32 *)(self_ + 0x34) = 0;
            }
            break;
        }
        if (*(u32 *)(lbl_8029A8B0 + 0x10) & 0x100) {
            *(u32 *)(self_ + 0x34) = 0;
        }
        break;
    }
    case 11: {
        s32 i;
        u8 *buf;
        buf = *(u8 **)(self_ + 0x38);
        i = 0;
        while (i < *(s32 *)(self_ + 0x3c)) {
            *buf++ = i++;
        }
        *(u32 *)(self_ + 0x78) = fn_8012A2DC((u32)self_, (u32)lbl_5_rodata_F4,
                                            *(u32 *)(self_ + 0x38),
                                            *(u32 *)(self_ + 0x3c),
                                            (u32)fn_5_10E0);
        *(u32 *)(self_ + 0x34) += 1;
        break;
    }
    case 12:
        if (*(u32 *)(self_ + 0x78) != 0) {
            fn_8015F49C(10, 11);
            fn_8015F4EC((const char *)lbl_5_rodata_104,
                        *(u32 *)(*(u32 *)(self_ + 0x78) + 0x34));
            nCheck = 12;
        }
        if (*(s32 *)(self_ + 0x84) == 9) {
            fn_8015F49C(10, nCheck++);
            fn_5_1130(*(u32 *)(self_ + 0x84));
            fn_8015F49C(10, nCheck++);
            fn_8015F4EC((const char *)lbl_5_rodata_130);
        }
        if (*(u32 *)(self_ + 0x78) == 0) {
            fn_8015F49C(10, nCheck);
            fn_5_1130(*(u32 *)(self_ + 0x84));
            if (*(s32 *)(self_ + 0x84) == 0) {
                fn_8015F4EC((const char *)lbl_5_rodata_204);
            }
            if (*(u32 *)(lbl_8029A8B0 + 0x10) & 0x100) {
                *(u32 *)(self_ + 0x34) = 0;
            }
        }
        break;
    case 21:
        *(u32 *)(self_ + 0x78) = fn_801292EC((u32)self_, (u32)lbl_5_rodata_F4,
                                            *(u32 *)(self_ + 0x38),
                                            *(u32 *)(self_ + 0x3c),
                                            (u32)fn_5_10E0);
        *(u32 *)(self_ + 0x34) += 1;
        break;
    case 22:
        if (*(u32 *)(self_ + 0x78) != 0) {
            fn_8015F49C(10, 10);
            fn_8015F4EC((const char *)lbl_5_rodata_214);
            fn_8015F49C(10, 11);
            fn_8015F4EC((const char *)lbl_5_rodata_130);
            fn_8015F49C(10, 13);
            nCheck = 14;
            fn_8015F4EC((const char *)lbl_5_rodata_104,
                        *(u32 *)(*(u32 *)(self_ + 0x78) + 0x34));
        }
        if (*(s32 *)(self_ + 0x84) == 5) {
            fn_8015F49C(10, nCheck);
            fn_5_1130(*(u32 *)(self_ + 0x84));
            nCheck += 2;
            fn_8015F49C(10, nCheck++);
            fn_8015F4EC((const char *)lbl_5_rodata_1AC);
            fn_8015F49C(10, nCheck);
            fn_8015F4EC((const char *)lbl_5_rodata_190);
            if (*(u32 *)(lbl_8029A8B0 + 0x10) & 0x100) {
                *(u32 *)(self_ + 0x34) = 0x29;
            } else if (*(u32 *)(lbl_8029A8B0 + 0x10) & 0x200) {
                *(u32 *)(self_ + 0x34) = 0;
            }
            break;
        }
        if (*(u32 *)(self_ + 0x78) == 0) {
            fn_8015F49C(10, nCheck);
            fn_5_1130(*(u32 *)(self_ + 0x84));
            if (*(s32 *)(self_ + 0x84) == 0) {
                *(u32 *)(self_ + 0x34) = 0x17;
            }
            if (*(s32 *)(self_ + 0x84) == 6) {
                *(u32 *)(self_ + 0x34) = 0x1a;
                break;
            }
            if (*(u32 *)(lbl_8029A8B0 + 0x10) & 0x100) {
                *(u32 *)(self_ + 0x34) = 0;
            }
        }
        break;
    case 23:
        fn_8015F49C(10, 10);
        fn_8015F4EC((const char *)lbl_5_rodata_230);
        fn_8015F49C(10, 11);
        fn_8015F4EC((const char *)lbl_5_rodata_268);
        fn_8015F49C(10, 12);
        fn_8015F4EC((const char *)lbl_5_rodata_280);
        fn_8015F49C(10, 13);
        fn_8015F4EC((const char *)lbl_5_rodata_190);
        if (*(u32 *)(lbl_8029A8B0 + 0x10) & 0x100) {
            *(u32 *)(self_ + 0x34) = 0x18;
        } else if (*(u32 *)(lbl_8029A8B0 + 0x10) & 0x200) {
            *(u32 *)(self_ + 0x34) = 0;
        }
        break;
    case 24: {
        s32 i;
        u8 *buf;
        *(s32 *)(self_ + 0x9c) += 1;
        buf = *(u8 **)(self_ + 0x38);
        i = *(s32 *)(self_ + 0x9c);
        while (i < *(s32 *)(self_ + 0x3c)) {
            *buf++ = i++;
        }
        *(u32 *)(self_ + 0x78) = fn_80128378((u32)self_, (u32)lbl_5_rodata_F4,
                                            *(u32 *)(self_ + 0x38),
                                            *(u32 *)(self_ + 0x3c),
                                            (u32)fn_5_10E0);
        *(u32 *)(self_ + 0x34) += 1;
        break;
    }
    case 25:
        if (*(u32 *)(self_ + 0x78) != 0) {
            fn_8015F49C(10, 11);
            fn_8015F4EC((const char *)lbl_5_rodata_104,
                        *(u32 *)(*(u32 *)(self_ + 0x78) + 0x34));
            nCheck = 12;
        }
        if (*(s32 *)(self_ + 0x84) == 9) {
            fn_8015F49C(10, nCheck++);
            fn_5_1130(*(u32 *)(self_ + 0x84));
            fn_8015F49C(10, nCheck);
            fn_8015F4EC((const char *)lbl_5_rodata_130);
            break;
        }
        if (*(u32 *)(self_ + 0x78) == 0) {
            fn_8015F49C(10, nCheck);
            fn_5_1130(*(u32 *)(self_ + 0x84));
            if (*(s32 *)(self_ + 0x84) == 0) {
                fn_8015F4EC((const char *)lbl_5_rodata_204);
            }
            if (*(u32 *)(lbl_8029A8B0 + 0x10) & 0x100) {
                *(u32 *)(self_ + 0x34) = 0;
            }
        }
        break;
    case 26:
        fn_8015F49C(10, 10);
        fn_5_1130(*(u32 *)(self_ + 0x84));
        fn_8015F49C(10, 11);
        fn_8015F4EC((const char *)lbl_5_rodata_294);
        fn_8015F49C(10, 12);
        fn_8015F4EC((const char *)lbl_5_rodata_190);
        if (*(u32 *)(lbl_8029A8B0 + 0x10) & 0x100) {
            *(u32 *)(self_ + 0x34) = 0;
        } else if (*(u32 *)(lbl_8029A8B0 + 0x10) & 0x200) {
            *(u32 *)(self_ + 0x34) = 0x15;
        }
        break;
    case 31:
        fn_8015F49C(10, 10);
        fn_8015F4EC((const char *)lbl_5_rodata_2AC);
        fn_8015F49C(10, 11);
        fn_8015F4EC((const char *)lbl_5_rodata_2D4);
        fn_8015F49C(10, 12);
        fn_8015F4EC((const char *)lbl_5_rodata_280);
        fn_8015F49C(10, 13);
        fn_8015F4EC((const char *)lbl_5_rodata_190);
        if (*(u32 *)(lbl_8029A8B0 + 0x10) & 0x100) {
            *(u32 *)(self_ + 0x34) = 0x20;
        } else if (*(u32 *)(lbl_8029A8B0 + 0x10) & 0x200) {
            *(u32 *)(self_ + 0x34) = 0;
        }
        break;
    case 32:
        *(u32 *)(self_ + 0x78) = fn_80127E34((u32)self_, (u32)lbl_5_rodata_F4,
                                            (u32)fn_5_10E0);
        *(u32 *)(self_ + 0x34) += 1;
        break;
    case 33:
        if (*(u32 *)(self_ + 0x78) != 0) {
            fn_8015F49C(10, 10);
            fn_8015F4EC((const char *)lbl_5_rodata_104,
                        *(u32 *)(*(u32 *)(self_ + 0x78) + 0x34));
            nCheck = 11;
        }
        if (*(s32 *)(self_ + 0x84) == 0x13) {
            fn_8015F49C(10, nCheck++);
            fn_5_1130(*(u32 *)(self_ + 0x84));
            fn_8015F49C(10, nCheck++);
            fn_8015F4EC((const char *)lbl_5_rodata_130);
        }
        if (*(u32 *)(self_ + 0x78) == 0) {
            fn_8015F49C(10, nCheck);
            fn_5_1130(*(u32 *)(self_ + 0x84));
            fn_8015F4EC((const char *)lbl_5_rodata_2E4);
            if (*(u32 *)(lbl_8029A8B0 + 0x10) & 0x100) {
                *(u32 *)(self_ + 0x34) = 0;
            }
        }
        break;
    case 41:
        fn_8015F49C(10, 10);
        fn_8015F4EC((const char *)lbl_5_rodata_2FC);
        fn_8015F49C(10, 11);
        fn_8015F4EC((const char *)lbl_5_rodata_32C);
        fn_8015F49C(10, 12);
        fn_8015F4EC((const char *)lbl_5_rodata_280);
        fn_8015F49C(10, 13);
        fn_8015F4EC((const char *)lbl_5_rodata_190);
        if (*(u32 *)(lbl_8029A8B0 + 0x10) & 0x100) {
            *(u32 *)(self_ + 0x34) = 0x2a;
        } else if (*(u32 *)(lbl_8029A8B0 + 0x10) & 0x200) {
            *(u32 *)(self_ + 0x34) = 0;
        }
        break;
    case 42:
        *(u32 *)(self_ + 0x78) = fn_80129BE4((u32)self_, (u32)fn_5_10E0);
        *(u32 *)(self_ + 0x34) += 1;
        break;
    case 43:
        if (*(u32 *)(self_ + 0x78) != 0) {
            fn_8015F49C(10, 11);
            fn_8015F4EC((const char *)lbl_5_rodata_104,
                        *(u32 *)(*(u32 *)(self_ + 0x78) + 0x34));
            nCheck = 12;
        }
        if (*(s32 *)(self_ + 0x84) == 0xc) {
            fn_8015F49C(10, nCheck++);
            fn_5_1130(*(u32 *)(self_ + 0x84));
            fn_8015F49C(10, nCheck++);
            fn_8015F4EC((const char *)lbl_5_rodata_130);
        }
        if (*(u32 *)(self_ + 0x78) == 0) {
            fn_8015F49C(10, nCheck);
            fn_5_1130(*(u32 *)(self_ + 0x84));
            fn_8015F4EC((const char *)lbl_5_rodata_344);
            if (*(u32 *)(lbl_8029A8B0 + 0x10) & 0x100) {
                *(u32 *)(self_ + 0x34) = 0;
            }
        }
        break;
    default:
        *(u32 *)(self_ + 0x34) = 0;
        break;
    }
}
