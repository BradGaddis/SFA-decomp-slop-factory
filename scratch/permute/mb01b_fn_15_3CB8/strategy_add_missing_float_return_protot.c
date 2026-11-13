#include "types.h"

M2C_UNK fn_15_577C(void *);                         /* extern */
M2C_UNK fn_15_5CCC(void *, void *, void *, f32 *);  /* extern */
extern void fn_15_4360();
extern void fn_15_4364();
extern void fn_15_43A4();
__declspec(section ".data") extern f32 lbl_15_rodata_128;
__declspec(section ".data") extern const f32 lbl_15_rodata_12C;
__declspec(section ".data") extern f32 lbl_15_rodata_130;
__declspec(section ".data") extern f32 lbl_15_rodata_140;
__declspec(section ".data") extern f32 lbl_15_rodata_1A8;
__declspec(section ".data") extern f32 lbl_15_rodata_1B4;
__declspec(section ".data") extern f32 lbl_15_rodata_1B8;
__declspec(section ".data") extern f32 lbl_15_rodata_1C0;
__declspec(section ".data") extern f32 lbl_15_rodata_1C4;
__declspec(section ".data") extern f32 lbl_15_rodata_1C8;
__declspec(section ".data") extern f32 lbl_15_rodata_1CC;
__declspec(section ".data") extern f32 lbl_15_rodata_1D4;
__declspec(section ".data") extern f32 lbl_15_rodata_C0;
__declspec(section ".data") extern f32 lbl_15_rodata_D8;
__declspec(section ".data") extern f32 lbl_15_rodata_EC;
__declspec(section ".data") extern f32 lbl_15_rodata_F4;
extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AE4;
extern f32 lbl_80385B08;
extern M2C_UNK lbl_80386170;

