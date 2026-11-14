#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8020A378;
__declspec(section ".data") extern M2C_UNK lbl_802A2B50;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern u8 lbl_802A2E54;
__declspec(section ".data") extern M2C_UNK lbl_802B25B0;
__declspec(section ".data") extern M2C_UNK lbl_802B27B0;
extern s32 lbl_80385AF4;
extern f32 lbl_80385AF8;
extern s32 lbl_80385B14;
extern f32 lbl_80385CE8;
extern f32 lbl_80385CEC;
extern M2C_UNK lbl_80385CF0;
extern M2C_UNK lbl_80385CF4;
extern f32 lbl_80385CF8;
extern f32 lbl_80385CFC;
extern M2C_UNK lbl_80385D04;
extern const M2C_UNK lbl_80387360;
extern const f32 lbl_8038736C;
extern const f32 lbl_80387370;
extern const f64 lbl_80387378;
extern const f32 lbl_80387380;
extern const f32 lbl_80387394;
extern const f32 lbl_80387398;
extern const f32 lbl_8038739C;
extern const f32 lbl_803873A0;
extern f32 lbl_803873A4;
extern f32 lbl_803873A8;
extern f32 lbl_803873AC;
extern const f32 lbl_803873B0;
extern const f32 lbl_803873B4;
extern f32 lbl_803873D0;
extern f32 lbl_803873D4;
extern f32 lbl_803873EC;

extern void *memcpy(...);
u32 fn_800355F8(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    u8 sp_frame[328] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(u8 *)(sp_frame - 0x10))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x10))
#define arg_sp40 (*(M2C_UNK *)(sp_frame + 0x20))
#define arg_sp50 (*(f32 *)(sp_frame + 0x30))
#define arg_sp54 (*(f32 *)(sp_frame + 0x34))
#define arg_sp58 (*(f32 *)(sp_frame + 0x38))
#define arg_sp5C (*(M2C_UNK *)(sp_frame + 0x3C))
#define arg_sp60 (*(M2C_UNK *)(sp_frame + 0x40))
#define arg_spAC (*(M2C_UNK *)(sp_frame + 0x8C))
#define arg_spB0 (*(M2C_UNK *)(sp_frame + 0x90))

    M2C_UNK *var_r0_2;
    M2C_UNK *var_r0_3;
    M2C_UNK *var_r26;
    M2C_UNK *var_r4_2;
    M2C_UNK *var_r4_4;
    f32 temp_f1;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f29_3;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f30_3;
    f32 temp_f5;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f2;
    f32 var_f3;
    f32 var_f4;
    f32 var_f6;
    s16 temp_r8;
    s16 temp_r8_2;
    s16 var_r0;
    s32 temp_r0_2;
    s32 temp_r0_5;
    s32 temp_r27;
    s32 var_r20;
    s32 var_r25;
    s32 var_r28;
    s32 var_r28_2;
    u32 *temp_r3_5;
    u32 temp_r0;
    u32 temp_r0_4;
    u32 temp_r24;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_6;
    u32 temp_r3_7;
    u32 temp_r4;
    u32 var_r3;
    u8 temp_r0_3;
    u8 temp_r4_2;
    u8 temp_r5;
    u8 temp_r9;
    u8 var_r4_3;
    u8 *temp_r3;
    u8 *temp_r3_4;
    u8 *temp_r3_8;
    u8 *temp_r5_2;
    u8 *var_r29;
    u8 *var_r4;

    f32 __m2c_bw1;
    var_r3 = arg0;
    temp_r27 = lbl_80385B14;
    temp_r24 = var_r3;
    if (temp_r27 < 0) {
        goto block_102;
    }
    if (temp_r27 < 4) {
        goto block_3;
    }
    return var_r3;
block_3:
    fn_80176FD8(&lbl_80385CF0, &lbl_80385CF4, &lbl_80385CF8, &lbl_80385CFC, NULL, NULL);
    temp_f2 = lbl_80385CF8 / lbl_803873D0;
    temp_f1 = lbl_80385CFC / lbl_803873D4;
    lbl_80385CE8 = temp_f2;
    lbl_80385CEC = temp_f1;
    lbl_80385CEC = temp_f1 * (temp_f2 / temp_f1);
    fn_8015D1C4();
    var_r29 = (u8 *)&lbl_802B27B0 + (temp_r27 * 0x50);
    var_r28 = 0;
