#pragma global_optimizer off
#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern void fn_13_7070();
extern void fn_13_7154();
__declspec(section ".data") extern M2C_UNK lbl_13_data_140;
__declspec(section ".data") extern f32 lbl_13_rodata_6A0;
__declspec(section ".data") extern f32 lbl_13_rodata_6A4;
__declspec(section ".data") extern f32 lbl_13_rodata_6BC;
__declspec(section ".data") extern f32 lbl_13_rodata_70C;
__declspec(section ".data") extern f32 lbl_13_rodata_730;
__declspec(section ".data") extern f32 lbl_13_rodata_740;
__declspec(section ".data") extern f32 lbl_13_rodata_744;
extern M2C_UNK lbl_802A2B50;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

extern f32 fn_8015EFD0();
extern f32 fn_8015F068();

typedef struct {
    u64 top;
    s32 w08;
    s32 w0C;
    s32 w10;
    s32 w14;
    s32 w18;
    s32 w1C;
    u8  b20[12];
    u8  b2C[3];
    u8  pad[5];
} Frame;

typedef struct {
    u8 pad000[0x168];
    u8 unk168[6];
    u8 unk16E[6];
    u8 pad174[0xB0];
} SelfBytes;

#define SELF ((SelfBytes *)arg0)
void fn_13_7EA0(u8 *arg0) {
    Frame fr;
    u8 *var_r5;
    u8 *var_r6;
    f32 temp_f2;
    f32 temp_f31;
    f32 var_f0;
    f32 var_limit;
    f32 var_f30;
    s32 var_r29;
    s32 temp_r0;
    s32 temp_r5;
    s32 temp_r27;
    s32 temp_r29;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r4;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_r23_2;
    s32 var_r24;
    s32 var_r24_2;
    s32 var_r24_3;
    s32 var_r27_2;
    s32 var_r3;
    s32 var_r3_2;
    s32 var_r3_3;
    s32 var_r8;
    u32 *var_r26;
    u32 *var_r7;
    u32 *var_r7_2;
    u32 *var_data;
    u32 temp_r3;
    u32 var_r23;
    u8 temp_r0_2;
    u8 *var_r23_3;
    u8 *var_r23_4;
    u8 *var_r27;
    u8 *var_r4;

    var_data = (u32 *)&lbl_13_data_140;
    var_r7_2 = (u32 *)&lbl_13_data_140;
    var_r26 = M2C_FIELD(arg0, u32 **, 0xC0);
    if ((u32) var_r26 == 0) {
        goto block_3;
    }
    if ( *var_r26 ==  M2C_FIELD(arg0, u32 *, 0xC4)) {
        goto block_4;
    } else {
block_3: ;
        var_r26 = NULL;
    }
block_4:
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x180);
    var_limit = lbl_13_rodata_6A0;
    if (!(temp_f2 > var_limit)) {
        goto block_18;
    }
    M2C_FIELD(arg0, f32 *, 0x180) = (f32) (temp_f2 - lbl_80385B08);
    if (!(M2C_FIELD(arg0, f32 *, 0x180) <= var_limit)) {
        goto block_79;
    }
  var_r29 = 0;
     var_r27 = arg0;
loop_7:
     temp_r3 = (u32) fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x400);
    if (temp_r3 == 0) {
        goto block_13;
    }
    fn_8002010C(temp_r3, 4U, 0xBFU);
    M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_13_7154);
    M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *) (&fn_13_7070);
    M2C_FIELD(temp_r3, s8 *, 0xAC) = 2;
    M2C_FIELD(temp_r3, s16 *, 0x168) = 1;
    M2C_FIELD(temp_r3, s16 *, 0x16A) = var_r29;
    M2C_FIELD(temp_r3, s16 *, 0xF6) = 0x7E;
    M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0xC000);
    M2C_FIELD(temp_r3, f32 *, 0x150) = (f32) M2C_FIELD(var_data, f32 *, 0x50);
    M2C_FIELD(temp_r3, f32 *, 0x158) = (f32) M2C_FIELD(var_data, f32 *, 0x54);
    temp_r5 = M2C_FIELD(temp_r3, s16 *, 0x168) * 0xC;
    temp_r5 = temp_r5 + 8;
    fn_8001F4C0((void *) temp_r3, (u32)(u16)*(s16 *)((u8 *)var_data + 0x20 + temp_r5));
    M2C_FIELD(temp_r3, s16 *, 0xE4) = 0;
    M2C_FIELD(temp_r3, void **, 0x100) = arg0;
    if ((u32) arg0 == 0) {
        goto block_10;
    }
    M2C_FIELD(temp_r3, s32 *, 0x104) = (s32) M2C_FIELD(arg0, s32 *, 0);
