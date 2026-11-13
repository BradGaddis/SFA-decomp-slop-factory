#include "types.h"

u32 **fn_80024BF4(s32 *, u32);                      /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2D0C;
__declspec(section ".data") extern M2C_UNK lbl_802A2E54;
extern f32 lbl_80385CE8;
extern f32 lbl_80385CEC;
extern const f32 lbl_8038736C;
extern const f32 lbl_80387370;
extern const f64 lbl_80387378;
extern const f32 lbl_80387380;
extern f32 lbl_803873E8;

u32 fn_8003488C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    u8 *sp;
    u8 sp_frame[256] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s32 *)(sp_frame - 0x10))
#define arg_sp14 (*(M2C_UNK *)(sp_frame - 0xC))
#define arg_sp20 (*(M2C_UNK *)(sp_frame + 0x0))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x10))
#define arg_sp40 (*(M2C_UNK *)(sp_frame + 0x20))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp50 (*(f32 *)(sp_frame + 0x30))
#define arg_sp54 (*(f32 *)(sp_frame + 0x34))
#define arg_sp58 (*(f32 *)(sp_frame + 0x38))
#define arg_sp60 (*(f32 *)(sp_frame + 0x40))
#define arg_sp64 (*(f32 *)(sp_frame + 0x44))
#define arg_sp68 (*(f32 *)(sp_frame + 0x48))
#define arg_sp70 (*(f32 *)(sp_frame + 0x50))
#define arg_sp74 (*(f32 *)(sp_frame + 0x54))
#define arg_sp78 (*(f32 *)(sp_frame + 0x58))
#define arg_sp80 (*(M2C_UNK *)(sp_frame + 0x60))
#define arg_spB0 (*(u32 *)(sp_frame + 0x90))

    f32 *temp_r30;
    f32 temp_f1;
    f32 var_f31;
    s16 temp_r0;
    s16 temp_r19;
    s16 temp_r7_2;
    s16 var_r7;
    s16 var_r7_2;
    s16 var_r7_3;
    s16 var_r7_4;
    s32 temp_r11;
    s32 temp_r31;
    u16 temp_r3_2;
    u16 var_r6;
    u32 **temp_r3;
    u32 **var_r16;
    u32 *temp_r17;
    u32 *temp_r3_4;
    u32 *temp_r3_5;
    u32 temp_r22;
    u32 temp_ret;
    u32 var_r0;
    u32 var_r18;
    u32 var_r4;
    u8 temp_r7;
    u8 *temp_r29;
    u8 *temp_r3_3;
    u8 *temp_r8;
    u8 *temp_r8_2;
    u8 *temp_r8_3;
    u8 *temp_r9;
    u8 *temp_r9_2;

    f32 __m2c_bw1;
    f32 __m2c_bw2;
    var_r4 = arg1;
    temp_r29 = M2C_FIELD(sp, void **, 8);
    temp_r30 = M2C_FIELD(sp, f32 **, 0xC);
    M2C_FIELD(temp_r29, f32 *, 0) = (f32) M2C_FIELD(arg7, f32 *, 0);
    temp_r31 = M2C_FIELD(sp, s32 *, 0x10);
    temp_r22 = var_r4;
    M2C_FIELD(temp_r29, f32 *, 4) = (f32) M2C_FIELD(arg7, f32 *, 4);
    var_r18 = -1U;
    var_r6 = 0;
    M2C_FIELD(temp_r29, f32 *, 8) = (f32) M2C_FIELD(arg7, f32 *, 8);
    *temp_r30 = farg0;
    temp_r7 = M2C_FIELD(arg0, u8 *, 0xE6);
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
        goto block_2;
    }
    var_r6 = 0xF;
    goto block_27;
block_2:
    if (temp_r7 >= 4U) {
        goto block_27;
    }
    var_r4 = (u32) M2C_FIELD(((u8 *)&lbl_802A2E54 + temp_r7), u8 *, 0x14);
    temp_r11 = M2C_FIELD(&lbl_802A2E54, u8 *, 0) & 1;
    if (temp_r11 == 0) {
        goto block_5;
    }
    var_r7 = M2C_FIELD(&lbl_802A2B60, s16 *, 0x18);
    goto block_6;
block_5:
    var_r7 = M2C_FIELD(&lbl_802A2B60, s16 *, 0x1C);
block_6:
    if ((s32) var_r4 == (s32) M2C_FIELD(&lbl_802A2E54, u8 *, 0x14)) {
        goto block_8;
    }
    if (var_r7 > 0) {
        goto block_9;
    }
