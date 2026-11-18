#include "types.h"

extern u8 *lbl_18_bss_264;
extern u8 *lbl_18_bss_268;

extern const f32 lbl_18_rodata_74;
extern const f32 lbl_18_rodata_78;
extern const f32 lbl_18_rodata_7C;
extern const f32 lbl_18_rodata_90;
extern const f32 lbl_18_rodata_B0;
extern const f32 lbl_18_rodata_C0;
extern const f32 lbl_18_rodata_C4;
extern const f32 lbl_18_rodata_C8;
extern const f32 lbl_18_rodata_CC;
extern const f32 lbl_18_rodata_D0;
extern const f32 lbl_18_rodata_D4;

extern f32 lbl_80385B00;
extern f32 lbl_80385B08;

extern f32 fn_8003C844(f32);
extern s32 fn_8015F1BC(f32, f32);
extern f32 fn_8003C7E8(f32);
extern f32 fn_8003C180(s32, f32, f32, f32);
extern void fn_8009145C(s32, u8 *, s32, s32, f32, f32);

#define ANGLE()                                                                     \
    fn_8003C7E8(base +                                                              \
                ((f32)fn_8015F1BC(*(f32 *)(self + 0xc8), *(f32 *)(self + 0xd0)) /    \
                     lbl_18_rodata_90 -                                          \
                 fn_8003C844(*(f32 *)(self + 0x100))))

