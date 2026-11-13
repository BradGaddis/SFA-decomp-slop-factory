#include "types.h"

extern void fn_80094654(void *, f32);
extern void fn_80094D18(void *, s16);
extern void fn_8001FDE0(void *);
extern void fn_8003FB50(u32, f32, f32);
extern void fn_80094B80(void *, s16, f32);
extern s32 fn_800940CC(void *, void *, void *);
extern f32 lbl_80385B00;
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

s32 fn_14_2B1C(u8 * __restrict self) {
    u8 *self_ = self;
    u8 *p;
    u8 *base;
    u32 flag;

    p = *(u8 **)(*(u8 **)(self_ + 0x10) + 0x10);
    if (*(u8 *)(p + 0x110) != 3) {
        base = self_ + 0x118;
        flag = 0;
        fn_80094654(base, lbl_14_rodata_B8);
        *(f32 *)(self_ + 0x114) = *(f32 *)(self_ + 0x114) + lbl_80385B00;
        {
            u8 *q = *(u8 **)(self_ + 0x110);
            s16 v = *(s16 *)(q + 2);
            if (v >= 0 && *(f32 *)(self_ + 0x114) >= (f32)v) {
                flag = 1;
                *(u8 **)(self_ + 0x110) = q + 4;
            }
        }
        if (flag != 0) {
            fn_80094D18(base, *(s16 *)*(u8 **)(self_ + 0x110));
        }
        *(u8 *)(self_ + 0x10E) = 0;
    }
    *(s32 *)(p + *(u8 *)(self_ + 0x100) * 4 + 0x128) = *(s16 *)(self_ + 0xDE);
    *(s32 *)(p + *(u8 *)(self_ + 0x100) * 4 + 0x130) = *(s16 *)(self_ + 0xE0);
    if (*(u8 *)(self_ + 0x102) != 0) {
        *(s32 *)(p + 0x114) = 0;
        *(f32 *)(self_ + 0xE8) = lbl_14_rodata_B8;
        *(u8 *)(self_ + 0x102) = 0;
    }
    fn_8001FDE0(self_);
    *(f32 *)(self_ + 0x104) = *(f32 *)(self_ + 0x104) - lbl_80385B00;
    if (*(f32 *)(self_ + 0x104) < lbl_14_rodata_A8) {
        *(f32 *)(self_ + 0x104) = lbl_14_rodata_A8;
    }
    {
        s16 v = *(s16 *)(self_ + 0x10C);
        switch (v) {
        case 4:
        case 5:
        {
            if ((*(s16 *)(self_ + 0x10C) == 4 && *(u8 *)(self_ + 0x100) == 1) ||
                (v == 5 && *(u8 *)(self_ + 0x100) == 0)) {
                switch (*(u8 *)(self_ + 0x108)) {
                case 0:
                    if (*(f32 *)(self_ + 0x114) >= lbl_14_rodata_184) {
                        fn_8003FB50(*(u8 *)(p + 0xE4), lbl_14_rodata_188, lbl_14_rodata_18C);
                        *(u8 *)(self_ + 0x109) = 1;
                        *(u8 *)(self_ + 0x108) = *(u8 *)(self_ + 0x108) + 1;
                    }
                    break;
                case 1:
                    if (*(f32 *)(self_ + 0x114) >= lbl_14_rodata_190) {
                        fn_8003FB50(*(u8 *)(p + 0xE4), lbl_14_rodata_188, lbl_14_rodata_18C);
                        *(u8 *)(self_ + 0x109) = 1;
                        *(u8 *)(self_ + 0x108) = *(u8 *)(self_ + 0x108) + 1;
                    }
                    break;
                }
            }
            if ((v == 4 && *(u8 *)(self_ + 0x100) == 0) ||
                (v == 5 && *(u8 *)(self_ + 0x100) == 1)) {
                if (*(f32 *)(self_ + 0x114) >= lbl_14_rodata_194) {
                    *(u8 *)(self_ + 0x10A) = 1;
                    *(u8 *)(self_ + 0x101) = 2;
                    *(u8 *)(p + 0x110) = *(u8 *)(p + 0x110) | (1 << *(u8 *)(self_ + 0x100));
                }
            }
        break;
        }
        }
    }
    if (*(u8 *)(self_ + 0x10A) == 0) {
        u8 *q = *(u8 **)(self_ + 0x10);
        if (*(u8 *)(q + 0xC6) != 0) {
            s16 v = *(s16 *)(q + 0xC4);
            *(u16 *)(self_ + 0x10C) = (u16)v;
            *(u8 *)(self_ + 0x10E) = 1;
            *(f32 *)(self_ + 0x114) = lbl_14_rodata_A8;
            *(u8 **)(self_ + 0x110) = *(u8 **)(lbl_14_data_C8 + v * 0xC + *(u8 *)(self_ + 0x10F) * 4);
            fn_80094B80(self_ + 0x118, *(s16 *)*(u8 **)(self_ + 0x110), lbl_14_rodata_10C);
            *(u8 *)(self_ + 0x103) = 1;
            *(f32 *)(self_ + 0x104) = lbl_14_rodata_A8;
            *(u8 *)(self_ + 0x108) = 0;
        }
    }
    if (*(u8 *)(self_ + 0x100) != 0) {
        return fn_800940CC((void *)*(u32 *)(self_ + 0x140), self_ + 0x118, (void *)(lbl_80230734 + 0x104));
    }
    return fn_800940CC((void *)*(u32 *)(self_ + 0x140), self_ + 0x118, (void *)(lbl_80230734 + 0xE0));
}