block_8:
    var_r6 = 1 << 0;
block_9:
    temp_r8 = (u8 *)&lbl_802A2B60 + 0x48;
    temp_r9 = (u8 *)&lbl_802A2E54 + 1;
    if (temp_r11 == 0) {
        goto block_11;
    }
    var_r7_2 = M2C_FIELD(temp_r8, s16 *, 0x18);
    goto block_12;
block_11:
    var_r7_2 = M2C_FIELD(temp_r8, s16 *, 0x1C);
block_12:
    if ((s32) var_r4 == (s32) M2C_FIELD(temp_r9, u8 *, 0x14)) {
        goto block_14;
    }
    if (var_r7_2 > 0) {
        goto block_15;
    }
block_14:
    var_r6 |= 1 * 2;
block_15:
    temp_r8_2 = temp_r8 + 0x48;
    temp_r9_2 = temp_r9 + 1;
    if (temp_r11 == 0) {
        goto block_17;
    }
    var_r7_3 = M2C_FIELD(temp_r8_2, s16 *, 0x18);
    goto block_18;
block_17:
    var_r7_3 = M2C_FIELD(temp_r8_2, s16 *, 0x1C);
block_18:
    if ((s32) var_r4 == (s32) M2C_FIELD(temp_r9_2, u8 *, 0x14)) {
        goto block_20;
    }
    if (var_r7_3 > 0) {
        goto block_21;
    }
block_20:
    var_r6 |= 1 * 4;
block_21:
    temp_r8_3 = temp_r8_2 + 0x48;
    if (temp_r11 == 0) {
        goto block_23;
    }
    var_r7_4 = M2C_FIELD(temp_r8_3, s16 *, 0x18);
    goto block_24;
block_23:
    var_r7_4 = M2C_FIELD(temp_r8_3, s16 *, 0x1C);
block_24:
    if ((s32) var_r4 == (s32) M2C_FIELD((temp_r9_2 + 1), u8 *, 0x14)) {
        goto block_26;
    }
    if (var_r7_4 > 0) {
        goto block_27;
    }
block_26:
    var_r6 |= 1 * 8;
block_27:
    arg_sp10 = 0;
    var_f31 = lbl_80387380 + farg0;
    temp_r19 = -(s16) arg4;
    var_r16 = NULL;
    arg_sp70 = M2C_FIELD(arg7, f32 *, 0);
    arg_sp74 = M2C_FIELD(arg7, f32 *, 4);
    arg_sp78 = M2C_FIELD(arg7, f32 *, 8);
    goto loop_45;
block_28:
    var_r4 = (u32) M2C_FIELD(temp_r3, u32 **, 0);
    temp_r3_2 = M2C_FIELD(var_r4, u16 *, 0xC8);
    if (!(temp_r3_2 & 0x7F0)) {
        goto loop_45;
    }
    if (temp_r3_2 & var_r6) {
        goto loop_45;
    }
    if (!(temp_r3_2 & 0x4000)) {
        goto loop_45;
    }
    if (arg0 == var_r4) {
        goto loop_45;
    }
    temp_r3_3 = M2C_FIELD(var_r4, void **, 0x10);
    if (temp_r3_3 == NULL) {
        goto block_35;
    }
    if ((u8) M2C_FIELD(temp_r3_3, u8 *, 4) != 6) {
        goto block_35;
    }
    if (arg0 == (u32) temp_r3_3) {
        goto loop_45;
    }