void fn_15_3CB8(u8 * __restrict arg0) {
    u8 *self = arg0;
    M2C_UNK spF0;
    f32 spD0;
    M2C_UNK spBC;
    f32 spB8;
    f32 spB4;
    f32 spB0;
    f32 spAC;
    s32 spA8;
    s32 spA4;
    f32 sp98;
    f32 sp94;
    f32 sp90;
    f32 sp8C;
    M2C_UNK sp80;
    f32 sp7C;
    f32 sp78;
    f32 sp74;
    f32 sp70;
    f32 sp6C;
    f32 sp68;
    M2C_UNK sp60;
    s32 sp5C;
    s32 sp58;
    s32 sp54;
    s32 sp50;
    s32 sp4C;
    s32 sp48;
    M2C_UNK sp40;
    s32 sp3C;
    s32 sp38;
    M2C_UNK sp30;
    u32 sp2C;
    u32 *sp28;
    u32 sp24;
    u32 *sp20;
    u32 sp1C;
    u32 *sp18;
    M2C_UNK sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f31;
    f32 temp_f5;
    f32 temp_f6;
    s32 temp_r4;
    u32 *temp_r3_2;
    u32 *temp_r3_3;
    u32 temp_r3;
    u32 temp_ret;
    u8 var_r4;
    u8 var_r4_2;
    void *temp_r27;
    void *temp_r30;
    u8 *temp_r31;
    void *temp_r5;
    void *temp_r5_2;
    u32 b0;

    u8 *spD8;
    u8 *spD4;
    u8 *spA0;
    u8 *sp9C;
    temp_r31 = M2C_FIELD(M2C_FIELD(self, void **, 0x10), void **, 0x10);
    temp_r30 = M2C_FIELD(temp_r31, void **, 0x10);
    fn_8003D75C(self);
    if (((u8) M2C_FIELD(temp_r30, u8 *, 0x12B) == 0) && ((u8) M2C_FIELD(temp_r31, u8 *, 0x16F) == 1)) {
        *((s32 *) &spB0) = lbl_15_rodata_C0;
        *((s32 *) &spB4) = lbl_15_rodata_C0;
        *((s32 *) &spB8) = lbl_15_rodata_1B8;
        fn_800D335C((u32) &sp60, (u32) (self + 0xC0), (u32) self, 0xC6U, (u32) &spB0, 0U, 0U, 1U, lbl_15_rodata_128);
        sp58 = M2C_FIELD(self, s32 *, 0xC0);
        sp5C = M2C_FIELD(self, s32 *, 0xC4);
        fn_800D2D78(&sp58, (s32) (self + 0x70));
        temp_r4 = M2C_FIELD(self, s32 *, 0xC0);
        *((s32 *) &sp50) = temp_r4;
        sp54 = M2C_FIELD(self, s32 *, 0xC4);
        fn_800D2718(&sp50, temp_r4);
        M2C_FIELD(temp_r31, u8 *, 0x16F) = 0U;
    }
    if ((u8) M2C_FIELD(temp_r31, u8 *, 0x16F) == 2) {
        sp48 = M2C_FIELD(self, s32 *, 0xC0);
        sp4C = M2C_FIELD(self, s32 *, 0xC4);
        fn_800D22B4(&sp48, (s32) &lbl_15_rodata_1C0, (s32) &lbl_15_rodata_1B4);
        fn_800D31D8(self + 0xC0, 0, (s32) &lbl_15_rodata_130);
        M2C_FIELD(temp_r31, u8 *, 0x16F) = 0U;
    }
    if (((u8) M2C_FIELD(temp_r30, u8 *, 0x12B) == 0) && ((u8) M2C_FIELD(temp_r31, u8 *, 0x170) != 0)) {
        spA4 = M2C_FIELD(temp_r31, s32 *, 0x94);
        spA8 = M2C_FIELD(temp_r31, s32 *, 0x90);
        spAC = lbl_15_rodata_1C4;
        fn_8003C754(&sp98, &spA4);
        if (lbl_80385AE4 & 1) {
            temp_r27 = temp_r31 + ((M2C_FIELD(temp_r31, s32 *, 0x194) * 0xB0) + 0x198);
            temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) self, -1, 0x120);
            temp_r3 = temp_ret;
            if (temp_r3) {
                fn_8002010C(temp_r3, 4U, M2C_BITWISE(f32, temp_ret), ((s32)0));
                M2C_FIELD(temp_r3, s16 *, 0xE4) = 0;
                M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) M2C_FIELD(self, f32 *, 0x70);
                M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) M2C_FIELD(self, f32 *, 0x74);
                M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) M2C_FIELD(self, f32 *, 0x78);
                M2C_FIELD(temp_r3, f32 *, 0xA4) = (f32) lbl_15_rodata_F4;
                M2C_FIELD(temp_r3, f32 *, 0xA0) = (f32) lbl_15_rodata_F4;
                M2C_FIELD(temp_r3, f32 *, 0x9C) = (f32) lbl_15_rodata_F4;
                M2C_FIELD(temp_r3, f32 *, 0x100) = sp98;
                M2C_FIELD(temp_r3, f32 *, 0x104) = (float)(u32) (sp9C);
                M2C_FIELD(temp_r3, f32 *, 0x108) = (float)(u32) (spA0);
                M2C_FIELD(temp_r3, s32 *, 0xA8) = 0;
                M2C_FIELD(temp_r3, void **, 0x110) = temp_r27;
                M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_15_43A4);
                M2C_FIELD(temp_r3, M2C_UNK **, 0x24) = (int *) (&fn_15_4364);
                M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = (int *) (&fn_15_4360);
                M2C_FIELD(temp_r3, s32 *, 0x2C) = 0;
                M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) & 0xFFFE);
            }
        }
        M2C_FIELD(temp_r31, f32 *, 0x180) = sp98;
        M2C_FIELD(temp_r31, f32 *, 0x184) = (float)(u32) (sp9C);
        M2C_FIELD(temp_r31, f32 *, 0x188) = (float)(u32) (spA0);
        fn_15_5CCC(temp_r31 + ((M2C_FIELD(temp_r31, s32 *, 0x194) * 0xB0) + 0x198), self, self + 0x70, &sp98);
        temp_f5 = lbl_15_rodata_1C8 * sp98;
        temp_r5 = temp_r31 + ((M2C_FIELD(temp_r31, s32 *, 0x194) * 0xB0) + 0x198);
        temp_f6 = lbl_15_rodata_1C8 * (u32) sp9C;
        sp74 = temp_f5 - M2C_FIELD(temp_r5, f32 *, 0xA4);
        sp78 = temp_f6 - M2C_FIELD(temp_r5, f32 *, 0xA8);
        sp68 = sp74;
        sp6C = sp78;
        sp7C = lbl_15_rodata_C0 - M2C_FIELD(temp_r5, f32 *, 0xAC);
        sp70 = sp7C;
        M2C_FIELD(temp_r5, f32 *, 0x98) = (f32) (M2C_FIELD(temp_r5, f32 *, 0x98) + (sp68 * lbl_80385B08));
        M2C_FIELD(temp_r5, f32 *, 0x9C) = (f32) (M2C_FIELD(temp_r5, f32 *, 0x9C) + (sp6C * lbl_80385B08));
        M2C_FIELD(temp_r5, f32 *, 0xA0) = (f32) (M2C_FIELD(temp_r5, f32 *, 0xA0) + (sp70 * lbl_80385B08));
        M2C_FIELD(temp_r5, f32 *, 0xA4) = temp_f5;
        M2C_FIELD(temp_r5, f32 *, 0xA8) = temp_f6;
        M2C_FIELD(temp_r5, f32 *, 0xAC) = (f32) lbl_15_rodata_C0;
    }
    if ((u8) M2C_FIELD(temp_r30, u8 *, 0x128) == 1) {
        fn_800D335C((u32) &sp40, (u32) (self + 0xC8), (u32) self, 0xCEU, 0U, 0U, 0U, 1U, lbl_15_rodata_1CC);
        sp38 = M2C_FIELD(self, s32 *, 0xC8);
        sp3C = M2C_FIELD(self, s32 *, 0xCC);
        fn_800D2EF8(&sp38, (s32) (self + 0x40));
        M2C_FIELD(self, u8 *, 0xD4) = 1U;
        M2C_FIELD(self, f32 *, 0xD0) = (f32) lbl_15_rodata_130;
        M2C_FIELD(temp_r30, u8 *, 0x128) = 0U;
    }
    if ((u8) M2C_FIELD(temp_r30, u8 *, 0x128) == 2) {
        fn_800D31D8(self + 0xC8, 1, (s32) &lbl_15_rodata_1B4);
        fn_800D31D8(self + 0xE4, 1, (s32) &lbl_15_rodata_130);
        M2C_FIELD(self, u8 *, 0xD4) = 0U;
        M2C_FIELD(temp_r30, u8 *, 0x128) = 0U;
    }
    if ((u8) M2C_FIELD(self, u8 *, 0xD4) != 0) {
        M2C_FIELD(self, f32 *, 0xD0) = (f32) (M2C_FIELD(self, f32 *, 0xD0) - lbl_80385B08);
        sp8C = lbl_15_rodata_C0;
        sp90 = lbl_15_rodata_C0;
        sp94 = lbl_15_rodata_EC;
        fn_80011AE8((u32) &spF0, 0U, (u32) (self + 0x40));
        fn_800131C4(&sp80, &sp8C, &spF0);
        if (M2C_BITWISE(f32, fn_80061F84((u32) (self + 0x70), (u32) &sp80, (u32) &spBC, 0U, 2U, lbl_15_rodata_EC, lbl_15_rodata_D8, ((s32)0), ((s32)0), ((s32)0))) > lbl_15_rodata_C0) {
            M2C_FIELD(self, f32 *, 0xD8) = spD0;
            M2C_FIELD(self, f32 *, 0xDC) = (float)(u32) (spD4);
            M2C_FIELD(self, f32 *, 0xE0) = (float)(u32) (spD8);
            ((s32)0);
            if (M2C_FIELD(self, f32 *, 0xD0) == lbl_15_rodata_C0) {
                temp_r3_2 = M2C_FIELD(self, u32 **, 0xE4);
                var_r4 = 0;
                if ((temp_r3_2 != NULL) && ((u32) *temp_r3_2 == (u32) M2C_FIELD(self, u32 *, 0xE8))) {
                    var_r4 = 1;
                }
                if (!var_r4) {
                    fn_800D335C((u32) &sp30, (u32) (self + 0xE4), (u32) self, 0xCBU, 0U, 0U, 0U, 1U, lbl_15_rodata_1CC);
                    sp28 = M2C_FIELD(self, u32 **, 0xE4);
                    sp2C = M2C_FIELD(self, u32 *, 0xE8);
                    fn_800D2D78(&sp28, (s32) (self + 0xD8));
                    sp20 = M2C_FIELD(self, u32 **, 0xE4);
                    sp24 = M2C_FIELD(self, u32 *, 0xE8);
                    fn_800D21CC(&sp20, 0);
                    sp18 = M2C_FIELD(self, u32 **, 0xE4);
                    sp1C = M2C_FIELD(self, u32 *, 0xE8);
                    fn_800D1680(&sp18, -1, ((s32)0));
                }
            }
            ((s32)0);
            if (M2C_FIELD(self, f32 *, 0xD0) == lbl_15_rodata_C0) {
                /* add `extern f32 fn_8003C92C(s32);` at file scope if retail shows a bare `bl` with no conversion */
                temp_f31 = fn_8003C92C((s32) &lbl_15_rodata_1A8, (s32) &lbl_15_rodata_12C);
                fn_800D335C((u32) &sp10, (u32) &lbl_80386170, 0U, 0xC8U, (u32) &spD0, 0U, 0U, 1U, fn_8003C92C((s32) &lbl_15_rodata_1D4, (s32) &lbl_15_rodata_140));
                sp8 = M2C_FIELD(&lbl_80386170, s32 *, 0);
                spC = M2C_FIELD(&lbl_80386170, s32 *, 4);
                fn_800D32DC(&sp8, 0, (s32) &lbl_80386170, ((s32)0));
            }
        }
    }
    var_r4_2 = 0;
    temp_r5_2 = temp_r31 + ((M2C_FIELD(temp_r31, s32 *, 0x194) * 0xB0) + 0x198);
    temp_r3_3 = M2C_FIELD(temp_r5_2, u32 **, 0xC);
    if ((temp_r3_3 != NULL) && ((u32) *temp_r3_3 == (u32) M2C_FIELD(temp_r5_2, u32 *, 0x10))) {
        var_r4_2 = 1;
    }
    if (var_r4_2 != 0) {
        M2C_FIELD(temp_r5_2, f32 *, 0x20) = (f32) M2C_FIELD(self, f32 *, 0x70);
        M2C_FIELD(temp_r5_2, f32 *, 0x24) = (f32) M2C_FIELD(self, f32 *, 0x74);
        M2C_FIELD(temp_r5_2, f32 *, 0x28) = (f32) M2C_FIELD(self, f32 *, 0x78);
    }
    fn_15_577C(temp_r31 + 0x198);
    fn_15_577C(temp_r31 + 0x248);
}
