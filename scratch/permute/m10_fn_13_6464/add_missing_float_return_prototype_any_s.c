#include "types.h"

extern void fn_13_7070();
extern void fn_13_7154();
__declspec(section ".data") extern M2C_UNK lbl_13_bss_450;
__declspec(section ".data") extern M2C_UNK lbl_13_data_140;
__declspec(section ".data") extern s32 lbl_13_rodata_4E0;
__declspec(section ".data") extern const f32 lbl_13_rodata_6A0;
__declspec(section ".data") extern const f32 lbl_13_rodata_6BC;
__declspec(section ".data") extern const f32 lbl_13_rodata_6E4;
__declspec(section ".data") extern const f32 lbl_13_rodata_70C;
__declspec(section ".data") extern const f32 lbl_13_rodata_718;
__declspec(section ".data") extern f32 lbl_13_rodata_71C;
__declspec(section ".data") extern f32 lbl_13_rodata_720;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

void fn_13_6464(u8 *arg0) {
    s32 sp24;
    s32 sp18;
    s32 sp1C;
    s32 sp20;
    s32 sp14;
    s32 sp10;
    M2C_UNK sp8;
    f32 temp_f0;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    s16 var_r29;
    s32 *var_r24;
    s32 temp_r0;
    s32 var_r23;
    s32 var_r24_2;
    s32 var_r24_3;
    u32 *var_r26;
    u32 *var_r5;
    u32 temp_r3;
    u32 temp_ret;
    u32 var_r23_2;
    u8 *var_r23_3;
    u8 *var_r27;
    u8 *var_r27_2;

    var_r26 = M2C_FIELD(arg0, u32 **, 0xC0);
    var_r24 = &lbl_13_rodata_4E0;
    if (var_r26 == NULL) {
        goto block_3;
    }
    if ((u32) *var_r26 != (u32) M2C_FIELD(arg0, u32 *, 0xC4)) {
        goto block_3;
    }
    goto block_4;
block_3:
    var_r26 = NULL;
block_4:
    var_r5 = M2C_FIELD(&lbl_13_bss_450, u32 **, 0);
    if (var_r5 == NULL) {
        goto block_7;
    }
    if ((u32) *var_r5 != (u32) M2C_FIELD(&lbl_13_bss_450, u32 *, 4)) {
        goto block_7;
    }
    goto block_8;
block_7:
    var_r5 = NULL;
block_8:
    if (var_r26 == NULL) {
        goto block_47;
    }
    if (var_r5 == NULL) {
        goto block_47;
    }
    M2C_FIELD(arg0, f32 *, 0x17C) = (f32) (M2C_FIELD(arg0, f32 *, 0x17C) - lbl_80385B08);
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(var_r26, f32 *, 0x80);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(var_r26, f32 *, 0x84);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(var_r26, f32 *, 0x88);
    M2C_FIELD(arg0, s32 *, 0x90) = (s32) M2C_FIELD(var_r26, s32 *, 0x90);
    M2C_FIELD(arg0, s32 *, 0x94) = (s32) M2C_FIELD(var_r26, s32 *, 0x94);
    M2C_FIELD(arg0, s32 *, 0x98) = (s32) M2C_FIELD(var_r26, s32 *, 0x98);
    if ((s8) M2C_FIELD(var_r26, u8 *, 0x223) == 0) {
        goto block_13;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x34) > 3) {
        goto block_13;
    }
    M2C_FIELD(arg0, f32 *, 0x17C) = (f32) lbl_13_rodata_6A0;
    M2C_FIELD(arg0, s32 *, 0x34) = 3;
block_13:
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x34);
    if (temp_r0 == 3) {
        goto block_39;
    }
    if (temp_r0 >= 3) {
        goto block_19;
    }
    if (temp_r0 == 1) {
        goto block_24;
    }
    if (temp_r0 >= 1) {
        goto block_37;
    }
    if (temp_r0 >= 0) {
        goto block_22;
    }
    goto block_47;
block_19:
    if (temp_r0 == 5) {
        goto block_42;
    }
    if (temp_r0 >= 5) {
        goto block_47;
    }
        goto loop_25;
block_22:
    M2C_FIELD(arg0, f32 *, 0x180) = (f32) (M2C_FIELD(arg0, f32 *, 0x180) - lbl_80385B08);
    if (M2C_FIELD(arg0, f32 *, 0x180) > lbl_13_rodata_6A0) {
        goto block_44;
    }
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
    goto block_44;