loop_4:
    temp_r3 = M2C_FIELD(var_r29, void **, 0);
    if (temp_r3 == NULL) {
        goto block_48;
    }
    var_r4 = M2C_FIELD(temp_r3, void **, 0);
    if ((u32) var_r4 == (u32) M2C_FIELD(var_r29, u32 *, 4)) {
        goto block_7;
    }
    M2C_FIELD(var_r29, void **, 0) = NULL;
    M2C_FIELD(var_r29, u32 *, 4) = 0U;
    M2C_FIELD(var_r29, s16 *, 8) = (s16) (lbl_8038736C * -lbl_80385AF8);
    M2C_FIELD(var_r29, s16 *, 0xC) = 0;
    if (M2C_FIELD(var_r29, s16 *, 0xC)) M2C_FIELD(var_r29, s16 *, 0xA) = 0;
    M2C_FIELD(var_r29, u8 *, 0x12) = 0xFFU;
    M2C_FIELD(var_r29, s8 *, 0x13) = 0;
    goto block_48;
block_7:
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) != 1) {
        goto block_15;
    }
    if (!(M2C_FIELD(temp_r3, u8 *, 5) & 8)) {
        goto block_15;
    }
    temp_r5 = M2C_FIELD(temp_r3, u8 *, 0xE6);
    if (temp_r5 >= 4U) {
        goto block_15;
    }
    if (!(lbl_802A2E54 & 1)) {
        goto block_12;
    }
    var_r4 = (u8 *)&lbl_802A2B60 + (temp_r5 * 0x48);
    var_r0 = M2C_FIELD(var_r4, s16 *, 0x18);
    goto block_13;
block_12:
    var_r4 = (u8 *)&lbl_802A2B60 + (temp_r5 * 0x48);
    var_r0 = M2C_FIELD(var_r4, s16 *, 0x1C);
block_13:
    if (var_r0 > 0) {
        goto block_15;
    }
    M2C_FIELD(var_r29, void **, 0) = NULL;
    M2C_FIELD(var_r29, u32 *, 4) = 0U;
    M2C_FIELD(var_r29, s16 *, 8) = (s16) (lbl_8038736C * -lbl_80385AF8);
    M2C_FIELD(var_r29, s16 *, 0xC) = 0;
    M2C_FIELD(var_r29, s16 *, 0xA) = 0;
    M2C_FIELD(var_r29, u8 *, 0x12) = 0xFFU;
    M2C_FIELD(var_r29, s8 *, 0x13) = 0;
    goto block_48;
block_15:
    temp_r3_2 = fn_80025BE4((s32) temp_r3, (s32) var_r4, ((s32)0));
    if (temp_r3_2 == 0) {
        goto block_17;
    }
    var_r0_2 = (int *) (temp_r3_2 + 0x40);
    goto block_18;
block_17:
    var_r0_2 = NULL;
block_18:
    var_r4_2 = var_r0_2;
    if (var_r0_2 != NULL) {
        goto block_20;
    }
    var_r4_2 = &lbl_802A2B50;
block_20:
    fn_8002045C((s32) &arg_sp50, (s32) var_r4_2);
    if (arg_sp50 < lbl_80387370) {
        goto block_25;
    }
    ((s32)0);
    if (arg_sp50 == lbl_803873D0) {
        goto block_25;
    }
    if (arg_sp54 < lbl_80387370) {
        goto block_25;
    }
    ((s32)0);
    if (arg_sp54 == lbl_803873EC) {
        goto block_25;
    }
    if (!(arg_sp58 < lbl_80387370)) {
        goto block_26;
    }
block_25:
    M2C_FIELD(var_r29, void **, 0) = NULL;
    goto block_48;
