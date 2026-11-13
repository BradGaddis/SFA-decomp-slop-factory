#include "types.h"

extern void fn_17_535C();
extern void fn_17_5364();
extern void fn_17_53A4();
extern void fn_17_5528();
extern void fn_17_5570();
__declspec(section ".data") extern f32 lbl_17_rodata_10C;
__declspec(section ".data") extern f32 lbl_17_rodata_134;
__declspec(section ".data") extern f32 lbl_17_rodata_13C;
__declspec(section ".data") extern f32 lbl_17_rodata_144;
__declspec(section ".data") extern f32 lbl_17_rodata_150;
__declspec(section ".data") extern const f32 lbl_17_rodata_154;
__declspec(section ".data") extern const f32 lbl_17_rodata_19C;
__declspec(section ".data") extern const f32 lbl_17_rodata_1A0;
__declspec(section ".data") extern f32 lbl_17_rodata_1A4;
__declspec(section ".data") extern f32 lbl_17_rodata_1A8;
__declspec(section ".data") extern f32 lbl_17_rodata_1AC;
__declspec(section ".data") extern M2C_UNK lbl_17_rodata_AC;
__declspec(section ".data") extern M2C_UNK lbl_17_rodata_B8;
__declspec(section ".data") extern f32 lbl_17_rodata_C0;
__declspec(section ".data") extern const f32 lbl_17_rodata_C8;
__declspec(section ".data") extern f32 lbl_17_rodata_D8;
__declspec(section ".data") extern f32 lbl_17_rodata_E0;
__declspec(section ".data") extern f32 lbl_17_rodata_E4;
__declspec(section ".data") extern f32 lbl_17_rodata_E8;
extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AFC;
extern f32 lbl_80385B00;
extern f32 lbl_80385B08;