block_24:
    temp_f29 = lbl_13_rodata_718;
    temp_f30 = lbl_13_rodata_71C;
    var_r27 = arg0;
    temp_f31 = lbl_13_rodata_720;
    var_r23 = 0;
loop_25:
    temp_f28 = temp_f29 * fn_8015F068(*var_r24);
    temp_f0 = temp_f30 * fn_8015EFD0(*var_r24);
    M2C_FIELD(var_r27, f32 *, 0xD0) = temp_f28;
    var_r23 += 1;
    var_r24 += 4;
    M2C_FIELD(var_r27, f32 *, 0xD4) = temp_f0;
    M2C_FIELD(var_r27, f32 *, 0xD8) = temp_f31;
    var_r27 += 0xC;
    if (var_r23 < 6) {
    goto block_41;
    }
    var_r27_2 = arg0;
    var_r29 = 0;
loop_27:
    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x400);
    temp_r3 = temp_ret;
    if (temp_r3 == 0) {
        goto block_33;
    }
    fn_8002010C(temp_r3, 4U, (*( f32 *)(void *)&(temp_ret)));
    M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *)(&fn_13_7154);
    M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *)(&fn_13_7070);
    M2C_FIELD(temp_r3, s8 *, 0xAC) = 2;
    M2C_FIELD(temp_r3, s16 *, 0x168) = 0;
    M2C_FIELD(temp_r3, s16 *, 0x16A) = var_r29;
    M2C_FIELD(temp_r3, s16 *, 0xF6) = 0x7E;
    M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0xC000);
    M2C_FIELD(temp_r3, f32 *, 0x150) = (f32) M2C_FIELD(&lbl_13_data_140, f32 *, 0x50);
    M2C_FIELD(temp_r3, f32 *, 0x158) = (f32) M2C_FIELD(&lbl_13_data_140, f32 *, 0x54);
    fn_8001F4C0((void *) temp_r3, (s32) (u16) *((u8 *)&lbl_13_data_140 + 0x20 + ((M2C_FIELD(temp_r3, s16 *, 0x168) * 0xC) + 8)));
    M2C_FIELD(temp_r3, s16 *, 0xE4) = 0;
    M2C_FIELD(temp_r3, void **, 0x100) = arg0;
    if (arg0 == NULL) {
        goto block_30;
    }
    M2C_FIELD(temp_r3, s32 *, 0x104) = (s32) M2C_FIELD(arg0, s32 *, 0);
block_30:
    var_r23_2 = temp_r3;
    var_r24_2 = 0;
    M2C_FIELD(temp_r3, f32 *, 0x110) = (f32) M2C_FIELD(arg0, f32 *, 0x70);
    M2C_FIELD(temp_r3, f32 *, 0x114) = (f32) M2C_FIELD(arg0, f32 *, 0x74);
    M2C_FIELD(temp_r3, f32 *, 0x118) = (f32) M2C_FIELD(arg0, f32 *, 0x78);
loop_31:
    var_r24_2 += 1;
    M2C_FIELD(var_r23_2, s16 *, 0x178) = (s16) (fn_800203E4(0x14) + 0x1AE);
    var_r23_2 += 2;
    if (var_r24_2 < 3) {
        goto loop_31;
    }
    fn_800D335C((u32) &sp8, temp_r3 + 0x18C, temp_r3, 0x25CU, 0U, 0U, 0U, 1U, lbl_13_rodata_6BC);
    sp10 = M2C_FIELD(temp_r3, s32 *, 0x18C);
    sp14 = M2C_FIELD(temp_r3, s32 *, 0x190);
    fn_800D2EF8(&sp10, temp_r3 + 0x40);
    sp18 = M2C_FIELD(temp_r3, s32 *, 0x18C);
    sp1C = M2C_FIELD(temp_r3, s32 *, 0x190);
    fn_800D18C8((s32) &sp18, 0x1633);
    sp20 = M2C_FIELD(temp_r3, s32 *, 0x18C);
    sp24 = M2C_FIELD(temp_r3, s32 *, 0x190);
    fn_800D1780((u32) &sp20, 0xFFU, 0xFFU, 0xFFU, 0x80U, -1U);
block_33:
    M2C_FIELD(var_r27_2, u32 *, 0x184) = temp_r3;
    if (temp_r3 == 0) {
        goto block_35;
    }
    M2C_FIELD(var_r27_2, s32 *, 0x188) = (s32) M2C_FIELD(temp_r3, s32 *, 0);