block_26:
    M2C_FIELD(var_r29, s16 *, 0xA) = (s16) arg_sp50;
    M2C_FIELD(var_r29, s16 *, 0xC) = (s16) arg_sp54;
    temp_r8 = M2C_FIELD(var_r29, s16 *, 8);
    temp_f5 = lbl_80387398 * (f32) lbl_80385AF4;
    temp_r9 = M2C_FIELD(var_r29, u8 *, 0x12);
    var_f4 = lbl_80387380;
    if (!((f32) temp_r8 < (temp_f5 * lbl_8038739C))) {
        goto block_28;
    }
    var_f4 = (lbl_80387394 * (f32) temp_r8) / temp_f5;
block_28:
    M2C_STRUCT_COPY((s32) &arg_spAC + 4, (s32) (&lbl_8020A378 - 4) + 4, 0x50);
    if ((s32) temp_r9 >= 4) {
        goto block_37;
    }
    temp_r3_3 = (u32) temp_r8 >> 0x1FU;
    temp_r0 = (temp_r8 << 0x1D) - temp_r3_3;
    temp_r0_2 = ((temp_r0 << 3) | (temp_r0 >> 0x1DU)) + temp_r3_3;
    if (temp_r0_2 >= 4) {
        goto block_32;
    }
    if (temp_r0_2 >= 2) {
        goto block_35;
    }
    goto block_34;
block_32:
    if (temp_r0_2 >= 8) {
        goto block_34;
    }
    if (temp_r0_2 >= 6) {
        goto block_36;
    }
block_34:
    temp_r3_4 = (unsigned char *) (&arg_spB0 + (temp_r9 * 0x10));
    M2C_FIELD(temp_r24, f32 *, 0x70) = (f32) M2C_FIELD(temp_r3_4, f32 *, 0);
    M2C_FIELD(temp_r24, f32 *, 0x74) = (f32) M2C_FIELD(temp_r3_4, f32 *, 4);
    M2C_FIELD(temp_r24, f32 *, 0x78) = (f32) M2C_FIELD(temp_r3_4, f32 *, 8);
    M2C_FIELD(temp_r24, f32 *, 0x7C) = (f32) M2C_FIELD(temp_r3_4, f32 *, 0xC);
    goto block_41;
block_35:
    M2C_FIELD(temp_r24, f32 *, 0x70) = (f32) lbl_80387380;
    M2C_FIELD(temp_r24, f32 *, 0x74) = (f32) lbl_80387380;
    M2C_FIELD(temp_r24, f32 *, 0x78) = (f32) lbl_80387380;
    M2C_FIELD(temp_r24, f32 *, 0x7C) = (f32) lbl_80387380;
    goto block_41;
block_36:
    M2C_FIELD(temp_r24, f32 *, 0x70) = (f32) lbl_80387370;
    M2C_FIELD(temp_r24, f32 *, 0x74) = (f32) lbl_80387370;
    M2C_FIELD(temp_r24, f32 *, 0x78) = (f32) lbl_80387370;
    M2C_FIELD(temp_r24, f32 *, 0x7C) = (f32) lbl_80387380;
    goto block_41;
block_37:
    if (!(temp_r8 & 1)) {
        goto block_39;
    }
    var_f0 = lbl_803873A0;
    goto block_40;
block_39:
    var_f0 = lbl_803873A4;
block_40:
    M2C_FIELD(temp_r24, f32 *, 0x74) = var_f0;
block_41:
    temp_f29 = (lbl_80387380 - var_f4) * lbl_803873B4;
    var_r25 = 0;
    M2C_FIELD(temp_r24, f32 *, 0x7C) = (f32) ((var_f4 * lbl_803873AC) + lbl_803873A8);
    M2C_FIELD(temp_r24, s32 *, 0x68) = (s32) (lbl_803873B0 * var_f4);
    temp_f2_2 = M2C_FIELD(temp_r24, f32 *, 0x5C);
    temp_f30 = -((temp_f2_2 * lbl_80385CEC) + temp_f29);
    temp_f29_2 = (temp_f2_2 * lbl_80385CE8) + temp_f29;