void fn_18_1308(u8 * __restrict self) {
    u8 *self_ = self;
    f32 base;
    f32 v;
    f32 z;
    u8 state;
    s32 sel;

    if (*(u8 *)(self_ + 0xe5) == 0) {
        state = *(u8 *)(self_ + 0xe4);
        switch (state) {
        case 0: {
            u8 one = 1;
            *(u8 *)(self_ + 0x12c) = one;
            *(u8 *)(self_ + 0x120) = one;
            *(s16 *)(self_ + 0xd6) = 0;
            *(s16 *)(self_ + 0xd8) = 0;
            *(volatile f32 *)(self_ + 0xdc) = lbl_18_rodata_74;
            *(f32 *)(self_ + 0xe0) = lbl_18_rodata_C0;
            *(u8 *)(self_ + 0xe4) = *(u8 *)(self_ + 0xe4) + 1;
            *(u8 *)(self_ + 0xe5) = one;
            break; }
        case 1:
            *(s16 *)(self_ + 0xd6) = 5;
            *(s16 *)(self_ + 0xd8) = 0;
            *(volatile f32 *)(self_ + 0xdc) = lbl_18_rodata_74;
            *(f32 *)(self_ + 0xe0) = *(f32 *)lbl_18_bss_264;
            *(u8 *)(self_ + 0xe4) = *(u8 *)(self_ + 0xe4) + 1;
            *(u8 *)(self_ + 0xe5) = 1;
            break;
        case 2: {
            u8 one = 1;
            *(u8 *)(self_ + 0x12d) = one;
            *(s16 *)(self_ + 0xd6) = 2;
            *(s16 *)(self_ + 0xd8) = 0;
            *(volatile f32 *)(self_ + 0xdc) = lbl_18_rodata_74;
            *(f32 *)(self_ + 0xe0) = *(f32 *)(lbl_18_bss_264 + 0x4);
            *(u8 *)(self_ + 0xe4) = *(u8 *)(self_ + 0xe4) + 1;
            *(u8 *)(self_ + 0xe5) = one;
            break; }
        case 3: {
            u8 one = 1;
            *(u8 *)(self_ + 0x12e) = one;
            *(s16 *)(self_ + 0xd6) = 3;
            *(s16 *)(self_ + 0xd8) = 0;
            z = lbl_18_rodata_74;
            *(volatile f32 *)(self_ + 0xdc) = z;
            *(f32 *)(self_ + 0xe0) = z;
            *(u8 *)(self_ + 0xe4) = *(u8 *)(self_ + 0xe4) + 1;
            *(u8 *)(self_ + 0xe5) = one;
            break; }
        case 4:
            *(s16 *)(self_ + 0xd6) = 0;
            *(s16 *)(self_ + 0xd8) = 0;
            *(volatile f32 *)(self_ + 0xdc) = lbl_18_rodata_74;
            *(f32 *)(self_ + 0xe0) = *(f32 *)(lbl_18_bss_264 + 0x1c);
            *(u8 *)(self_ + 0xe4) = *(u8 *)(self_ + 0xe4) + 1;
            *(u8 *)(self_ + 0xe5) = 1;
            break;
        case 5:
            *(s16 *)(self_ + 0xd6) = 4;
            *(s16 *)(self_ + 0xd8) = 0;
            *(volatile f32 *)(self_ + 0xdc) = lbl_18_rodata_74;
            *(f32 *)(self_ + 0xe0) = *(f32 *)(lbl_18_bss_264 + 0x20);
            *(u8 *)(self_ + 0xe4) = *(u8 *)(self_ + 0xe4) + 1;
            *(u8 *)(self_ + 0xe5) = 1;
            break;
        case 6:
            *(s16 *)(self_ + 0xd6) = 5;
            *(s16 *)(self_ + 0xd8) = 0;
            *(volatile f32 *)(self_ + 0xdc) = lbl_18_rodata_74;
            *(f32 *)(self_ + 0xe0) = *(f32 *)lbl_18_bss_264;
            *(u8 *)(self_ + 0xe4) = *(u8 *)(self_ + 0xe4) + 1;
            *(u8 *)(self_ + 0xe5) = 1;
            break;
        case 7: {
            u8 one = 1;
            *(u8 *)(self_ + 0x12d) = one;
            *(s16 *)(self_ + 0xd6) = 1;
            *(s16 *)(self_ + 0xd8) = 0;
            *(volatile f32 *)(self_ + 0xdc) = lbl_18_rodata_74;
            *(f32 *)(self_ + 0xe0) = *(f32 *)(lbl_18_bss_264 + 0x4);
            *(u8 *)(self_ + 0xe4) = *(u8 *)(self_ + 0xe4) + 1;
            *(u8 *)(self_ + 0xe5) = one;
            break; }
        case 8: {
            u8 one = 1;
            *(u8 *)(self_ + 0x12e) = one;
            *(s16 *)(self_ + 0xd6) = 3;
            *(s16 *)(self_ + 0xd8) = 0;
            z = lbl_18_rodata_74;
            *(volatile f32 *)(self_ + 0xdc) = z;
            *(f32 *)(self_ + 0xe0) = z;
            *(u8 *)(self_ + 0xe4) = *(u8 *)(self_ + 0xe4) + 1;
            *(u8 *)(self_ + 0xe5) = one;
            break; }
        case 9:
            *(s16 *)(self_ + 0xd6) = 0;
            *(s16 *)(self_ + 0xd8) = 0;
            *(volatile f32 *)(self_ + 0xdc) = lbl_18_rodata_74;
            *(f32 *)(self_ + 0xe0) = *(f32 *)(lbl_18_bss_264 + 0x1c);
            *(u8 *)(self_ + 0xe4) = *(u8 *)(self_ + 0xe4) + 1;
            *(u8 *)(self_ + 0xe5) = 1;
            break;
        case 10: {
            u8 one = 1;
            *(s16 *)(self_ + 0xd6) = 4;
            *(s16 *)(self_ + 0xd8) = 0;
            *(volatile f32 *)(self_ + 0xdc) = lbl_18_rodata_74;
            *(f32 *)(self_ + 0xe0) = *(f32 *)(lbl_18_bss_264 + 0x20);
            *(volatile u8 *)(self_ + 0xe4) = *(volatile u8 *)(self_ + 0xe4) + 1;
            *(u8 *)(self_ + 0xe5) = one;
            *(volatile u8 *)(self_ + 0xe4) = one;
            break; }
        }
    }

    sel = *(s16 *)(self_ + 0xd6);
    switch (sel) {
    case 0:
        *(volatile f32 *)(self_ + 0xdc) = *(volatile f32 *)(self_ + 0xdc) + lbl_80385B08;
        if (*(volatile f32 *)(self_ + 0xdc) > *(f32 *)(self_ + 0xe0))
            *(u8 *)(self_ + 0xe5) = 0;
        break;
    case 1:
    case 2:
        switch (*(s16 *)(self_ + 0xd8)) {
        case 0:
            if (sel == 1) {
                *(volatile f32 *)(self_ + 0x104) =
                    *(volatile f32 *)(self_ + 0x104) - lbl_18_rodata_C4 * lbl_80385B00;
                v = *(volatile f32 *)(self_ + 0x104);
                base = -(*(f32 *)lbl_18_bss_268 / lbl_18_rodata_B0);
                *(volatile f32 *)(self_ + 0x104) = (v < base) ? base : v;
            } else {
                *(volatile f32 *)(self_ + 0x104) =
                    *(volatile f32 *)(self_ + 0x104) + lbl_18_rodata_C4 * lbl_80385B00;
                v = *(volatile f32 *)(self_ + 0x104);
                base = *(f32 *)lbl_18_bss_268 / lbl_18_rodata_B0;
                *(volatile f32 *)(self_ + 0x104) = (v > base) ? base : v;
            }
            *(volatile f32 *)(self_ + 0xdc) = *(volatile f32 *)(self_ + 0xdc) + lbl_80385B08;
            if (*(volatile f32 *)(self_ + 0xdc) > *(f32 *)(self_ + 0xe0)) {
                *(f32 *)(self_ + 0xec) = lbl_18_rodata_74;
                *(s16 *)(self_ + 0xd8) = *(s16 *)(self_ + 0xd8) + 1;
            }
            break;
        case 1:
            base = (*(s16 *)(self_ + 0xd6) == 1) ? lbl_18_rodata_C8
                                                : lbl_18_rodata_CC;
            *(f32 *)(self_ + 0xec) =
                *(volatile f32 *)(self_ + 0x104) * lbl_80385B00 + *(f32 *)(self_ + 0xec);
            v = (ANGLE() < lbl_18_rodata_74) ? -ANGLE() : ANGLE();
            if (v < lbl_18_rodata_D0 ||
                *(f32 *)(self_ + 0xec) > lbl_18_rodata_7C)
                *(s16 *)(self_ + 0xd8) = *(s16 *)(self_ + 0xd8) + 1;
            break;
        case 2:
            if (sel == 1) {
                *(volatile f32 *)(self_ + 0x104) =
                    lbl_18_rodata_D4 * lbl_80385B00 + *(volatile f32 *)(self_ + 0x104);
                v = *(volatile f32 *)(self_ + 0x104);
                z = lbl_18_rodata_74;
                *(volatile f32 *)(self_ + 0x104) = (v > z) ? z : v;
            } else {
                *(volatile f32 *)(self_ + 0x104) =
                    *(volatile f32 *)(self_ + 0x104) - lbl_18_rodata_D4 * lbl_80385B00;
                v = *(volatile f32 *)(self_ + 0x104);
                z = lbl_18_rodata_74;
                *(volatile f32 *)(self_ + 0x104) = (z > v) ? z : v;
            }
            if (lbl_18_rodata_74 == *(volatile f32 *)(self_ + 0x104))
                *(u8 *)(self_ + 0xe5) = 0;
            break;
        }
        break;
    case 3:
        switch (*(s16 *)(self_ + 0xd8)) {
        case 0: {
            u8 one = 1;
            *(u8 *)(self_ + 0xe6) = one;
            *(volatile f32 *)(self_ + 0xf0) = *(volatile f32 *)(self_ + 0xf0) +
                                    lbl_80385B08 / *(f32 *)(lbl_18_bss_264 + 0x8);
            z = lbl_18_rodata_7C;
            if (*(volatile f32 *)(self_ + 0xf0) >= z) {
                *(volatile f32 *)(self_ + 0xf0) = z;
                *(u8 *)(self_ + 0xe7) = one;
                *(volatile f32 *)(self_ + 0xdc) = lbl_18_rodata_74;
                *(s16 *)(self_ + 0xd8) = *(s16 *)(self_ + 0xd8) + 1;
            }
            break; }
        case 1:
            if (*(u8 *)(self_ + 0x108) == 0)
                *(f32 *)(self_ + 0xf4) =
                    fn_8003C180(0, lbl_18_rodata_78, lbl_18_rodata_74,
                                *(volatile f32 *)(self_ + 0xdc) / *(f32 *)(lbl_18_bss_264 + 0xc));
            *(volatile f32 *)(self_ + 0xdc) = *(volatile f32 *)(self_ + 0xdc) + lbl_80385B08;
            if (*(volatile f32 *)(self_ + 0xdc) > *(f32 *)(lbl_18_bss_264 + 0xc)) {
                if (*(u8 *)(self_ + 0x108) == 0) {
                    z = lbl_18_rodata_74;
                    *(f32 *)(self_ + 0xf4) = z;
                    *(f32 *)(self_ + 0xf8) = z;
                    *(f32 *)(self_ + 0xfc) = z;
                }
                *(u8 *)(self_ + 0xe7) = 0;
                *(u8 *)(self_ + 0xe8) = 1;
                *(volatile f32 *)(self_ + 0xdc) = lbl_18_rodata_74;
                *(s16 *)(self_ + 0xd8) = *(s16 *)(self_ + 0xd8) + 1;
            }
            break;
        case 2:
            *(volatile f32 *)(self_ + 0xdc) = *(volatile f32 *)(self_ + 0xdc) + lbl_80385B08;
            if (*(volatile f32 *)(self_ + 0xdc) > *(f32 *)(lbl_18_bss_264 + 0x10)) {
                *(u8 *)(self_ + 0xe6) = 0;
                *(u8 *)(self_ + 0xe8) = 0;
                *(u8 *)(self_ + 0x12f) = 1;
                *(volatile f32 *)(self_ + 0xdc) = lbl_18_rodata_74;
                *(s16 *)(self_ + 0xd8) = *(s16 *)(self_ + 0xd8) + 1;
            }
            break;
        case 3:
            *(volatile f32 *)(self_ + 0xdc) = *(volatile f32 *)(self_ + 0xdc) + lbl_80385B08;
            if (*(volatile f32 *)(self_ + 0xdc) > *(f32 *)(lbl_18_bss_264 + 0x14)) {
                if (*(u8 *)(self_ + 0x108) == 0) {
                    *(f32 *)(self_ + 0xf4) = lbl_18_rodata_78;
                    *(f32 *)(self_ + 0xfc) = lbl_18_rodata_7C;
                }
                *(s16 *)(self_ + 0xd8) = *(s16 *)(self_ + 0xd8) + 1;
            }
            break;
        case 4:
            *(volatile f32 *)(self_ + 0xf0) = *(volatile f32 *)(self_ + 0xf0) -
                                    lbl_80385B08 / *(f32 *)(lbl_18_bss_264 + 0x18);
            z = lbl_18_rodata_74;
            if (*(volatile f32 *)(self_ + 0xf0) <= z) {
                *(volatile f32 *)(self_ + 0xf0) = z;
                *(u8 *)(self_ + 0xe5) = 0;
            }
            if (*(u8 *)(self_ + 0x108) == 0)
                *(f32 *)(self_ + 0xf8) = lbl_18_rodata_7C - *(volatile f32 *)(self_ + 0xf0);
            break;
        }
        break;
    case 4:
        switch (*(s16 *)(self_ + 0xd8)) {
        case 0:
            if (*(u8 *)(self_ + 0x108) == 0) {
                *(u8 *)(self_ + 0x109) = 1;
                fn_8009145C(0x59, self_ + 0x70, 0, 0, lbl_18_rodata_7C,
                            lbl_18_rodata_74);
            }
            *(s16 *)(self_ + 0xd8) = *(s16 *)(self_ + 0xd8) + 1;
            break;
        case 1: {
            u8 zero = 0;
            *(u8 *)(self_ + 0x109) = zero;
            *(volatile f32 *)(self_ + 0xdc) = *(volatile f32 *)(self_ + 0xdc) + lbl_80385B08;
            if (*(volatile f32 *)(self_ + 0xdc) > *(f32 *)(self_ + 0xe0))
                *(u8 *)(self_ + 0xe5) = zero;
            break; }
        }
        break;
    case 5:
        switch (*(s16 *)(self_ + 0xd8)) {
        case 0:
            *(u8 *)(self_ + 0xe9) = 1;
            *(s16 *)(self_ + 0xd8) = *(s16 *)(self_ + 0xd8) + 1;
            break;
        case 1:
            *(volatile f32 *)(self_ + 0xdc) = *(volatile f32 *)(self_ + 0xdc) + lbl_80385B08;
            if (*(volatile f32 *)(self_ + 0xdc) > *(f32 *)(self_ + 0xe0))
                *(u8 *)(self_ + 0xe5) = 0;
            break;
        }
        break;
    }
}