void fn_17_4BB8(u8 * __restrict arg0) {
    u8 *self = arg0;
    f32 sp70;
    f32 sp6C;
    f32 sp68;
    f32 sp64;
    f32 sp60;
    f32 sp5C;
    f32 sp58;
    f32 sp54;
    f32 sp50;
    u16 sp4C;
    s32 sp48;
    s16 sp44;
    s16 sp42;
    s16 sp40;
    s32 sp3C;
    s32 sp38;
    M2C_UNK sp30;
    M2C_UNK sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    M2C_UNK sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f25;
    f32 temp_f25_2;
    f32 temp_f26;
    f32 temp_f26_2;
    f32 temp_f27;
    f32 temp_f27_2;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f30;
    s32 temp_ctr;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r27;
    s32 temp_r30;
    u32 *temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r4_2;
    u32 temp_r4_3;
    u32 temp_ret;
    void *temp_r3_4;
    void *temp_r4;
    u8 *phi_r5;
    u8 phi_r4;
    s32 phi_r30;
    s32 phi_ctr;
    s32 phi_r30_2;
    f32 phi_f3;
    f32 phi_f3_2;

    sp68 = M2C_FIELD(&lbl_17_rodata_AC, f32 *, 0);
    sp6C = M2C_FIELD(&lbl_17_rodata_AC, f32 *, 4);
    sp70 = M2C_FIELD(&lbl_17_rodata_AC, f32 *, 8);
    sp48 = M2C_FIELD(&lbl_17_rodata_B8, s32 *, 0);
    sp4C = M2C_FIELD(&lbl_17_rodata_B8, u16 *, 4);
    fn_8001FDE0(self);
    temp_r4 = M2C_FIELD(self, void **, 0x100);
    if ((u8) M2C_FIELD(temp_r4, u8 *, 0x20C) != 0) {
        temp_r0 = M2C_FIELD(self, s32 *, 0x34);
        switch (temp_r0) {                          /* switch 1; irregular */
        case 0:                                     /* switch 1 */
            temp_r4_2 = M2C_FIELD(self, u32 *, 0x180);
            if (temp_r4_2 != 0) {
                fn_8003CFD0((u32) &lbl_802B2900, temp_r4_2);
                M2C_FIELD(self, u32 *, 0x180) = 0U;
            }
            fn_800D31D8(self + 0x118, 1, (s32) &lbl_17_rodata_19C);
            fn_800D31D8(self + 0x120, 1, (s32) &lbl_17_rodata_19C);
            M2C_FIELD(self, s32 *, 0x178) = 0;
            M2C_FIELD(self, f32 *, 0x17C) = (f32) lbl_17_rodata_C0;
            M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
            break;
        case 1:                                     /* switch 1 */
            M2C_FIELD(self, f32 *, 0x17C) = (f32) (M2C_FIELD(self, f32 *, 0x17C) - lbl_80385B08);
            ((s32)0);
            if (M2C_FIELD(self, f32 *, 0x17C) == lbl_17_rodata_C0) {
                phi_r5 = self;
                phi_r30 = 0;
                phi_ctr = 0xA;
loop_10:
                temp_r3 = M2C_FIELD(phi_r5, u32 **, 0x128);
                phi_r4 = 0U;
                if ((temp_r3 != NULL) && ((u32) *temp_r3 == (u32) M2C_FIELD(phi_r5, u32 *, 0x12C))) {
                    phi_r4 = 1U;
                }
                if (phi_r4 == 0) {
                    sp5C = M2C_FIELD(M2C_FIELD(self, void **, 0x100), f32 *, 0x80) + fn_8003C92C((s32) &lbl_17_rodata_E4, (s32) &lbl_17_rodata_1A0);
                    sp60 = M2C_FIELD(M2C_FIELD(self, void **, 0x100), f32 *, 0x84) + fn_8003C92C((s32) &lbl_17_rodata_E4, (s32) &lbl_17_rodata_1A0);
                    sp64 = M2C_FIELD(M2C_FIELD(self, void **, 0x100), f32 *, 0x88) + fn_8003C92C((s32) &lbl_17_rodata_10C, (s32) &lbl_17_rodata_1A4);
                    fn_800D335C((u32) &sp30, (u32) (self + ((phi_r30 * 8) + 0x128)), (u32) self, 0x18U, (u32) &sp5C, 0U, 0U, 1U, fn_8003C92C((s32) &lbl_17_rodata_1AC, (s32) &lbl_17_rodata_1A8));
                    M2C_FIELD(self, f32 *, 0x17C) = fn_8003C92C((s32) &lbl_17_rodata_154, (s32) &lbl_17_rodata_150);
                } else {
                    temp_ctr = phi_ctr - 1;
                    phi_r5 += 8;
                    phi_r30 += 1;
                    phi_ctr = temp_ctr;
                    if (temp_ctr != 0) {
                        goto loop_10;
                    }
                }
            }
            break;
        }
        M2C_FIELD(self, s32 *, 0x178) = (s32) (M2C_FIELD(self, s32 *, 0x178) + ((s32) (lbl_80385AFC << 0xD) >> 8));
        M2C_FIELD(self, f32 *, 0x110) = (f32) ((lbl_17_rodata_154 * fn_8015F068(M2C_FIELD(self, s32 *, 0x178))) + lbl_17_rodata_D8);
        return;
    }
    temp_r0_2 = M2C_FIELD(self, s32 *, 0x34);
    switch (temp_r0_2) {                            /* switch 2; irregular */
    case 0:                                         /* switch 2 */
        if ((u8) M2C_FIELD(temp_r4, u8 *, 0x22C) == 2) {
            M2C_FIELD(temp_r4, s8 *, 0x22E) = 2;
            M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
        }
        break;
    case 1:                                         /* switch 2 */
        fn_800D335C((u32) &sp28, (u32) (self + 0x118), (u32) self, 0xE1U, (u32) &sp68, (u32) &sp48, 0U, 1U, lbl_17_rodata_134);
        sp20 = M2C_FIELD(self, s32 *, 0x118);
        sp24 = M2C_FIELD(self, s32 *, 0x11C);
        fn_800D2EF8(&sp20, (s32) (self + 0x40));
        sp18 = M2C_FIELD(self, s32 *, 0x118);
        sp1C = M2C_FIELD(self, s32 *, 0x11C);
        fn_800D20C8(&sp18, 1);
        temp_r3_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) self, -1, 0x50);
        if (temp_r3_2 != 0) {
            M2C_FIELD(temp_r3_2, void **, 0x38) = (void *) (self + 0x70);
            M2C_FIELD(temp_r3_2, f32 *, 0x3C) = (f32) M2C_FIELD(self, f32 *, 0x70);
            M2C_FIELD(temp_r3_2, f32 *, 0x40) = (f32) M2C_FIELD(self, f32 *, 0x74);
            M2C_FIELD(temp_r3_2, f32 *, 0x44) = (f32) M2C_FIELD(self, f32 *, 0x78);
            M2C_FIELD(temp_r3_2, u32 *, 0x48) = fn_800911D4(0x19U, temp_r3_2 + 0x3C, 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_17_rodata_C8, lbl_17_rodata_C0);
            M2C_FIELD(temp_r3_2, u32 *, 0x4C) = fn_800911D4(0x1EU, temp_r3_2 + 0x3C, 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_17_rodata_C8, lbl_17_rodata_C0);
            M2C_FIELD(temp_r3_2, M2C_UNK **, 0x20) = (int *) (&fn_17_5570);
            M2C_FIELD(temp_r3_2, M2C_UNK **, 0x28) = (int *) (&fn_17_5528);
        }
        M2C_FIELD(self, u32 *, 0x180) = temp_r3_2;
        M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
        break;
    case 2:                                         /* switch 2 */
        if ((u8) M2C_FIELD(temp_r4, u8 *, 0x22C) == 3) {
            M2C_FIELD(temp_r4, s8 *, 0x22E) = 3;
            fn_800D31D8(self + 0x118, 1, ((s32)0));
            temp_r4_3 = M2C_FIELD(self, u32 *, 0x180);
            if (temp_r4_3 != 0) {
                fn_8003CFD0((u32) &lbl_802B2900, temp_r4_3);
                M2C_FIELD(self, u32 *, 0x180) = 0U;
            }
            M2C_FIELD(self, u32 *, 0x114) = 0U;
            M2C_FIELD(self, s32 *, 0x34) = 0;
        } else {
            temp_f25 = M2C_FIELD(self, f32 *, 0x70) + sp68;
            temp_f26 = M2C_FIELD(self, f32 *, 0x74) + sp6C;
            temp_f27 = M2C_FIELD(self, f32 *, 0x78) + sp70;
            /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) self, -1, 0x110);
            temp_r3_3 = temp_ret;
            if (temp_r3_3 != 0) {
                fn_8002010C(temp_r3_3, 4U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
                M2C_FIELD(temp_r3_3, s16 *, 0xE4) = 0;
                M2C_FIELD(temp_r3_3, void **, 0x100) = (void *) M2C_FIELD(M2C_FIELD(temp_r3_3, void **, 0x10), void **, 0x10);
                M2C_FIELD(temp_r3_3, s32 *, 0x104) = (s32) M2C_FIELD(M2C_FIELD(temp_r3_3, void **, 0x100), s32 *, 0xC8);
                M2C_FIELD(temp_r3_3, s32 *, 0x108) = 0;
                M2C_FIELD(temp_r3_3, s32 *, 0x10C) = 0;
                M2C_FIELD(temp_r3_3, s32 *, 0xA8) = 0;
                M2C_FIELD(temp_r3_3, M2C_UNK **, 0xC4) = (int *) (&fn_17_535C);
                M2C_FIELD(temp_r3_3, s8 *, 0xCC) = 0xD;
                M2C_FIELD(temp_r3_3, f32 *, 0x80) = temp_f25;
                M2C_FIELD(temp_r3_3, f32 *, 0x84) = temp_f26;
                M2C_FIELD(temp_r3_3, f32 *, 0x88) = temp_f27;
                M2C_FIELD(temp_r3_3, M2C_UNK **, 0x20) = (int *) (&fn_17_53A4);
                M2C_FIELD(temp_r3_3, M2C_UNK **, 0x24) = (int *) (&fn_17_5364);
                M2C_FIELD(temp_r3_3, s32 *, 0x2C) = 0;
                M2C_FIELD(temp_r3_3, s32 *, 0x28) = 0;
                M2C_FIELD(temp_r3_3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_3, u16 *, 6) & 0xFFFE);
            }
        }
        break;
    }
    temp_r3_4 = M2C_FIELD(self, void **, 0x100);
    if (((u8) M2C_FIELD(temp_r3_4, u8 *, 0x22F) != 0) && ((u8) M2C_FIELD(temp_r3_4, u8 *, 0x20C) == 0)) {
        sp38 = 0;
        sp3C = -1;
        temp_f29 = lbl_17_rodata_E0;
        temp_f30 = lbl_17_rodata_E4;
        temp_f25_2 = lbl_17_rodata_E8;
        temp_f26_2 = lbl_17_rodata_144;
        temp_f27_2 = lbl_17_rodata_C0;
        temp_f28 = lbl_17_rodata_1A0;
        phi_r30_2 = 0;
        do {
            temp_r27 = (s32) ((temp_f29 * (temp_f30 * (f32) phi_r30_2)) / temp_f25_2);
            sp50 = temp_f26_2 * fn_8015F068(temp_r27);
            temp_f2 = temp_f26_2 * fn_8015EFD0(temp_r27);
            sp42 = 0;
            sp54 = temp_f2;
            sp58 = temp_f27_2;
            sp40 = -0x2AAA;
            sp44 = (s16) ((temp_f29 * (temp_f28 * (f32) phi_r30_2)) / temp_f25_2);
            fn_800D335C((u32) &sp10, (u32) &sp38, (u32) self, 0xE0U, (u32) &sp50, (u32) &sp40, 0U, 1U, lbl_17_rodata_13C);
            sp8 = sp38;
            spC = sp3C;
            fn_800D2EF8(&sp8, (s32) (self + 0x40));
            temp_r30 = phi_r30_2 + 1;
            phi_r30_2 = temp_r30;
        } while (temp_r30 < 6);
        M2C_FIELD(M2C_FIELD(self, void **, 0x100), u8 *, 0x22F) = 0U;
        M2C_FIELD(self, u32 *, 0x114) = 1U;
    }
    if ((u32) M2C_FIELD(self, u32 *, 0x114) != 0U) {
        M2C_FIELD(self, f32 *, 0x110) = (f32) ((lbl_17_rodata_150 * lbl_80385B00) + M2C_FIELD(self, f32 *, 0x110));
        temp_f0 = M2C_FIELD(self, f32 *, 0x110);
        phi_f3 = lbl_17_rodata_C8;
        if (temp_f0 > lbl_17_rodata_C8) {

        } else {
            phi_f3 = temp_f0;
        }
        M2C_FIELD(self, f32 *, 0x110) = phi_f3;
        return;
    }
    M2C_FIELD(self, f32 *, 0x110) = (f32) -((lbl_17_rodata_150 * lbl_80385B00) - M2C_FIELD(self, f32 *, 0x110));
    temp_f0_2 = M2C_FIELD(self, f32 *, 0x110);
    phi_f3_2 = lbl_17_rodata_C0;
    if (lbl_17_rodata_C0 > temp_f0_2) {

    } else {
        phi_f3_2 = temp_f0_2;
    }
    M2C_FIELD(self, f32 *, 0x110) = phi_f3_2;
}