block_35:
    var_r29 += 1;
    var_r27_2 += 8;
    if (var_r29 < 6) {
        goto loop_27;
    }
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
    M2C_FIELD(arg0, f32 *, 0x17C) = (f32) M2C_FIELD(&lbl_13_data_140, f32 *, 0x20);
block_37:
    if (!(M2C_FIELD(arg0, f32 *, 0x17C) <= lbl_13_rodata_6A0)) {
        goto block_44;
    }
    M2C_FIELD(arg0, s8 *, 0x168) = 2;
    M2C_FIELD(arg0, s8 *, 0x169) = 2;
    M2C_FIELD(arg0, s8 *, 0x16A) = 2;
    M2C_FIELD(arg0, s8 *, 0x16B) = 2;
    M2C_FIELD(arg0, s8 *, 0x16C) = 2;
    M2C_FIELD(arg0, s8 *, 0x16D) = 2;
    M2C_FIELD(arg0, f32 *, 0x17C) = (f32) (lbl_13_rodata_6BC + M2C_FIELD(((u8 *)&lbl_13_data_140 + 0x20), f32 *, 4));
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
    goto block_44;
block_39:
    M2C_FIELD(arg0, s8 *, 0x168) = 0;
    M2C_FIELD(arg0, s8 *, 0x169) = 0;
    M2C_FIELD(arg0, s8 *, 0x16A) = 0;
    M2C_FIELD(arg0, s8 *, 0x16B) = 0;
    M2C_FIELD(arg0, s8 *, 0x16C) = 0;
    M2C_FIELD(arg0, s8 *, 0x16D) = 0;
    if (M2C_FIELD(arg0, f32 *, 0x17C) > lbl_13_rodata_6A0) {
        goto block_44;
    }
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
block_41:
    M2C_FIELD(arg0, f32 *, 0xD0) = (f32) lbl_13_rodata_6A0;
    M2C_FIELD(arg0, f32 *, 0xD4) = (f32) lbl_13_rodata_6E4;
    M2C_FIELD(arg0, f32 *, 0xD8) = (f32) lbl_13_rodata_70C;
    M2C_FIELD(arg0, f32 *, 0xDC) = (f32) lbl_13_rodata_6A0;
    M2C_FIELD(arg0, f32 *, 0xE0) = (f32) lbl_13_rodata_6E4;
    M2C_FIELD(arg0, f32 *, 0xE4) = (f32) lbl_13_rodata_70C;
    M2C_FIELD(arg0, f32 *, 0xE8) = (f32) lbl_13_rodata_6A0;
    M2C_FIELD(arg0, f32 *, 0xEC) = (f32) lbl_13_rodata_6E4;
    M2C_FIELD(arg0, f32 *, 0xF0) = (f32) lbl_13_rodata_70C;
    M2C_FIELD(arg0, f32 *, 0xF4) = (f32) lbl_13_rodata_6A0;
    M2C_FIELD(arg0, f32 *, 0xF8) = (f32) lbl_13_rodata_6E4;
    M2C_FIELD(arg0, f32 *, 0xFC) = (f32) lbl_13_rodata_70C;
    M2C_FIELD(arg0, f32 *, 0x100) = (f32) lbl_13_rodata_6A0;
    M2C_FIELD(arg0, f32 *, 0x104) = (f32) lbl_13_rodata_6E4;
    M2C_FIELD(arg0, f32 *, 0x108) = (f32) lbl_13_rodata_70C;
    M2C_FIELD(arg0, f32 *, 0x10C) = (f32) lbl_13_rodata_6A0;
    M2C_FIELD(arg0, f32 *, 0x110) = (f32) lbl_13_rodata_6E4;
    M2C_FIELD(arg0, f32 *, 0x114) = (f32) lbl_13_rodata_70C;
    M2C_FIELD(arg0, f32 *, 0x17C) = (f32) lbl_13_rodata_6BC;
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
block_42:
    if (!(M2C_FIELD(arg0, f32 *, 0x17C) <= lbl_13_rodata_6A0)) {
        goto block_44;
    }
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
block_44:
    fn_8015D214((s32) (var_r26 + 0x40));
    fn_8015D25C(arg0 + 0x40);
    var_r24_3 = 0;
    var_r23_3 = arg0;
loop_45:
    fn_8015EA1C(var_r23_3 + 0x120, var_r23_3 + 0xD0);
    var_r24_3 += 1;
    var_r23_3 += 0xC;
    if (var_r24_3 < 6) {
        goto loop_45;
    }
    return;
block_47:
    fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
    return;
}