block_10:
    var_r23 = temp_r3;
    var_r24 = 0;
    M2C_FIELD(temp_r3, f32 *, 0x110) = (f32) M2C_FIELD(arg0, f32 *, 0x70);
    M2C_FIELD(temp_r3, f32 *, 0x114) = (f32) M2C_FIELD(arg0, f32 *, 0x74);
    M2C_FIELD(temp_r3, f32 *, 0x118) = (f32) M2C_FIELD(arg0, f32 *, 0x78);
loop_11:
    var_r24 += 1;
    M2C_FIELD(var_r23, s16 *, 0x178) = (s16) (fn_800203E4(0x14) + 0x1AE);
    var_r23 += 2;
    if (var_r24 < 3) {
        goto loop_11;
    }
    fn_800D335C( &fr.top, temp_r3 + 0x18C, temp_r3, 0x25CU, 0U, 0U, 0U, 1U, lbl_13_rodata_6BC);
    fr.w08 = M2C_FIELD(temp_r3, s32 *, 0x18C);
    fr.w0C = M2C_FIELD(temp_r3, s32 *, 0x190);
    fn_800D2EF8(&fr.w08, temp_r3 + 0x40);
    fr.w10 = M2C_FIELD(temp_r3, s32 *, 0x18C);
    fr.w14 = M2C_FIELD(temp_r3, s32 *, 0x190);
    fn_800D18C8((s32) &fr.w10, 0x1633, 0);
    fr.w18 = M2C_FIELD(temp_r3, s32 *, 0x18C);
    fr.w1C = M2C_FIELD(temp_r3, s32 *, 0x190);
    fn_800D1780( &fr.w18, 0xFFU, 0xFFU, 0xFFU, 0x80U, -1U);
block_13:
    M2C_FIELD(var_r27, u32 *, 0x184) = temp_r3;
    if (temp_r3 == 0) {
        goto block_15;
    }
    M2C_FIELD(var_r27, s32 *, 0x188) = (s32) M2C_FIELD(temp_r3, s32 *, 0);
block_15:
    var_r29 += 1;
    var_r27 += 8;
    if (var_r29 < 6) {
        goto loop_7;
    }
    M2C_FIELD(arg0, s16 *, 0x178) = 2;
block_18:
    if ((u32) var_r26 == 0) {
        goto block_20;
    }
    if ((u16) M2C_FIELD(arg0, u16 *, 8) != 0) {
        goto block_21;
    }
block_20:
    fn_8003CE84( &lbl_802B2900,  arg0);
    fn_8003CFD0( &lbl_802B2900,  arg0);
    return;
block_21:
    M2C_FIELD(arg0, f32 *, 0x17C) = (f32) (M2C_FIELD(arg0, f32 *, 0x17C) - lbl_80385B08);
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x34);
    if (temp_r0 == 1) {
        goto block_74;
    }
    if (temp_r0 >= 1) {
        goto block_75;
    }
    if (temp_r0 >= 0) {
        goto block_26;
    }
    goto block_75;
