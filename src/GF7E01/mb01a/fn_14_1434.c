#include "types.h"

extern void fn_80094654(void *, f32);
extern void fn_80094D18(void *, s16);
extern void fn_80094B80(void *, s16, f32);
extern s32 fn_800940CC(void *, void *, void *);
extern s32 fn_80091E9C(s32, s32, s32, f32, f32, s32);
extern void fn_800FCD0C(s32);
extern void fn_800C25B8(s32);

extern f32 lbl_80385B00;
extern u8 lbl_14_data_C8[];
extern u8 lbl_14_data_17C[];
extern u8 lbl_80385418[];
extern u8 lbl_802A2B60[];
extern u8 lbl_802A2D20[];

extern const f32 lbl_14_rodata_A8;
extern const f32 lbl_14_rodata_B0;
extern const f32 lbl_14_rodata_B8;
extern const f32 lbl_14_rodata_110;
extern const f32 lbl_14_rodata_10C;
extern const f64 lbl_14_rodata_C0;

void fn_14_1434(u8 *self) {
    u8 *p;
    u8 *base;
    u32 flag;
    u32 started;
    s16 v;
    f32 t;

    p = *(u8 **) (self + 0x10);
    started = 0;
    if (*(u8 *) (p + 0x110) != 3) {
        base = self + 0xD0;
        flag = 0;
        fn_80094654(base, lbl_14_rodata_B8);
        *(f32 *) (self + 0xCC) = *(f32 *) (self + 0xCC) + lbl_80385B00;
        {
            u8 *q = *(u8 **) (self + 0xC8);

            v = *(s16 *) (q + 2);
            if (v >= 0 && *(f32 *) (self + 0xCC) >= (f32) v) {
                flag = 1;
                *(u8 **) (self + 0xC8) = q + 4;
            }
        }
        if (flag != 0) {
            fn_80094D18(base, *(s16 *) *(u8 **) (self + 0xC8));
        }
        *(u8 *) (self + 0xC6) = 0;
    }
    if (*(u8 *) (p + 0xF9) != 0) {
        u8 idx = *(u8 *) (p + 0xF8);

        *(s16 *) (self + 0xC4) = idx;
        *(u8 *) (self + 0xC6) = 1;
        *(f32 *) (self + 0xCC) = lbl_14_rodata_A8;
        *(u8 **) (self + 0xC8) = *(u8 **) (lbl_14_data_C8 + idx * 0xC + *(u8 *) (self + 0xC7) * 4);
        fn_80094B80(self + 0xD0, *(s16 *) *(u8 **) (self + 0xC8), lbl_14_rodata_10C);
        *(u8 *) (p + 0xF9) = 0;
        started = 1;
        v = *(s16 *) (lbl_14_data_17C + *(u8 *) (p + 0xF8) * 2);
        if (v >= 0) {
            *(s32 *) (p + 0x138) = fn_80091E9C(v, 0, 0, lbl_14_rodata_B8, lbl_14_rodata_A8, 0);
        }
    } else if (*(s16 *) (self + 0xC4) != 0 && *(s8 *) (self + 0xF0) != 0) {
        v = *(s16 *) (self + 0xC4);
        *(s16 *) (self + 0xC4) = v;
        *(u8 *) (self + 0xC6) = 1;
        *(f32 *) (self + 0xCC) = lbl_14_rodata_A8;
        *(u8 **) (self + 0xC8) = *(u8 **) (lbl_14_data_C8 + v * 0xC + *(u8 *) (self + 0xC7) * 4);
        fn_80094B80(self + 0xD0, *(s16 *) *(u8 **) (self + 0xC8), lbl_14_rodata_10C);
        *(u8 *) (p + 0xFA) = 0;
    }
    fn_800940CC(self + 0xF4, self + 0xD0, (void *) (lbl_80385418 + 0x10));
    if (*(u8 *) (lbl_802A2B60 + 0x142) != 5) {
        return;
    }
    if (*(u8 *) (lbl_802A2B60 + 0x177) & 1) {
        return;
    }
    if (started != 0) {
        *(u8 *) (self + 0x246) = 1;
        *(u8 *) (self + 0x245) = 1;
        *(u8 *) (self + 0x244) = 1;
    }
    t = *(f32 *) (self + 0xCC);
    switch (*(s16 *) (self + 0xC4)) {
    case 0:
        if (*(u8 *) (self + 0x244) != 0) {
            *(u8 *) (self + 0x244) = 0;
            if (*(u32 *) (self + 0x248) == 0) {
                fn_800FCD0C(1);
                fn_800C25B8(0x14);
                if (*(u8 *) (lbl_802A2D20 + 0x35) == 0) {
                    fn_800C25B8(0x41);
                    fn_800C25B8(0x42);
                }
            }
            *(s32 *) (self + 0x248) = *(s32 *) (self + 0x248) + 1;
        }
        break;
    case 1:
        if (*(u8 *) (self + 0x244) != 0) {
            *(u8 *) (self + 0x244) = 0;
            if (*(u32 *) (self + 0x24C) != 0 && (*(u32 *) (self + 0x24C) & 1)) {
                fn_800C25B8(0x59);
            }
            if ((*(u32 *) (self + 0x24C) & 3) == 2) {
                fn_800C25B8(0x44);
            }
            *(s32 *) (self + 0x24C) = *(s32 *) (self + 0x24C) + 1;
        }
        break;
    case 2:
    case 13:
    case 14:
        if (*(u8 *) (self + 0x244) != 0) {
            *(u8 *) (self + 0x244) = 0;
            if ((*(u32 *) (self + 0x250) % 3) != 2) {
                fn_800C25B8(0x47);
            } else {
                fn_800C25B8(0x10);
            }
            *(s32 *) (self + 0x250) = *(s32 *) (self + 0x250) + 1;
        }
        break;
    case 3:
        if (*(u8 *) (self + 0x244) != 0) {
            *(u8 *) (self + 0x244) = 0;
            fn_800C25B8(0x49);
        }
        break;
    case 4:
    case 5:
        if (*(u8 *) (self + 0x244) != 0) {
            *(u8 *) (self + 0x244) = 0;
            if (*(u32 *) (self + 0x254) == 0) {
                if (*(f32 *) (p + 0x11C) < lbl_14_rodata_110) {
                    fn_800C25B8(0x22);
                } else {
                    fn_800C25B8(0x5B);
                }
            }
        }
        if (*(u8 *) (self + 0x245) != 0 && t > lbl_14_rodata_B0) {
            *(u8 *) (self + 0x245) = 0;
            if (*(u32 *) (self + 0x254) == 0) {
                fn_800C25B8(0x48);
            }
            *(s32 *) (self + 0x254) = *(s32 *) (self + 0x254) + 1;
        }
        break;
    case 6:
        if (*(u8 *) (self + 0x244) != 0) {
            *(u8 *) (self + 0x244) = 0;
            switch (*(u32 *) (self + 0x258) & 7) {
            case 0:
                fn_800C25B8(0x58);
                break;
            case 4:
                fn_800C25B8(0x5A);
                break;
            }
            *(s32 *) (self + 0x258) = *(s32 *) (self + 0x258) + 1;
        }
        break;
    case 7:
        if (*(u8 *) (self + 0x244) != 0) {
            *(u8 *) (self + 0x244) = 0;
            switch (*(u32 *) (self + 0x25C) & 7) {
            case 1:
                fn_800C25B8(0x57);
                break;
            case 5:
                fn_800C25B8(0x12);
                break;
            }
            *(s32 *) (self + 0x25C) = *(s32 *) (self + 0x25C) + 1;
        }
        break;
    case 8:
        if (*(u8 *) (self + 0x244) != 0) {
            *(u8 *) (self + 0x244) = 0;
            if ((*(u32 *) (self + 0x260) & 3) == 3) {
                fn_800C25B8(0x43);
            }
            *(s32 *) (self + 0x260) = *(s32 *) (self + 0x260) + 1;
        }
        break;
    case 9:
    case 10:
        if (*(u8 *) (self + 0x244) != 0) {
            *(u8 *) (self + 0x244) = 0;
            switch (*(u32 *) (self + 0x264) & 7) {
            case 0:
                fn_800C25B8(0x5C);
                break;
            case 2:
                fn_800C25B8(0x58);
                break;
            case 4:
                fn_800C25B8(0x45);
                break;
            case 6:
                fn_800C25B8(0x12);
                break;
            }
            *(s32 *) (self + 0x264) = *(s32 *) (self + 0x264) + 1;
        }
        break;
    }
}
