#include "types.h"

__declspec(section ".data") extern const f32 lbl_18_rodata_104;
__declspec(section ".data") extern f32 lbl_18_rodata_114;
__declspec(section ".data") extern f32 lbl_18_rodata_12C;
__declspec(section ".data") extern const f32 lbl_18_rodata_164;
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

extern f32 fn_8003C92C();
extern f32 fn_800469A8();
void fn_18_6044(u8 * __restrict arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    u8 *self = arg0;
    f32 sp30;
    s32 sp2C;
    s32 sp28;
    f32 sp24;
    s32 sp20;
    s32 sp1C;
    f32 sp18;
    s32 sp14;
    s32 sp10;
    f32 sp8;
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
            sp28 = 0;
            sp2C = 0;
            *((s32 *) &sp30) = lbl_18_rodata_12C;
            fn_8003C754(self + 0x90, &sp28);
            M2C_FIELD(self, f32 *, 0x94) = (f32) lbl_18_rodata_170;
            sp28 = 0x1000;
            sp2C = 0;
            *((s32 *) &sp30) = lbl_18_rodata_16C;
            fn_8003C754(self + 0x9C, &sp28);
            M2C_FIELD(self, f32 *, 0xA0) = (f32) lbl_18_rodata_174;
            break;
        case 1:                                     /* switch 2 */
            sp28 = -0x800;
            sp2C = 0;
            sp30 = lbl_18_rodata_12C;
            fn_8003C754(self + 0x90, &sp28);
            M2C_FIELD(self, f32 *, 0x94) = (f32) lbl_18_rodata_114;
            sp28 = -0x2000;
            sp2C = 0;
            sp30 = lbl_18_rodata_16C;
            fn_8003C754(self + 0x9C, &sp28);
            M2C_FIELD(self, f32 *, 0xA0) = (f32) lbl_18_rodata_174;
            break;
        case 3:                                     /* switch 2 */
            sp28 = 0x800;
            sp2C = 0;
            sp30 = lbl_18_rodata_12C;
            fn_8003C754(self + 0x90, &sp28);
            M2C_FIELD(self, f32 *, 0x94) = (f32) lbl_18_rodata_12C;
            sp28 = 0x2000;
            sp2C = 0;
            sp30 = lbl_18_rodata_16C;
            fn_8003C754(self + 0x9C, &sp28);
            M2C_FIELD(self, f32 *, 0xA0) = (f32) lbl_18_rodata_178;
            break;
        }
