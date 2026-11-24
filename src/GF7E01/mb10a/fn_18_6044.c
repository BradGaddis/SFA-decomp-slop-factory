#include "types.h"

__declspec(section ".data") extern f32 lbl_18_rodata_104;
__declspec(section ".data") extern f32 lbl_18_rodata_114;
__declspec(section ".data") extern f32 lbl_18_rodata_12C;
__declspec(section ".data") extern f32 lbl_18_rodata_164;
__declspec(section ".data") extern f32 lbl_18_rodata_16C;
__declspec(section ".data") extern f32 lbl_18_rodata_170;
__declspec(section ".data") extern f32 lbl_18_rodata_174;
__declspec(section ".data") extern f32 lbl_18_rodata_178;
__declspec(section ".data") extern f32 lbl_18_rodata_17C;
__declspec(section ".data") extern f32 lbl_18_rodata_180;
__declspec(section ".data") extern f32 lbl_18_rodata_184;
__declspec(section ".data") extern f32 lbl_18_rodata_188;
__declspec(section ".data") extern f32 lbl_18_rodata_74;
__declspec(section ".data") extern f32 lbl_18_rodata_7C;
__declspec(section ".data") extern f32 lbl_18_rodata_84;
__declspec(section ".data") extern f32 lbl_18_rodata_8C;
__declspec(section ".data") extern f32 lbl_18_rodata_A8;
__declspec(section ".data") extern f32 lbl_18_rodata_AC;
__declspec(section ".data") extern f32 lbl_18_rodata_C0;
__declspec(section ".data") extern f32 lbl_18_rodata_DC;
__declspec(section ".data") extern f32 lbl_18_rodata_E0;
extern f32 lbl_80385B08;