block_35:
    arg_sp60 = M2C_FIELD(temp_r3, f32 *, 0x40);
    arg_sp64 = M2C_FIELD(temp_r3, f32 *, 0x44);
    arg_sp68 = M2C_FIELD(temp_r3, f32 *, 0x48);
    fn_8015E8A8(&arg_sp50, &arg_sp60, (void *) arg5);
    temp_ret = fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0));
    temp_f1 = (*( f32 *)(void *)&(temp_ret));
    var_r4 = (u32) (u64) temp_ret;
    if (temp_f1 > var_f31) {
        goto loop_45;
    }
    fn_8002045C((s32) &arg_sp60, (s32) &arg_sp60);
    var_r4 = (u32) (u64) fn_8002045C((s32) &arg_sp40, (s32) arg5);
    ((s32)0);
    if (arg_sp68 == arg_sp48) {
        goto loop_45;
    }
    var_r4 = temp_r19 ^ 0x80000000;
    temp_r0 = (s16) (arg_sp60 - (f32) (s16) arg2);
    temp_r7_2 = (s16) (arg_sp64 - (f32) (s16) arg3);
    if ((f32) temp_r0 < ((f32) temp_r19 * lbl_80385CE8)) {
        goto loop_45;
    }
    if ((f32) temp_r0 > ((f32) (s16) arg4 * lbl_80385CE8)) {
        goto loop_45;
    }
    if ((f32) temp_r7_2 < ((f32) temp_r19 * lbl_80385CEC)) {
        goto loop_45;
    }
    if ((f32) temp_r7_2 > ((f32) (s16) arg4 * lbl_80385CEC)) {
        goto loop_45;
    }
    if (arg_sp68 < lbl_80387370) {
        goto loop_45;
    }
    var_f31 = temp_f1;
    arg_sp70 = arg_sp50;
    arg_sp74 = arg_sp54;
    arg_sp78 = arg_sp58;
    temp_r3_4 = M2C_FIELD(temp_r3, u32 **, 0);
    if (temp_r3_4 == NULL) {
        goto block_44;
    }
    var_r18 = *temp_r3_4;
    var_r16 = temp_r3;
    goto loop_45;
block_44:
    var_r18 = -1U;
loop_45:
    /* add `extern f32 fn_80024BF4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3 = fn_80024BF4(&arg_sp10, var_r4);
    if (temp_r3 != NULL) {
        goto block_28;
    }
    if (var_r16 != NULL) {
        goto block_48;
    }
    return -1U;
block_48:
    if (!(var_f31 > farg0)) {
        goto block_50;
    }
    return -1U;
block_50:
    temp_r3_5 = *var_r16;
    if ((u32) M2C_FIELD(temp_r3_5, u32 *, 0) != var_r18) {
        goto block_53;
    }
    if (M2C_FIELD(temp_r3_5, u16 *, 0xC8) & 0x4000) {
        goto block_53;
    }
    return -1U;
block_53:
    fn_8015E904(&arg_sp30, &arg_sp70);
    temp_r17 = *var_r16;
    fn_8015E904(&arg_sp14, &arg_sp30);
    __m2c_bw1 = (fn_80061F84(arg5, (u32) &arg_sp14, (u32) &arg_sp80, arg0, 0x40U, lbl_8038736C, var_f31, ((s32)0), ((s32)0), ((s32)0)));
    if (!((*( f32 *)(void *)&__m2c_bw1) > lbl_80387370)) {
        goto block_56;
    }
    if (arg_spB0 == (u32) temp_r17) {
        goto block_56;
    }
    var_r0 = 0U;
    goto block_57;
block_56:
    var_r0 = 1U;
block_57:
    if (var_r0 != 0U) {
        goto block_59;
    }
    return -1U;
block_59:
    *temp_r30 = var_f31;
    fn_8015E904((void *) arg7, &arg_sp70);
    M2C_FIELD(temp_r29, f32 *, 0) = (f32) M2C_FIELD(arg7, f32 *, 0);
    M2C_FIELD(temp_r29, f32 *, 4) = (f32) M2C_FIELD(arg7, f32 *, 4);
    M2C_FIELD(temp_r29, f32 *, 8) = (f32) M2C_FIELD(arg7, f32 *, 8);
    if (temp_r31 == 0) {
        goto block_65;
    }
    if ((u32) M2C_FIELD(*var_r16, u32 *, 0) != var_r18) {
        goto block_64;
    }
    fn_8015E8A8(&arg_sp20, var_r16 + 0x90, (void *) arg6);
    __m2c_bw2 = (fn_80030E34(arg7, arg5, (u32) &arg_sp20, (u32) (var_r16 + 0x40), (f32) M2C_FIELD(temp_r22, M2C_UNK *, 0) / lbl_803873E8, (f32) lbl_80387378, ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
    if ((*( f32 *)(void *)&__m2c_bw2) < lbl_80387370) {
        goto block_63;
    }
    if (!(fn_8015ECBC((void *) arg7, temp_r29) < M2C_FIELD(&lbl_802A2D0C, f32 *, 8))) {
        goto block_65;
    }
block_63:
    M2C_FIELD(arg7, f32 *, 0) = (f32) M2C_FIELD(temp_r29, f32 *, 0);
    M2C_FIELD(arg7, f32 *, 4) = (f32) M2C_FIELD(temp_r29, f32 *, 4);
    M2C_FIELD(arg7, f32 *, 8) = (f32) M2C_FIELD(temp_r29, f32 *, 8);
    return -1U;
block_64:
    return -1U;
block_65:
    return var_r18;
}