block_18:
        M2C_FIELD(self, s16 *, 0xAA) = 0;
        var_f1 = fn_8003C92C((s32) &lbl_18_rodata_8C, (s32) &lbl_18_rodata_164);
        M2C_FIELD(self, f32 *, 0xAC) = var_f1;
        M2C_FIELD(self, f32 *, 0x40) = (f32) M2C_FIELD(self, f32 *, 0x90);
        M2C_FIELD(self, f32 *, 0x44) = (f32) M2C_FIELD(self, f32 *, 0x94);
        M2C_FIELD(self, f32 *, 0x48) = (f32) M2C_FIELD(self, f32 *, 0x98);
        M2C_FIELD(self, s32 *, 0x34) = 2;
    case 2:                                         /* switch 1 */
        temp_r4 = self + 0x40;
        fn_800208FC((u32) M2C_FIELD(self, void **, 0x38), (u32) temp_r4, (u32) temp_r4, (u32) &sp8, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
        var_f1 = sp8;
        if (var_f1 < lbl_18_rodata_E0) {
            M2C_FIELD(self, u8 *, 0xA8) = 0U;
            M2C_FIELD(self, f32 *, 0x54) = (f32) lbl_18_rodata_184;
            M2C_FIELD(self, f32 *, 0x58) = (f32) lbl_18_rodata_84;
            M2C_FIELD(self, f32 *, 0x40) = (f32) M2C_FIELD(self, f32 *, 0x9C);
            M2C_FIELD(self, f32 *, 0x44) = (f32) M2C_FIELD(self, f32 *, 0xA0);
            M2C_FIELD(self, f32 *, 0x48) = (f32) M2C_FIELD(self, f32 *, 0xA4);
            /* add `extern f32 fn_8003C92C(s32);` at file scope if retail shows a bare `bl` with no conversion */
            var_f1 = fn_8003C92C((s32) &lbl_18_rodata_104, (s32) &lbl_18_rodata_74);
            if (var_f1 < lbl_18_rodata_7C) {
                var_f1 = M2C_BITWISE(f32, fn_80045AA8((u32) M2C_FIELD(self, void **, 0x38), (s16) (u16) M2C_FIELD(temp_r31, s32 *, 0x98) > 0));
            }
            M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
        }
        break;
    case 1:                                         /* switch 1 */
        temp_r28 = fn_8003C8FC((s32) self);
        temp_r3 = fn_8015F1BC(M2C_FIELD(temp_r31, f32 *, 0x80), M2C_FIELD(temp_r31, f32 *, 0x88), M2C_ERROR(/* Read from unset register $f3 */));
        sp1C = temp_r3 + (temp_r28 << 9);
        sp20 = 0;
        sp24 = lbl_18_rodata_178;
        fn_8003C754(self + 0x90, &sp1C);
        M2C_FIELD(self, f32 *, 0x94) = fn_8003C92C((s32) &lbl_18_rodata_17C, (s32) &lbl_18_rodata_12C);
        temp_r0_3 = temp_r28 * fn_8003C9A4(0x2000, 0x6000);
        sp24 = lbl_18_rodata_16C;
        sp1C = temp_r3 + temp_r0_3;
        fn_8003C754(self + 0x9C, &sp1C);
        M2C_FIELD(self, f32 *, 0xA0) = fn_8003C92C((s32) &lbl_18_rodata_180, (s32) &lbl_18_rodata_178);
        M2C_FIELD(self, u8 *, 0xA8) = 1U;
        goto block_18;
    case 3:                                         /* switch 1 */
        temp_r4_2 = self + 0x40;
        fn_800208FC((u32) temp_r31, (u32) temp_r4_2, (u32) temp_r4_2, (u32) &sp8, var_f1, farg1, farg2, farg3, farg4);
        var_f1 = sp8;
        if (var_f1 < lbl_18_rodata_E0) {
            var_f1 = fn_8003C92C((s32) &lbl_18_rodata_C0, (s32) &lbl_18_rodata_74);
            if (var_f1 < lbl_18_rodata_104) {
                temp_r28_2 = fn_8003C8FC((s32) &lbl_18_rodata_104);
                temp_r28_3 = fn_8003C9A4(0x800, 0x2000) * temp_r28_2;
                sp10 = fn_8015F1BC(M2C_FIELD(temp_r31, f32 *, 0x80), M2C_FIELD(temp_r31, f32 *, 0x88), M2C_ERROR(/* Read from unset register $f3 */)) + temp_r28_3;
                sp14 = 0;
                sp18 = lbl_18_rodata_16C;
                fn_8003C754(self + 0x9C, &sp10);
                var_f1 = fn_8003C92C((s32) &lbl_18_rodata_DC, (s32) &lbl_18_rodata_12C);
                M2C_FIELD(self, f32 *, 0xA0) = var_f1;
                M2C_FIELD(self, f32 *, 0x40) = (f32) M2C_FIELD(self, f32 *, 0x9C);
                M2C_FIELD(self, f32 *, 0x44) = (f32) M2C_FIELD(self, f32 *, 0xA0);
                M2C_FIELD(self, f32 *, 0x48) = (f32) M2C_FIELD(self, f32 *, 0xA4);
                M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
            } else {
                M2C_FIELD(self, s32 *, 0x34) = 1;
            }
        }
        break;
    case 4:                                         /* switch 1 */
        temp_r4_3 = self + 0x40;
        fn_800208FC((u32) temp_r31, (u32) temp_r4_3, (u32) temp_r4_3, (u32) &sp8, var_f1, farg1, farg2, farg3, farg4);
        var_f1 = sp8;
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
        var_f1 = M2C_FIELD(self, f32 *, 0xAC);
        if (var_f1 < lbl_18_rodata_74) {
            var_f1 = M2C_BITWISE(f32, fn_800469A8((u32) M2C_FIELD(self, void **, 0x38)));
            M2C_FIELD(self, f32 *, 0xAC) = var_f1;
            M2C_FIELD(self, s16 *, 0xAA) = (s16) (M2C_FIELD(self, s16 *, 0xAA) + 1);
            if ((s16) M2C_FIELD(self, s16 *, 0xAA) >= 3) {
                M2C_FIELD(self, s16 *, 0xAA) = 0;
                var_f1 = fn_8003C92C((s32) &lbl_18_rodata_A8, (s32) &lbl_18_rodata_AC);
                M2C_FIELD(self, f32 *, 0xAC) = (f32) (M2C_FIELD(self, f32 *, 0xAC) + var_f1);
            }
        }
    }
    if (temp_f31 > M2C_FIELD(self, f32 *, 0x50)) {
        fn_8004A6E8((u32) M2C_FIELD(self, void **, 0x38), -1U, var_f1, M2C_ERROR(/* Read from unset register $f2 */));
        fn_800482C4(M2C_FIELD(self, void **, 0x38), 1);
    } else {
        fn_8004A6E8((u32) M2C_FIELD(self, void **, 0x38), 1U, var_f1, M2C_ERROR(/* Read from unset register $f2 */));
        fn_800482C4(M2C_FIELD(self, void **, 0x38), 0);
    }
    fn_800FE83C(M2C_FIELD(temp_r31, s32 *, 0x94), M2C_FIELD(M2C_FIELD(self, void **, 0x38), u8 *, 0x2B0) + 7, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */));
    temp_r3_2 = M2C_FIELD(self, void **, 0x38);
    if ((u8) M2C_FIELD(temp_r3_2, u8 *, 0x2B2) != 0) {
        fn_8010B150(temp_r31 + 0x80, (s32) M2C_FIELD(temp_r3_2, u8 *, 0x2B1));
    }
}