extern f32 fn_8003C92C(f32 a, f32 b);
extern f32 fn_800469A8(void *a);
extern f32 fn_80045AA8(void *a, s32 b);
extern void fn_8003C754(void *a, void *b);
extern void fn_800208FC(void *a, void *b, void *c, void *d);
extern void *fn_8003C8FC(void *a);
extern s32 fn_8003C9A4(u32 a, u32 b);
extern s32 fn_8015F1BC(f32 a, f32 b);
extern void fn_8004A6E8(void *a, s32 b);
extern void fn_800482C4(void *a, s32 b);
extern void fn_800FE83C(s32 a, s32 b, f32 c, f32 d, f32 e);
extern void fn_8010B150(void *a, u32 b);
void fn_18_6044(u8 * __restrict arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    u8 *self = arg0;
    u8 frame[0x2C];
    f32 temp_f31;
    f32 var_f1;
    s16 temp_r3;
    s32 temp_r0;
    s32 temp_r0_3;
    s32 temp_r28;
    s32 temp_r28_2;
    s32 temp_r28_3;
    u8 temp_r0_2;
    void *temp_r30;
    u8 *temp_r31;
    void *temp_r3_2;
    void *temp_r4;
    void *temp_r4_3;
    u32 b0;
    void *temp_r4_2;

    var_f1 = farg0;
    temp_r0 = M2C_FIELD(self, s32 *, 0x34);
    temp_r30 = M2C_FIELD(self, void **, 0x10);
    temp_r31 = M2C_FIELD(self, void **, 0x38);
    temp_f31 = M2C_FIELD(self, f32 *, 0x50);
    switch (temp_r0) {                              /* switch 1; irregular */
    case 0:                                         /* switch 1 */
        temp_r0_2 = M2C_FIELD(temp_r31, u8 *, 0x2B0);
        switch ((s32) temp_r0_2) {                  /* switch 2; irregular */
        case 2:                                     /* switch 2 */
            *(s32 *) (frame + 0x20) = 0;
            *(s32 *) (frame + 0x24) = 0;
            *(f32 *) (frame + 0x28) = lbl_18_rodata_12C;
            fn_8003C754(self + 0x90, (void *) (frame + 0x20));
            M2C_FIELD(self, f32 *, 0x94) = (f32) lbl_18_rodata_170;
            *(s32 *) (frame + 0x20) = 0x1000;
            *(s32 *) (frame + 0x24) = 0;
            *(f32 *) (frame + 0x28) = lbl_18_rodata_16C;
            fn_8003C754(self + 0x9C, (void *) ((volatile u8 *) frame + 0x20));
            M2C_FIELD(self, f32 *, 0xA0) = (f32) lbl_18_rodata_174;
            break;
        case 1:                                     /* switch 2 */
            *(s32 *) (frame + 0x20) = -0x800;
            *(s32 *) (frame + 0x24) = 0;
            *(f32 *) (frame + 0x28) = lbl_18_rodata_12C;
            fn_8003C754(self + 0x90, (void *) (frame + 0x20));
            M2C_FIELD(self, f32 *, 0x94) = (f32) lbl_18_rodata_114;
            *(s32 *) (frame + 0x20) = -0x2000;
            *(s32 *) (frame + 0x24) = 0;
            *(f32 *) (frame + 0x28) = lbl_18_rodata_16C;
            fn_8003C754(self + 0x9C, (void *) ((volatile u8 *) frame + 0x20));
            M2C_FIELD(self, f32 *, 0xA0) = (f32) lbl_18_rodata_174;
            break;
        case 3:                                     /* switch 2 */
            *(s32 *) (frame + 0x20) = 0x800;
            *(s32 *) (frame + 0x24) = 0;
            *(f32 *) (frame + 0x28) = lbl_18_rodata_12C;
            fn_8003C754(self + 0x90, (void *) (frame + 0x20));
            M2C_FIELD(self, f32 *, 0x94) = (f32) lbl_18_rodata_12C;
            *(s32 *) (frame + 0x20) = 0x2000;
            *(s32 *) (frame + 0x24) = 0;
            *(f32 *) (frame + 0x28) = lbl_18_rodata_16C;
            fn_8003C754(self + 0x9C, (void *) ((volatile u8 *) frame + 0x20));
            M2C_FIELD(self, f32 *, 0xA0) = (f32) lbl_18_rodata_178;
            break;
        }
block_18:
        M2C_FIELD(self, s16 *, 0xAA) = 0;
        var_f1 = fn_8003C92C(lbl_18_rodata_164, lbl_18_rodata_8C);
        M2C_FIELD(self, f32 *, 0xAC) = var_f1;
        M2C_FIELD(self, f32 *, 0x40) = (f32) M2C_FIELD(self, f32 *, 0x90);
        M2C_FIELD(self, f32 *, 0x44) = (f32) M2C_FIELD(self, f32 *, 0x94);
        M2C_FIELD(self, f32 *, 0x48) = (f32) M2C_FIELD(self, f32 *, 0x98);
        M2C_FIELD(self, s32 *, 0x34) = 2;
    case 2:                                         /* switch 1 */
        temp_r4 = self + 0x40;
        fn_800208FC(M2C_FIELD(self, void **, 0x38), temp_r4, temp_r4, (void *) (frame + 0x00));
        var_f1 = *(f32 *) (frame + 0x00);
        if (var_f1 < lbl_18_rodata_E0) {
            M2C_FIELD(self, u8 *, 0xA8) = 0U;
            M2C_FIELD(self, f32 *, 0x54) = (f32) lbl_18_rodata_184;
            M2C_FIELD(self, f32 *, 0x58) = (f32) lbl_18_rodata_84;
            M2C_FIELD(self, f32 *, 0x40) = (f32) M2C_FIELD(self, f32 *, 0x9C);
            M2C_FIELD(self, f32 *, 0x44) = (f32) M2C_FIELD(self, f32 *, 0xA0);
            M2C_FIELD(self, f32 *, 0x48) = (f32) M2C_FIELD(self, f32 *, 0xA4);
            var_f1 = fn_8003C92C(lbl_18_rodata_74, lbl_18_rodata_104);
            if (var_f1 < lbl_18_rodata_7C) {
                var_f1 = fn_80045AA8(M2C_FIELD(self, void **, 0x38), (s16) (u16) M2C_FIELD(temp_r31, s32 *, 0x98) > 0);
            }
            M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
        }
        break;
    case 1:                                         /* switch 1 */
        temp_r28 = (s32) fn_8003C8FC(self);
        temp_r3 = (s16) fn_8015F1BC(M2C_FIELD(temp_r31, f32 *, 0x80), M2C_FIELD(temp_r31, f32 *, 0x88));
        *(s32 *) (frame + 0x14) = temp_r3 + (temp_r28 << 9);
        *(s32 *) (frame + 0x18) = 0;
        *(f32 *) (frame + 0x1C) = lbl_18_rodata_178;
        fn_8003C754(self + 0x90, (void *) (frame + 0x14));
        M2C_FIELD(self, f32 *, 0x94) = fn_8003C92C(lbl_18_rodata_12C, lbl_18_rodata_17C);
        temp_r0_3 = temp_r28 * fn_8003C9A4(0x2000, 0x6000);
        *(f32 *) (frame + 0x1C) = lbl_18_rodata_16C;
        *(s32 *) (frame + 0x14) = temp_r3 + temp_r0_3;
        fn_8003C754(self + 0x9C, (void *) ((volatile u8 *) frame + 0x14));
        M2C_FIELD(self, f32 *, 0xA0) = fn_8003C92C(lbl_18_rodata_178, lbl_18_rodata_180);
        M2C_FIELD(self, u8 *, 0xA8) = 1U;
        goto block_18;
    case 3:                                         /* switch 1 */
        temp_r4_2 = self + 0x40;
        fn_800208FC(temp_r31, temp_r4_2, temp_r4_2, (void *) (frame + 0x00));
        var_f1 = *(f32 *) (frame + 0x00);
        if (var_f1 < lbl_18_rodata_E0) {
            var_f1 = fn_8003C92C(lbl_18_rodata_74, lbl_18_rodata_C0);
            if (var_f1 < lbl_18_rodata_104) {
                temp_r28_2 = (s32) fn_8003C8FC(&lbl_18_rodata_104);
                temp_r28_3 = fn_8003C9A4(0x800, 0x2000) * temp_r28_2;
                *(s32 *) (frame + 0x08) = fn_8015F1BC(M2C_FIELD(temp_r31, f32 *, 0x80), M2C_FIELD(temp_r31, f32 *, 0x88)) + temp_r28_3;
                *(s32 *) (frame + 0x0C) = 0;
                *(f32 *) (frame + 0x10) = lbl_18_rodata_16C;
                fn_8003C754(self + 0x9C, (void *) (frame + 0x08));
                var_f1 = fn_8003C92C(lbl_18_rodata_12C, lbl_18_rodata_DC);
                M2C_FIELD(self, f32 *, 0xA0) = var_f1;
                M2C_FIELD(self, f32 *, 0x40) = (f32) M2C_FIELD(self, f32 *, 0x9C);
                M2C_FIELD(self, f32 *, 0x44) = *(volatile f32 *) &M2C_FIELD(self, f32 *, 0xA0);
                M2C_FIELD(self, f32 *, 0x48) = (f32) M2C_FIELD(self, f32 *, 0xA4);
                M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
            } else {
                M2C_FIELD(self, s32 *, 0x34) = 1;
            }
        }
        break;
    case 4:                                         /* switch 1 */
        temp_r4_3 = self + 0x40;
        fn_800208FC(temp_r31, temp_r4_3, temp_r4_3, (void *) (frame + 0x00));
        var_f1 = *(f32 *) (frame + 0x00);
        if (var_f1 < lbl_18_rodata_E0) {
            M2C_FIELD(self, s32 *, 0x34) = 1;
        }
        break;
    }
    if ((u8) M2C_FIELD(temp_r30, u8 *, 0xE6) != 0) {
        M2C_FIELD(self, f32 *, 0x44) = (f32) lbl_18_rodata_188;
        M2C_FIELD(self, u8 *, 0xA8) = 0U;
    }
    if ((u8) M2C_FIELD(self, u8 *, 0xA8) != 0) {
        M2C_FIELD(self, f32 *, 0xAC) = (f32) (M2C_FIELD(self, f32 *, 0xAC) - lbl_80385B08);
        var_f1 = *(volatile f32 *) &M2C_FIELD(self, f32 *, 0xAC);
        if (var_f1 < lbl_18_rodata_74) {
            var_f1 = fn_800469A8(M2C_FIELD(self, void **, 0x38));
            M2C_FIELD(self, f32 *, 0xAC) = var_f1;
            M2C_FIELD(self, s16 *, 0xAA) = (s16) (M2C_FIELD(self, s16 *, 0xAA) + 1);
            if (*(volatile s16 *) &M2C_FIELD(self, s16 *, 0xAA) >= 3) {
                M2C_FIELD(self, s16 *, 0xAA) = 0;
                var_f1 = fn_8003C92C(lbl_18_rodata_AC, lbl_18_rodata_A8);
                M2C_FIELD(self, f32 *, 0xAC) = (f32) (M2C_FIELD(self, f32 *, 0xAC) + var_f1);
            }
        }
    }
    if (temp_f31 > M2C_FIELD(self, f32 *, 0x50)) {
        fn_8004A6E8(M2C_FIELD(self, void **, 0x38), -1);
        fn_800482C4(M2C_FIELD(self, void **, 0x38), 1);
    } else {
        fn_8004A6E8(M2C_FIELD(self, void **, 0x38), 1);
        fn_800482C4(M2C_FIELD(self, void **, 0x38), 0);
    }
    fn_800FE83C(M2C_FIELD(temp_r31, s32 *, 0x94), M2C_FIELD(M2C_FIELD(self, void **, 0x38), u8 *, 0x2B0) + 7, M2C_FIELD(temp_r31, f32 *, 0x80), M2C_FIELD(temp_r31, f32 *, 0x84), M2C_FIELD(temp_r31, f32 *, 0x88));
    temp_r3_2 = M2C_FIELD(self, void **, 0x38);
    if ((u8) M2C_FIELD(temp_r3_2, u8 *, 0x2B2) != 0) {
        fn_8010B150(temp_r31 + 0x80, (u32) M2C_FIELD(temp_r3_2, u8 *, 0x2B1));
    }
}