loop_42:
    M2C_FIELD(temp_r24, f32 *, 0x40) = (f32) ((temp_f29_2 * fn_8015F068(M2C_FIELD(temp_r24, s32 *, 0x68))) + (f32) (s16) arg_sp50);
    M2C_FIELD(temp_r24, f32 *, 0x44) = (f32) ((temp_f30 * fn_8015EFD0(M2C_FIELD(temp_r24, s32 *, 0x68))) + (f32) (s16) arg_sp54);
    fn_8016F89C(temp_r24 + 0x40);
    var_r25 += 1;
    M2C_FIELD(temp_r24, s32 *, 0x68) = (s32) (M2C_FIELD(temp_r24, s32 *, 0x68) + 0x4000);
    if (var_r25 < 4) {
        goto loop_42;
    }
    if ((s16) M2C_FIELD(var_r29, s16 *, 8) != (s16) (lbl_80387398 * (f32) lbl_80385AF4 * lbl_8038739C)) {
        goto block_48;
    }
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) != 1) {
        goto block_46;
    }
    fn_80091A44((u32) temp_r27, 0xA1U, 0U, 0U, 0U, lbl_80387380, lbl_80387370, lbl_80387398, ((s32)0));
    goto block_48;
block_46:
    if (fn_8001DA20((u32) temp_r27, (u32) &arg_sp40) == 0) {
        goto block_48;
    }
    fn_8009145C(0xA1U, (u32) &arg_sp40, 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_80387380, lbl_80387370);
block_48:
    var_r28 += 1;
    var_r29 += 0x14;
    if (var_r28 < 4) {
        goto loop_4;
    }
    var_r28_2 = 0;
    arg_sp10 = 0U;
    var_r3 = (u32) &lbl_802A2B60;
    arg_sp10 = 0U;
    var_r26 = &lbl_802B25B0;
    arg_sp10 = 0;
    arg_sp10 = 0U;
loop_50:
    if ((u32 *) M2C_FIELD(var_r26, u32 **, 0) == NULL) {
        goto block_101;
    }
    var_r4_3 = M2C_FIELD(var_r26, u8 *, 0x10);
    if (temp_r27 == (s32) var_r4_3) {
        goto block_53;
    }
    if (temp_r27 != (s32) M2C_FIELD(var_r26, u8 *, 0x11)) {
        goto block_101;
    }
block_53:
    if (temp_r27 != (s32) var_r4_3) {
        goto block_55;
    }
    var_r4_3 = M2C_FIELD(var_r26, u8 *, 0x11);
block_55:
    if ((s16) M2C_FIELD(var_r26, s16 *, 0x12) != (s16) (lbl_80387398 * (f32) lbl_80385AF4 * lbl_8038739C)) {
        goto block_61;
    }
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) != 1) {
        goto block_58;
    }
    fn_80091A44((u32) temp_r27, 0xA1U, 0U, 0U, 0U, lbl_80387380, lbl_80387370, lbl_80387398, ((s32)0));
    goto block_61;
block_58:
    if ((u8) M2C_FIELD((u32) &lbl_802A2B60, u8 *, 0x13F) == 2) {
        goto block_61;
    }
    if (fn_8001DA20((u32) temp_r27, (u32) &arg_sp30) == 0) {
        goto block_61;
    }
    fn_8009145C(0xA1U, (u32) &arg_sp30, 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_80387380, lbl_80387370);
block_61:
    if ((u8) (&arg_sp10)[var_r4_3] == 0) {
        goto block_63;
    }
    var_r3 = 0x43300000;
    ((s32)0);
    if ((f32) M2C_FIELD(var_r26, s16 *, 0x12) == ((lbl_80387398 * (f32) lbl_80385AF4 * lbl_8038739C) + lbl_80387380)) {
        goto block_101;
    }
block_63:
    temp_r3_5 = M2C_FIELD(var_r26, u32 **, 0);
    temp_r4 = *temp_r3_5;
    if (temp_r4 == (u32) M2C_FIELD(var_r26, u32 *, 8)) {
        goto block_65;
    }
    M2C_FIELD(var_r26, s32 *, 4) = 0;
    M2C_FIELD(var_r26, u32 **, 0) = NULL;
    M2C_FIELD(var_r26, s32 *, 0xC) = 0;
    M2C_FIELD(var_r26, u32 *, 8) = 0U;
    var_r3 = (u32) (s32) (lbl_8038736C * -lbl_80385AF8);
    M2C_FIELD(var_r26, s16 *, 0x12) = (s16) var_r3;
    M2C_FIELD(var_r26, s16 *, 0x16) = 0;
    M2C_FIELD(var_r26, s16 *, 0x14) = 0;
    M2C_FIELD(var_r26, u8 *, 0x10) = 6U;
    M2C_FIELD(var_r26, u8 *, 0x11) = 6U;
    M2C_FIELD(var_r26, s8 *, 0x1C) = 0;
    goto block_101;
