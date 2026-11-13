#include "types.h"

extern void fn_80094654(void *, f32);
extern void fn_80094D18(void *, s16);
extern void fn_8001FDE0(void *);
extern void fn_8003FB50(u32, f32, f32);
extern void fn_80094B80(void *, s16, f32);
extern s32 fn_800940CC(void *, void *, void *);
extern volatile f32 lbl_80385B00;
extern const f32 lbl_14_rodata_A8;
extern const f32 lbl_14_rodata_B8;
extern const f64 lbl_14_rodata_C0;
extern const f32 lbl_14_rodata_10C;
extern const f32 lbl_14_rodata_184;
extern const f32 lbl_14_rodata_188;
extern const f32 lbl_14_rodata_18C;
extern const f32 lbl_14_rodata_190;
extern const f32 lbl_14_rodata_194;
extern u8 lbl_14_data_C8[];
extern u8 lbl_80230734[];

s32 fn_14_2B1C(u8 *self) {
    u8 *p;
    u8 *base;
    u32 flag;

    p = *(u8 **)(*(u8 **)(self + 0x10) + 0x10);
    if (*(u8 *)(p + 0x110) != 3) {
        base = self + 0x118;
        flag = 0;
        fn_80094654(base, lbl_14_rodata_B8);
        *(f32 *)(self + 0x114) = *(f32 *)(self + 0x114) + lbl_80385B00;
        {
            u8 *q = *(u8 **)(self + 0x110);
            s16 v = *(s16 *)(q + 2);
            if (v >= 0 && *(f32 *)(self + 0x114) >= (f32)v) {
                flag = 1;
                *(u8 **)(self + 0x110) = q + 4;
            }
        }
        if (flag != 0) {
            fn_80094D18(base, *(s16 *)*(u8 **)(self + 0x110));
        }
        *(u8 *)(self + 0x10E) = 0;
    }
    ((s32 *)(p + 0x128))[*(u8 *)(self + 0x100)] = *(s16 *)(self + 0xDE);
    ((s32 *)(p + 0x130))[*(u8 *)(self + 0x100)] = *(s16 *)(self + 0xE0);
    if (*(u8 *)(self + 0x102) != 0) {
        *(s32 *)(p + 0x114) = 0;
        *(f32 *)(self + 0xE8) = lbl_14_rodata_B8;
        *(u8 *)(self + 0x102) = 0;
    }
    fn_8001FDE0(self);
    *(f32 *)(self + 0x104) = *(f32 *)(self + 0x104) - lbl_80385B00;
    if (*(f32 *)(self + 0x104) < lbl_14_rodata_A8) {
        *(f32 *)(self + 0x104) = lbl_14_rodata_A8;
    }
    {
        switch (*(s16 *)(self + 0x10C)) {
        case 4:
        case 5:
        {
            if ((*(s16 *)(self + 0x10C) == 4 && *(u8 *)(self + 0x100) == 1) ||
                (*(s16 *)(self + 0x10C) == 5 && *(u8 *)(self + 0x100) == 0)) {
                switch (*(u8 *)(self + 0x108)) {
                case 0:
                    if (*(f32 *)(self + 0x114) >= lbl_14_rodata_184) {
                        fn_8003FB50(*(u8 *)(p + 0xE4), lbl_14_rodata_188, lbl_14_rodata_18C);
                        *(u8 *)(self + 0x109) = 1;
                        *(u8 *)(self + 0x108) = *(u8 *)(self + 0x108) + 1;
                    }
                    break;
                case 1:
                    if (*(f32 *)(self + 0x114) >= lbl_14_rodata_190) {
                        fn_8003FB50(*(u8 *)(p + 0xE4), lbl_14_rodata_188, lbl_14_rodata_18C);
                        *(u8 *)(self + 0x109) = 1;
                        *(u8 *)(self + 0x108) = *(u8 *)(self + 0x108) + 1;
                    }
                    break;
                }
            }
            if ((*(s16 *)(self + 0x10C) == 4 && *(u8 *)(self + 0x100) == 0) ||
                (*(s16 *)(self + 0x10C) == 5 && *(u8 *)(self + 0x100) == 1)) {
                if (*(f32 *)(self + 0x114) >= lbl_14_rodata_194) {
                    *(u8 *)(self + 0x10A) = 1;
                    *(u8 *)(self + 0x101) = 2;
                    *(u8 *)(p + 0x110) = *(u8 *)(p + 0x110) | (1 << *(u8 *)(self + 0x100));
                }
            }
        break;
        }
        }
    }
    if (*(u8 *)(self + 0x10A) == 0) {
        u8 *q = *(u8 **)(self + 0x10);
        if (*(u8 *)(q + 0xC6) != 0) {
            s16 v = *(s16 *)(q + 0xC4);
            *(u16 *)(self + 0x10C) = (u16)v;
            *(u8 *)(self + 0x10E) = 1;
            *(f32 *)(self + 0x114) = lbl_14_rodata_A8;
            *(u8 **)(self + 0x110) = *(u8 **)(lbl_14_data_C8 + v * 0xC + *(u8 *)(self + 0x10F) * 4);
            fn_80094B80(self + 0x118, *(s16 *)*(u8 **)(self + 0x110), lbl_14_rodata_10C);
            *(u8 *)(self + 0x103) = 1;
            *(f32 *)(self + 0x104) = lbl_14_rodata_A8;
            *(u8 *)(self + 0x108) = 0;
        }
    }
    if (*(u8 *)(self + 0x100) != 0) {
        return fn_800940CC((void *)*(u32 *)(self + 0x140), self + 0x118, (void *)(lbl_80230734 + 0x104));
    }
    return fn_800940CC((void *)*(u32 *)(self + 0x140), self + 0x118, (void *)(lbl_80230734 + 0xE0));
}