block_26:
    if (!(M2C_FIELD(arg0, f32 *, 0x17C) <= lbl_13_rodata_6A0)) {
        goto block_72;
    }
    var_r4 = arg0;
    var_r5 = fr.b2C;
    var_r6 = fr.b20;
    var_r27_2 = 0;
    var_r8 = 0;
    for (var_ctr = 3; var_ctr != 0; var_ctr--) {
    var_r7 = M2C_FIELD(var_r4, u32 **, 0x184);
    if ((u32) var_r7 == 0) {
        goto block_31;
    }
    if ( *var_r7 !=  M2C_FIELD(var_r4, u32 *, 0x188)) {
        goto block_31;
    }
    goto block_32;
block_31:
    var_r7 = NULL;
block_32:
    *var_r5 = 0;
    *var_r6 = 0;
    if ((u32) var_r7 == 0) {
        goto block_35;
    }
    *var_r6 = 1;
    if ((s32) M2C_FIELD(var_r7, u8 *, 0x19D) != 1) {
        goto block_35;
    }
    *var_r5 = 1;
    var_r27_2 += 1;
    SELF->unk168[var_r8] = 1;
block_35:
    var_r7_2 = M2C_FIELD(var_r4, u32 **, 0x18C);
    if ((u32) var_r7_2 == 0) {
        goto block_38;
    }
    if ( *var_r7_2 !=  M2C_FIELD(var_r4, u32 *, 0x190)) {
        goto block_38;
    }
    goto block_39;
block_38:
    var_r7_2 = NULL;
block_39:
    M2C_FIELD(var_r5, s8 *, 1) = 0;
    M2C_FIELD(var_r6, s8 *, 1) = 0;
    if ((u32) var_r7_2 == 0) {
        goto block_42;
    }
    M2C_FIELD(var_r6, s8 *, 1) = 1;
    if ((s32) M2C_FIELD(var_r7_2, u8 *, 0x19D) != 1) {
        goto block_42;
    }
    M2C_FIELD(var_r5, s8 *, 1) = 1;
    var_r27_2 += 1;
    SELF->unk168[var_r8 + 1] = 1;
block_42:
    var_r4 += 0x10;
    var_r5 += 2;
    var_r6 += 2;
    var_r8 += 2;
    }
    var_r23_2 = 0;
loop_44:
    temp_r29 = fn_800203E4(8);
    temp_r3_2 = fn_800203E4(8);
    if ((s8) fr.b2C[temp_r29] != 0) {
        goto block_47;
    }
    if ((s8) fr.b2C[temp_r3_2] != 0) {
        goto block_47;
    }
    temp_r4 = temp_r29 + 0x16E;
    temp_r3_3 = temp_r3_2 + 0x16E;
    SELF->unk16E[temp_r29] = SELF->unk16E[temp_r3_2];
    SELF->unk16E[temp_r3_2] = (s8) SELF->unk16E[temp_r29];
block_47:
    var_r23_2 += 1;
    if (var_r23_2 < 0x14) {
        goto loop_44;
    }
    if (var_r27_2 > 0) {
        goto block_66;
    }
    if (M2C_FIELD(arg0, s16 *, 0x1B6) <= 0) {
        goto block_66;
    }
    M2C_FIELD(arg0, s16 *, 0x178) = (s16) (M2C_FIELD(arg0, s16 *, 0x178) - 1);
    if (M2C_FIELD(arg0, s16 *, 0x178) > 0) {
        goto block_66;
    }
    var_r3 = fn_800203E4(5);
    for (var_ctr_2 = 2; var_ctr_2 != 0; var_ctr_2--) {
    if ((s8) fr.b20[var_r3] == 0) {
        goto block_54;
    }
    var_r27_2 += 1;
    SELF->unk168[var_r3] = 2;
    if (var_r27_2 >= (s16) M2C_FIELD(arg0, s16 *, 0x1B6)) {
        goto block_65;
    }
block_54:
    var_r3_2 = var_r3 + 1;
    if (var_r3_2 < 6) {
        goto block_56;
    }
    var_r3_2 = 0;
block_56:
    if ((s8) fr.b20[var_r3_2] == 0) {
        goto block_58;
    }
    var_r27_2 += 1;
    SELF->unk168[var_r3_2] = 2;
    if (var_r27_2 >= (s16) M2C_FIELD(arg0, s16 *, 0x1B6)) {
        goto block_65;
    }
block_58:
    var_r3_3 = var_r3_2 + 1;
    if (var_r3_3 < 6) {
        goto block_60;
    }
    var_r3_3 = 0;
block_60:
    if ((s8) fr.b20[var_r3_3] == 0) {
        goto block_62;
    }
    var_r27_2 += 1;
    SELF->unk168[var_r3_3] = 2;
    if (var_r27_2 >= (s16) M2C_FIELD(arg0, s16 *, 0x1B6)) {
        goto block_65;
    }
block_62:
    var_r3 = var_r3_3 + 1;
    if (var_r3 < 6) {
        goto block_64;
    }
    var_r3 = 0;
block_64: ;
    }