block_65:
    temp_r3_6 = fn_80025BE4((s32) temp_r3_5, (s32) temp_r4, ((s32)0));
    if (temp_r3_6 == 0) {
        goto block_67;
    }
    var_r0_3 = (int *) (temp_r3_6 + 0x40);
    goto block_68;
block_67:
    var_r0_3 = NULL;
block_68:
    var_r4_4 = var_r0_3;
    if (var_r0_3 != NULL) {
        goto block_70;
    }
    var_r4_4 = &lbl_802A2B50;
block_70:
    var_r3 = fn_8002045C((s32) &arg_sp20, (s32) var_r4_4);
    var_f2 = arg_sp20;
    if (var_f2 < lbl_80387370) {
        goto block_101;
    }
    ((s32)0);
    if (var_f2 == lbl_803873D0) {
        goto block_101;
    }
    var_f3 = arg_sp24;
    if (var_f3 < lbl_80387370) {
        goto block_101;
    }
    ((s32)0);
    if (var_f3 == lbl_803873EC) {
        goto block_101;
    }
    if (arg_sp28 < lbl_80387370) {
        goto block_101;
    }
    M2C_FIELD(var_r26, s16 *, 0x14) = (s16) var_f2;
    M2C_FIELD(var_r26, s16 *, 0x16) = (s16) var_f3;
    temp_r4_2 = M2C_FIELD(var_r26, u8 *, 0x10);
    if ((u8) *((u8 *)&lbl_80385D04 + temp_r4_2) == 0) {
        goto block_79;
    }
    temp_r0_3 = M2C_FIELD(var_r26, u8 *, 0x11);
    if (temp_r4_2 == temp_r0_3) {
        goto block_78;
    }
    if (temp_r27 == (s32) temp_r0_3) {
        goto block_79;
    }
block_78:
    temp_r5_2 = (u8 *)&lbl_80387360 + (var_r4_3 * 2);
    var_f3 = (f32) lbl_80387378;
    var_f2 = arg_sp20 + (f32) (s8) M2C_FIELD(temp_r5_2, u8 *, 0);
    arg_sp20 = var_f2;
    arg_sp24 += (f32) (s8) M2C_FIELD(temp_r5_2, u8 *, 1);
block_79:
    if ((u8) M2C_FIELD((u32) &lbl_802A2B60, u8 *, 0x13F) != 2) {
        goto block_83;
    }
    if ((u8) M2C_FIELD(var_r26, u8 *, 0x10) != 0) {
        goto block_83;
    }
    if ((u8) M2C_FIELD(var_r26, u8 *, 0x11) != 0) {
        goto block_83;
    }
    __m2c_bw1 = ((s32) arg_sp20);
    fn_80036DFC((*( f32 *)(void *)&__m2c_bw1), var_f2, var_f3);
    goto block_100;
block_83:
    temp_r8_2 = M2C_FIELD(var_r26, s16 *, 0x12);
    temp_f2_3 = lbl_80387398 * (f32) lbl_80385AF4;
    var_f6 = lbl_80387380;
    if (!((f32) temp_r8_2 < (temp_f2_3 * lbl_8038739C))) {
        goto block_85;
    }
    var_f6 = (lbl_80387394 * (f32) temp_r8_2) / temp_f2_3;
block_85:
    M2C_STRUCT_COPY((s32) &arg_sp5C + 4, (s32) (&lbl_8020A378 - 4) + 4, 0x50);
    if ((s32) var_r4_3 >= 4) {
        goto block_94;
    }
    temp_r3_7 = (u32) temp_r8_2 >> 0x1FU;
    temp_r0_4 = (temp_r8_2 << 0x1D) - temp_r3_7;
    temp_r0_5 = ((temp_r0_4 << 3) | (temp_r0_4 >> 0x1DU)) + temp_r3_7;
    if (temp_r0_5 >= 4) {
        goto block_89;
    }
    if (temp_r0_5 >= 2) {
        goto block_92;
    }
    goto block_91;
