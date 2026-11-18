#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern M2C_UNK memcpy();               /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8021D1E0;
__declspec(section ".data") extern M2C_UNK lbl_80223460;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385728;
extern s32 lbl_80385730;
extern u32 lbl_80385738;
extern f32 lbl_8038A6D8;

    extern M2C_UNK fn_80121664;
    extern M2C_UNK fn_801216F8;
    extern M2C_UNK fn_801218F0;
    extern M2C_UNK fn_8011F00C;
u32 fn_8011EC7C(u32 arg0) {
    u8 sp_frame[108] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s32 *)(sp_frame - 0x10))
#define arg_sp14 (*(s16 *)(sp_frame - 0xC))
#define arg_sp18 (*(u16 *)(sp_frame - 0x8))
#define arg_sp1C (*(s16 *)(sp_frame - 0x4))
#define arg_sp20 (*(s16 *)(sp_frame + 0x0))
#define arg_sp24 (*(s16 *)(sp_frame + 0x4))
#define arg_sp28 (*(s16 *)(sp_frame + 0x8))
#define arg_sp30 (*(s32 *)(sp_frame + 0x10))
#define arg_sp34 (*(s32 *)(sp_frame + 0x14))
#define arg_sp38 (*(s32 *)(sp_frame + 0x18))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp50 (*(f32 *)(sp_frame + 0x30))
#define arg_sp54 (*(f32 *)(sp_frame + 0x34))
#define arg_sp58 (*(f32 *)(sp_frame + 0x38))
#define arg_sp5C (*(f32 *)(sp_frame + 0x3C))
#define arg_sp60 (*(f32 *)(sp_frame + 0x40))
#define arg_sp64 (*(f32 *)(sp_frame + 0x44))

    f32 temp_f28;
    f32 temp_f30;
    f32 temp_f29;
    f32 temp_f31;
    s32 *var_r24;
    s32 *var_r28;
    s32 *var_r30;
    s32 temp_r25;
    s32 temp_r3;
    s32 var_r24_3;
    s32 var_r25_2;
    s32 var_r25_3;
    u32 *var_r29_2;
    u32 temp_r0;
    u32 temp_r26;
    u32 temp_ret;
    u32 var_r24_2;
    u32 var_r25;
    u32 var_r27;
    u32 var_r27_2;
    u32 var_r29;
    u32 var_r31;
    u32 var_r3;
    u8 temp_r30;

    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0xF0);
    *((s32 *) &var_r3) = temp_ret;
    temp_r26 = var_r3;
    if (temp_r26 == 0) {
        goto block_25;
    }
    fn_8002010C(var_r3, 1U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
    var_r28 = &lbl_80385728;
    M2C_FIELD(temp_r26, u32 (**)(u32), 0x20) = (unsigned int (*)(unsigned int)) (fn_8011F00C);
    M2C_FIELD(temp_r26, u32 (**)(u32, f32), 0x2C) = (unsigned int (*)(unsigned int, float)) (fn_801218F0);
    M2C_FIELD(temp_r26, void (**)(void *), 0x24) = (void (*)(void *)) (fn_801216F8);
    var_r24 = &lbl_80385728;
    var_r25 = 0U;
    M2C_FIELD(temp_r26, void (**)(void *), 0x28) = (void (*)(void *)) (fn_80121664);
    M2C_FIELD(temp_r26, u16 *, 6) = (u16) (M2C_FIELD(temp_r26, u16 *, 6) | 1);
    M2C_FIELD(temp_r26, u8 *, 0xC4) = 0U;
loop_2:
    /* add `extern f32 fn_8006F160(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3 = fn_8006F160(*var_r24) + 1;
    var_r25 += 1;
    var_r24 += 4;
    M2C_FIELD(temp_r26, u8 *, 0xC4) = (u8) (M2C_FIELD(temp_r26, u8 *, 0xC4) + temp_r3);
    if (2U > var_r25) {
        goto loop_2;
    }
    temp_r30 = M2C_FIELD(temp_r26, u8 *, 0xC4);
    var_r29 = fn_8015FFD4((s8) temp_r30 * 0xC0);
    if (var_r29 != 0) {
        goto block_5;
    }
    var_r29 = 0;
    goto block_8;
block_5:
    temp_f29 = M2C_FIELD(&lbl_80223460, f32 *, 0);
    temp_f28 = lbl_8038A6D8;
    temp_f30 = M2C_FIELD(&lbl_80223460, f32 *, 4);
    var_r27 = var_r29;
    temp_f31 = M2C_FIELD(&lbl_80223460, f32 *, 8);
    var_r25_2 = 0;
    goto loop_7;
block_6:
    memcpy((void *) var_r27, temp_r26, 0x38);
    M2C_FIELD(var_r27, s32 *, 0x34) = -1;
    M2C_FIELD(var_r27, f32 *, 0x80) = temp_f28;
    M2C_FIELD(var_r27, f32 *, 0x84) = temp_f28;
    M2C_FIELD(var_r27, f32 *, 0x88) = temp_f28;
    M2C_FIELD(var_r27, s32 *, 0x90) = 0;
    M2C_FIELD(var_r27, s32 *, 0x94) = 0;
    M2C_FIELD(var_r27, s32 *, 0x98) = 0;
    memcpy(var_r27 + 0x40, (u32) &lbl_8021D1E0, 0x40);
    M2C_FIELD(var_r27, f32 *, 0x9C) = temp_f29;
    var_r25_2 += 1;
    M2C_FIELD(var_r27, f32 *, 0xA0) = temp_f30;
    M2C_FIELD(var_r27, f32 *, 0xA4) = temp_f31;
    M2C_FIELD(var_r27, s32 *, 0xA8) = 0;
    M2C_FIELD(var_r27, s8 *, 0xAC) = 0;
    M2C_FIELD(var_r27, s16 *, 0xB0) = 0;
    var_r27 += 0xC0;
loop_7:
    if (var_r25_2 < (s8) temp_r30) {
        goto block_6;
    }
block_8:
    M2C_FIELD(temp_r26, u32 *, 0xC0) = var_r29;
    temp_r0 = M2C_FIELD(temp_r26, u32 *, 0xC0);
    if (temp_r0 != 0) {
        goto block_10;
    }
    return fn_8003CFD0((u32) &lbl_802B2900, temp_r26);
block_10:
    var_r24_2 = temp_r0;
    var_r27_2 = 0U;
    var_r30 = &lbl_80385730;
    var_r29_2 = &lbl_80385738;
loop_11:
    var_r31 = temp_r26;
    arg_sp10 = fn_8006F160(*var_r28) + 1;
    var_r25_3 = 0;
    goto loop_18;
block_12:
    if (fn_8006F028((u32) *var_r28, (u32) var_r25_3, (u32) &arg_sp5C, (u32) &arg_sp24) < 0) {
        goto block_17;
    }
    M2C_FIELD(var_r24_2, f32 *, 0x80) = arg_sp5C;
    M2C_FIELD(var_r24_2, f32 *, 0x84) = arg_sp60;
    M2C_FIELD(var_r24_2, f32 *, 0x88) = arg_sp64;
    M2C_FIELD(var_r24_2, s32 *, 0x90) = (s32) arg_sp24;
    M2C_FIELD(var_r24_2, s32 *, 0x94) = (s32) arg_sp24;
    M2C_FIELD(var_r24_2, s32 *, 0x98) = (s32) arg_sp28;
    arg_sp14 = (s16) M2C_FIELD(var_r24_2, s32 *, 0x90);
    arg_sp14 = (s16) M2C_FIELD(var_r24_2, s32 *, 0x94);
    arg_sp18 = (s16) M2C_FIELD(var_r24_2, s32 *, 0x98);
    fn_80014E84(var_r24_2 + 0x40, (u32) &arg_sp14, (u32) M2C_FIELD(var_r24_2, u8 *, 0xAC), var_r24_2 + 0x80);
    M2C_FIELD(var_r24_2, s32 *, 0xA8) = (s32) *var_r30;
    if ((s32) *var_r28 != 4) {
        goto block_15;
    }
    M2C_FIELD(var_r31, f32 *, 0xD0) = arg_sp5C;
    M2C_FIELD(var_r31, f32 *, 0xD4) = arg_sp60;
    M2C_FIELD(var_r31, f32 *, 0xD8) = arg_sp64;
    goto block_16;
block_15:
    M2C_FIELD(var_r24_2, u32 *, 0x34) = fn_80067D2C(*var_r29_2, var_r24_2, 0U, var_r24_2 + 0x40, 0x11FFU);
block_16:
    var_r24_2 += 0xC0;
block_17:
    var_r31 += 0xC;
    var_r25_3 += 1;
loop_18:
    if ((var_r25_3 < arg_sp10) != 0) {
        goto block_12;
    }
    var_r27_2 += 1;
    var_r30 += 4;
    var_r29_2 += 4;
    var_r28 += 4;
    if (2U > var_r27_2) {
        goto loop_11;
    }
    var_r3 = fn_8006F160(6);
    temp_r25 = var_r3 + 1;
    var_r24_3 = 0;
    goto loop_24;
block_21:
    var_r3 = fn_8006F028(6U, (u32) var_r24_3, (u32) &arg_sp50, (u32) &arg_sp1C);
    if ((s32) var_r3 < 0) {
        goto block_23;
    }
    arg_sp40 = arg_sp50;
    arg_sp44 = arg_sp54;
    arg_sp48 = arg_sp58;
    arg_sp30 = (s32) arg_sp1C;
    arg_sp34 = (s32) arg_sp1C;
    arg_sp38 = (s32) arg_sp20;
    var_r3 = fn_8011F1D0(temp_r26, (u32) &arg_sp40, (u32) &arg_sp30);
block_23:
    var_r24_3 += 1;
loop_24:
    if (var_r24_3 < temp_r25) {
        goto block_21;
    }
block_25:
    return var_r3;
}