block_65:
    M2C_FIELD(arg0, s16 *, 0x178) = 1;
block_66:
    var_r23_3 = arg0;
    temp_f31 = lbl_13_rodata_70C;
    var_r24_2 = 0;
loop_67:
    temp_r0_2 = SELF->unk16E[var_r24_2];
    if ((s8) temp_r0_2 != 8) {
        goto block_69;
    }
    var_f30 = lbl_13_rodata_6A0;
    var_f0 = var_f30;
    goto block_70;
block_69:
    temp_r27 = (s8) temp_r0_2 << 0xD;
    var_f30 = lbl_13_rodata_740 * fn_8015EFD0(temp_r27);
    var_f0 = lbl_13_rodata_744 * fn_8015F068(temp_r27);
block_70:
    M2C_FIELD(var_r23_3, f32 *, 0xD0) = var_f30;
    var_r24_2 += 1;
    M2C_FIELD(var_r23_3, f32 *, 0xD4) = var_f0;
    M2C_FIELD(var_r23_3, f32 *, 0xD8) = temp_f31;
    var_r23_3 += 0xC;
    if (var_r24_2 < 6) {
        goto loop_67;
    }
    M2C_FIELD(arg0, f32 *, 0x17C) = (f32) ((lbl_13_rodata_730 * (f32) fn_800203E4(0x32)) + lbl_13_rodata_6A4);
block_72:
    if ((s8) M2C_FIELD(var_r26, u8 *, 0x223) == 0) {
        goto block_77;
    }
    M2C_FIELD(arg0, s32 *, 0x34) = 1;
    goto block_77;
block_74:
    M2C_FIELD(arg0, f32 *, 0x17C) = (f32) lbl_13_rodata_6BC;
    M2C_FIELD(arg0, s8 *, 0x168) = 1;
    M2C_FIELD(arg0, f32 *, 0xD0) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0xD4) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0xD8) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
    M2C_FIELD(arg0, s8 *, 0x169) = 1;
    M2C_FIELD(arg0, f32 *, 0xDC) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0xE0) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0xE4) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
    M2C_FIELD(arg0, s8 *, 0x16A) = 1;
    M2C_FIELD(arg0, f32 *, 0xE8) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0xEC) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0xF0) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
    M2C_FIELD(arg0, s8 *, 0x16B) = 1;
    M2C_FIELD(arg0, f32 *, 0xF4) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0xF8) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0xFC) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
    M2C_FIELD(arg0, s8 *, 0x16C) = 1;
    M2C_FIELD(arg0, f32 *, 0x100) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x104) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x108) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
    M2C_FIELD(arg0, s8 *, 0x16D) = 1;
    M2C_FIELD(arg0, f32 *, 0x10C) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x110) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x114) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
block_75:
    if (!(M2C_FIELD(arg0, f32 *, 0x17C) <= lbl_13_rodata_6A0)) {
        goto block_77;
    }
    fn_8003CE84( &lbl_802B2900,  arg0);
    fn_8003CFD0( &lbl_802B2900,  arg0);
    return;
block_77:
    fn_8015D214((s32) (arg0 + 0x40));
    var_r24_3 = 0;
    var_r23_4 = arg0;
loop_78:
    fn_8015EA1C(var_r23_4 + 0x120, var_r23_4 + 0xD0, ((s32)0), ((s32)0), ((s32)0));
    var_r24_3 += 1;
    var_r23_4 += 0xC;
    if (var_r24_3 < 6) {
        goto loop_78;
    }
block_79:
    return;
}
