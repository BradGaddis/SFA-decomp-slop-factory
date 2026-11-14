#include "types.h"

extern void fn_13_7070();
extern void fn_13_7154();
__declspec(section ".data") extern M2C_UNK lbl_13_data_140;
__declspec(section ".data") extern s32 lbl_13_rodata_3E4;
__declspec(section ".data") extern const f32 lbl_13_rodata_6A0;
__declspec(section ".data") extern f32 lbl_13_rodata_6BC;
__declspec(section ".data") extern f32 lbl_13_rodata_6D0;
__declspec(section ".data") extern f32 lbl_13_rodata_6E4;
__declspec(section ".data") extern f32 lbl_13_rodata_70C;
__declspec(section ".data") extern f32 lbl_13_rodata_718;
__declspec(section ".data") extern f32 lbl_13_rodata_71C;
__declspec(section ".data") extern f32 lbl_13_rodata_720;
extern M2C_UNK lbl_802B2900;
extern volatile f32 lbl_80385B08;

extern f32 fn_8015EFD0();
extern f32 fn_8015F068();
void fn_13_79E0(u8 * __restrict arg0) {
    u8 *self = arg0;
    u8 *var_r27_2;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    M2C_UNK sp8;
    f32 temp_f0;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f31;
    s16 var_r29;
    u8 *var_r23_3;
    s32 temp_r0;
    s32 var_r23;
    s32 var_r24_2;
    s32 var_r24_3;
    u32 *var_r26;
    u32 temp_r3;
    u32 temp_ret;
    u32 var_r23_2;
    s32 *var_r24;
    u8 *var_r27;
    s32 sp24;

    var_r26 = M2C_FIELD(self, u32 **, 0xC0);
    if ((var_r26 != NULL) && ((u32) *var_r26 == (u32) M2C_FIELD(self, u32 *, 0xC4))) {

    } else {
        var_r26 = NULL;
    }
    temp_f2 = M2C_FIELD(self, f32 *, 0x180);
    if (temp_f2 > lbl_13_rodata_6A0) {
        M2C_FIELD(self, f32 *, 0x180) = (f32) (temp_f2 - lbl_80385B08);
        ((s32)0);
        if (M2C_FIELD(self, f32 *, 0x180) == lbl_13_rodata_6A0) {
  var_r24 = &lbl_13_rodata_3E4;
             temp_f29 = lbl_13_rodata_718;
            temp_f30 = lbl_13_rodata_71C;
            var_r27 = self;
            temp_f31 = lbl_13_rodata_720;
            var_r23 = 0;
            do {
  temp_f0 = temp_f30 * fn_8015EFD0(*var_r24);
                 temp_f28 = temp_f29 * fn_8015F068(*var_r24);
                M2C_FIELD(var_r27, f32 *, 0xD0) = temp_f28;
                var_r23 += 1;
                var_r24 += 4;
                M2C_FIELD(var_r27, f32 *, 0xD4) = temp_f0;
                M2C_FIELD(var_r27, f32 *, 0xD8) = temp_f31;
                var_r27 += 0xC;
            } while (var_r23 < 6);
            var_r27_2 = self;
            var_r29 = 0;
            do {
                /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
                temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) self, -1, 0x400);
                temp_r3 = temp_ret;
                if (temp_r3) {
                    fn_8002010C(temp_r3, 4U, M2C_BITWISE(f32, temp_ret), ((s32)0));
                    M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_13_7154);
                    M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *) (&fn_13_7070);
                    M2C_FIELD(temp_r3, s8 *, 0xAC) = 2;
                    M2C_FIELD(temp_r3, s16 *, 0x168) = 2;
                    M2C_FIELD(temp_r3, s16 *, 0x16A) = var_r29;
                    M2C_FIELD(temp_r3, s16 *, 0xF6) = 0x7E;
                    M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0xC000);
                    M2C_FIELD(temp_r3, f32 *, 0x150) = (f32) M2C_FIELD(&lbl_13_data_140, f32 *, 0x50);
                    M2C_FIELD(temp_r3, f32 *, 0x158) = (f32) M2C_FIELD(&lbl_13_data_140, f32 *, 0x54);
                    fn_8001F4C0((void *) temp_r3, (s32) (u16) *((u8 *)&lbl_13_data_140 + 0x20 + ((M2C_FIELD(temp_r3, s16 *, 0x168) * 0xC) + 8)));
                    M2C_FIELD(temp_r3, s16 *, 0xE4) = 0;
                    M2C_FIELD(temp_r3, void **, 0x100) = self;
                    if (self != NULL) {
                        M2C_FIELD(temp_r3, s32 *, 0x104) = (s32) M2C_FIELD(self, s32 *, 0);
                    }
                    var_r23_2 = temp_r3;
                    var_r24_2 = 0;
                    M2C_FIELD(temp_r3, f32 *, 0x110) = (f32) M2C_FIELD(self, f32 *, 0x70);
                    M2C_FIELD(temp_r3, f32 *, 0x114) = (f32) M2C_FIELD(self, f32 *, 0x74);
                    M2C_FIELD(temp_r3, f32 *, 0x118) = (f32) M2C_FIELD(self, f32 *, 0x78);
                    do {
                        var_r24_2 += 1;
                        M2C_FIELD(var_r23_2, s16 *, 0x178) = (s16) (fn_800203E4(0x14) + 0x1AE);
                        var_r23_2 += 2;
                    } while (var_r24_2 < 3);
                    fn_800D335C((u32) &sp8, temp_r3 + 0x18C, temp_r3, 0x25CU, 0U, 0U, 0U, 1U, lbl_13_rodata_6BC);
                    sp10 = M2C_FIELD(temp_r3, s32 *, 0x18C);
                    sp14 = M2C_FIELD(temp_r3, s32 *, 0x190);
                    fn_800D2EF8(&sp10, temp_r3 + 0x40);
                    sp18 = M2C_FIELD(temp_r3, s32 *, 0x18C);
                    sp1C = M2C_FIELD(temp_r3, s32 *, 0x190);
                    fn_800D18C8((s32) &sp18, 0x1633, 0);
                    sp20 = M2C_FIELD(temp_r3, s32 *, 0x18C);
                    sp24 = M2C_FIELD(temp_r3, s32 *, 0x190);
                    fn_800D1780((u32) &sp20, 0xFFU, 0xFFU, 0xFFU, 0x80U, -1U);
                }
                M2C_FIELD(var_r27_2, u32 *, 0x184) = temp_r3;
                if (temp_r3 != 0) {
                    M2C_FIELD(var_r27_2, s32 *, 0x188) = (s32) M2C_FIELD(temp_r3, s32 *, 0);
                }
                var_r29 += 1;
                var_r27_2 += 8;
            } while (var_r29 < 6);
            goto block_20;
        }
    } else {
block_20:
        if ((var_r26 != NULL) && ((u16) M2C_FIELD(self, u16 *, 8) != 0)) {
            M2C_FIELD(self, f32 *, 0x17C) = (f32) (M2C_FIELD(self, f32 *, 0x17C) - lbl_80385B08);
            temp_r0 = M2C_FIELD(self, s32 *, 0x34);
            if (temp_r0 != 1) {
                if (temp_r0 < 1) {
                    if (0 > temp_r0) {
                        goto block_32;
                    }
                    if ((s16) M2C_FIELD(self, s16 *, 0x1B6) >= 6) {
                        M2C_FIELD(self, f32 *, 0x17C) = (f32) lbl_13_rodata_6D0;
                        M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
                    } else {
                        ((s32)0);
                        if (M2C_FIELD(self, f32 *, 0x17C) == lbl_13_rodata_6A0) {
                            M2C_FIELD(self, s8 *, 0x168) = 0;
                            M2C_FIELD(self, s8 *, 0x169) = 0;
                            M2C_FIELD(self, s8 *, 0x16A) = 0;
                            M2C_FIELD(self, s8 *, 0x16B) = 0;
                            M2C_FIELD(self, s8 *, 0x16C) = 0;
                            M2C_FIELD(self, s8 *, 0x16D) = 0;
                            M2C_FIELD((self + (s8) M2C_FIELD((self + M2C_FIELD(self, s16 *, 0x1B6)), u8 *, 0x16E)), s8 *, 0x168) = 2;
                            M2C_FIELD(self, s16 *, 0x1B6) = (s16) (M2C_FIELD(self, s16 *, 0x1B6) + 1);
                            M2C_FIELD(self, f32 *, 0x17C) = (f32) M2C_FIELD(((u8 *)&lbl_13_data_140 + 0x20), f32 *, 0x18);
                        }
                    }
                    goto block_33;
                }
                goto block_32;
            }
            ((s32)0);
            if (M2C_FIELD(self, f32 *, 0x17C) == lbl_13_rodata_6A0) {
                M2C_FIELD(self, f32 *, 0xD0) = (f32) lbl_13_rodata_6A0;
                M2C_FIELD(self, f32 *, 0xD4) = (f32) lbl_13_rodata_6E4;
                M2C_FIELD(self, f32 *, 0xD8) = (f32) lbl_13_rodata_70C;
                M2C_FIELD(self, f32 *, 0xDC) = (f32) lbl_13_rodata_6A0;
                M2C_FIELD(self, f32 *, 0xE0) = (f32) lbl_13_rodata_6E4;
                M2C_FIELD(self, f32 *, 0xE4) = (f32) lbl_13_rodata_70C;
                M2C_FIELD(self, f32 *, 0xE8) = (f32) lbl_13_rodata_6A0;
                M2C_FIELD(self, f32 *, 0xEC) = (f32) lbl_13_rodata_6E4;
                M2C_FIELD(self, f32 *, 0xF0) = (f32) lbl_13_rodata_70C;
                M2C_FIELD(self, f32 *, 0xF4) = (f32) lbl_13_rodata_6A0;
                M2C_FIELD(self, f32 *, 0xF8) = (f32) lbl_13_rodata_6E4;
                M2C_FIELD(self, f32 *, 0xFC) = (f32) lbl_13_rodata_70C;
                M2C_FIELD(self, f32 *, 0x100) = (f32) lbl_13_rodata_6A0;
                M2C_FIELD(self, f32 *, 0x104) = (f32) lbl_13_rodata_6E4;
                M2C_FIELD(self, f32 *, 0x108) = (f32) lbl_13_rodata_70C;
                M2C_FIELD(self, f32 *, 0x10C) = (f32) lbl_13_rodata_6A0;
                M2C_FIELD(self, f32 *, 0x110) = (f32) lbl_13_rodata_6E4;
                M2C_FIELD(self, f32 *, 0x114) = (f32) lbl_13_rodata_70C;
                M2C_FIELD(self, f32 *, 0x17C) = (f32) lbl_13_rodata_6BC;
                M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
            }
block_32:
            ((s32)0);
            if (M2C_FIELD(self, f32 *, 0x17C) != lbl_13_rodata_6A0) {
block_33:
                fn_8015D214((s32) (self + 0x40));
                var_r24_3 = 0;
                var_r23_3 = self;
                do {
                    fn_8015EA1C(var_r23_3 + 0x120, var_r23_3 + 0xD0, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    var_r24_3 += 1;
                    var_r23_3 += 0xC;
                } while (var_r24_3 < 6);
                return;
            }
            goto block_36;
        }
block_36:
        fn_8003CE84((u32) &lbl_802B2900, (u32) self);
        fn_8003CFD0((u32) &lbl_802B2900, (u32) self);
    }
}