block_89:
    if (temp_r0_5 >= 8) {
        goto block_91;
    }
    if (temp_r0_5 >= 6) {
        goto block_93;
    }
block_91:
    temp_r3_8 = (unsigned char *) (&arg_sp60 + (var_r4_3 * 0x10));
    M2C_FIELD(temp_r24, f32 *, 0x70) = (f32) M2C_FIELD(temp_r3_8, f32 *, 0);
    M2C_FIELD(temp_r24, f32 *, 0x74) = (f32) M2C_FIELD(temp_r3_8, f32 *, 4);
    M2C_FIELD(temp_r24, f32 *, 0x78) = (f32) M2C_FIELD(temp_r3_8, f32 *, 8);
    M2C_FIELD(temp_r24, f32 *, 0x7C) = (f32) M2C_FIELD(temp_r3_8, f32 *, 0xC);
    goto block_98;
block_92:
    M2C_FIELD(temp_r24, f32 *, 0x70) = (f32) lbl_80387380;
    M2C_FIELD(temp_r24, f32 *, 0x74) = (f32) lbl_80387380;
    M2C_FIELD(temp_r24, f32 *, 0x78) = (f32) lbl_80387380;
    M2C_FIELD(temp_r24, f32 *, 0x7C) = (f32) lbl_80387380;
    goto block_98;
block_93:
    M2C_FIELD(temp_r24, f32 *, 0x70) = (f32) lbl_80387370;
    M2C_FIELD(temp_r24, f32 *, 0x74) = (f32) lbl_80387370;
    M2C_FIELD(temp_r24, f32 *, 0x78) = (f32) lbl_80387370;
    M2C_FIELD(temp_r24, f32 *, 0x7C) = (f32) lbl_80387380;
    goto block_98;
block_94:
    if (!(temp_r8_2 & 1)) {
        goto block_96;
    }
    var_f0_2 = lbl_803873A0;
    goto block_97;
block_96:
    var_f0_2 = lbl_803873A4;
block_97:
    M2C_FIELD(temp_r24, f32 *, 0x74) = var_f0_2;
block_98:
    temp_f30_2 = (lbl_80387380 - var_f6) * lbl_803873B4;
    var_r20 = 0;
    M2C_FIELD(temp_r24, f32 *, 0x7C) = (f32) ((var_f6 * lbl_803873AC) + lbl_803873A8);
    M2C_FIELD(temp_r24, s32 *, 0x68) = (s32) (lbl_803873B0 * var_f6);
    temp_f2_4 = M2C_FIELD(temp_r24, f32 *, 0x5C);
    temp_f29_3 = -((temp_f2_4 * lbl_80385CEC) + temp_f30_2);
    temp_f30_3 = (temp_f2_4 * lbl_80385CE8) + temp_f30_2;
loop_99:
    M2C_FIELD(temp_r24, f32 *, 0x40) = (f32) ((temp_f30_3 * fn_8015F068(M2C_FIELD(temp_r24, s32 *, 0x68))) + (f32) (s16) arg_sp20);
    M2C_FIELD(temp_r24, f32 *, 0x44) = (f32) ((temp_f29_3 * fn_8015EFD0(M2C_FIELD(temp_r24, s32 *, 0x68))) + (f32) (s16) arg_sp24);
    fn_8016F89C(temp_r24 + 0x40);
    var_r20 += 1;
    M2C_FIELD(temp_r24, s32 *, 0x68) = (s32) (M2C_FIELD(temp_r24, s32 *, 0x68) + 0x4000);
    if (var_r20 < 4) {
        goto loop_99;
    }
block_100:
    var_r3 = (u32) (&arg_sp10)[var_r4_3];
    (&arg_sp10)[var_r4_3] = var_r3 + 1;
block_101:
    var_r28_2 += 1;
    var_r26 += 0x20;
    if (var_r28_2 < 0x10) {
        goto loop_50;
    }
block_102:
    return var_r3;
}
