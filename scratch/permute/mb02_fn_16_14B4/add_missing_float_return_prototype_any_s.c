#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern f32 fn_80020650();                 /* extern */
extern void fn_16_12B8();
extern void fn_16_13F0();
extern void fn_16_1430();
__declspec(section ".data") extern M2C_UNK lbl_16_data_0;
__declspec(section ".data") extern const f32 lbl_16_rodata_23C;
__declspec(section ".data") extern const f32 lbl_16_rodata_244;
__declspec(section ".data") extern f32 lbl_16_rodata_260;
__declspec(section ".data") extern const f32 lbl_16_rodata_294;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

void fn_16_14B4(u8 *arg0) {
    u8 sp_frame[52] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp18 (*(s32 *)(sp_frame - 0x8))
#define arg_sp1C (*(s32 *)(sp_frame - 0x4))
#define arg_sp20 (*(s32 *)(sp_frame + 0x0))
#define arg_sp24 (*(s32 *)(sp_frame + 0x4))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x10))
#define arg_sp40 (*(u8 *)(sp_frame + 0x20))

    s32 var_ctr;
    s32 var_r24;
    s32 var_r25;
    u32 *var_r23;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_ret;
    u32 temp_ret_2;
    u8 *var_r28;
    u8 *var_r29;
    u8 *temp_r3_3;
    u8 *temp_r3_4;
    u8 *var_r30;
    u8 *var_r5;

    var_r23 = M2C_FIELD(arg0, u32 **, 0x21C);
    if (!var_r23) {
        goto block_3;
    }
    if ((u32) *var_r23 != (u32) M2C_FIELD(arg0, u32 *, 0x220)) {
        goto block_3;
    }
    goto block_4;
block_3:
    var_r23 = NULL;
block_4:
    if (var_r23 == NULL) {
        goto block_31;
    }
    if (M2C_FIELD(var_r23, s16 *, 0xDE) <= 0) {
        goto block_31;
    }
    if ((s8) M2C_FIELD(var_r23, u8 *, 0x340) != 0) {
        goto block_8;
    }
    M2C_FIELD(arg0, f32 *, 0x218) = (f32) M2C_FIELD(&lbl_16_data_0, f32 *, 0x220);
    return;
block_8:
    M2C_FIELD(arg0, f32 *, 0x218) = (f32) (M2C_FIELD(arg0, f32 *, 0x218) - lbl_80385B08);
    if (M2C_FIELD(arg0, f32 *, 0x218) > lbl_16_rodata_23C) {
        goto block_31;
    }
    fn_8015D214((s32) (var_r23 + 0x40));
    fn_8015DE64(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8015EA1C(&arg_sp30, var_r23 + 0x390, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    var_r28 = &arg_sp40;
    var_r30 = arg0;
    var_r29 = var_r28;
    var_r25 = 0;
    var_r24 = 0;
loop_10:
    ((s32)0);
    if (fn_80020650(var_r30 + 0x38, &arg_sp30) != M2C_FIELD(&lbl_16_data_0, f32 *, 0x21C)) {
        goto block_14;
    }
  temp_r3 = temp_ret;
     temp_ret = fn_8003D1D4((s32) &lbl_802B2900, M2C_FIELD(arg0, s32 *, 0x10), -1, 0x400);
    if (!temp_r3) {
        goto block_13;
    }
    fn_8002010C(temp_r3, 1U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
    M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_16_12B8);
    M2C_FIELD(temp_r3, s32 *, 0xA8) = 0x1921;
    M2C_FIELD(temp_r3, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3, u8 *, 0xB0) | 0x80);
    M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) M2C_FIELD(var_r30, f32 *, 0x38);
    M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) M2C_FIELD(var_r30, f32 *, 0x3C);
    M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) M2C_FIELD(var_r30, f32 *, 0x40);
    M2C_FIELD(temp_r3, f32 *, 0xC0) = (f32) M2C_FIELD(&lbl_16_data_0, f32 *, 0x224);
block_13:
    var_r25 += 1;
    *var_r29 = 1;
    goto block_15;
block_14:
    *var_r29 = 0;
block_15:
    var_r24 += 1;
    var_r29 += 1;
    var_r30 += 0xC;
    if ((var_r24 < 0x28) != 0) {
        goto loop_10;
    }
    if ((var_r25 <= 0) != 0) {
        goto block_30;
    }
  temp_r3_2 = temp_ret_2;
     /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
     temp_ret_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) var_r23, -1, 0x400);
    if (temp_r3_2 == 0) {
        goto block_29;
    }
    fn_8002010C(temp_r3_2, 1U, (*( f32 *)(void *)&(temp_ret_2)), ((s32)0));
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0x20) = (int *) (&fn_16_1430);
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0x28) = (int *) (&fn_16_13F0);
    M2C_FIELD(temp_r3_2, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3_2, u8 *, 0xB0) | 0x80);
    M2C_FIELD(temp_r3_2, f32 *, 0x84) = (f32) lbl_16_rodata_294;
    M2C_FIELD(temp_r3_2, u32 **, 0x2A4) = var_r23;
    if (var_r23 == NULL) {
        goto block_20;
    }
    M2C_FIELD(temp_r3_2, s32 *, 0x2A8) = (s32) M2C_FIELD(var_r23, u32 *, 0);
block_20:
    M2C_FIELD(temp_r3_2, s32 *, 0x2B4) = 0;
    var_r5 = arg0 + 0x38;
    var_ctr = 0x14;
loop_21:
    if ((s8) M2C_FIELD(var_r28, u8 *, 0) == 0) {
        goto block_23;
    }
    temp_r3_3 = (unsigned char *) (temp_r3_2 + ((M2C_FIELD(temp_r3_2, s32 *, 0x2B4) * 0xC) + 0xC0));
    M2C_FIELD(temp_r3_3, f32 *, 0) = (f32) M2C_FIELD(var_r5, f32 *, 0);
    M2C_FIELD(temp_r3_3, f32 *, 4) = (f32) M2C_FIELD(var_r5, f32 *, 4);
    M2C_FIELD(temp_r3_3, f32 *, 8) = (f32) M2C_FIELD(var_r5, f32 *, 8);
    M2C_FIELD(temp_r3_2, s32 *, 0x2B4) = (s32) (M2C_FIELD(temp_r3_2, s32 *, 0x2B4) + 1);
block_23:
    if ((s8) M2C_FIELD(var_r28, u8 *, 1) == 0) {
        goto block_25;
    }
    temp_r3_4 = (unsigned char *) (temp_r3_2 + ((M2C_FIELD(temp_r3_2, s32 *, 0x2B4) * 0xC) + 0xC0));
    M2C_FIELD(temp_r3_4, f32 *, 0) = (f32) M2C_FIELD(var_r5, f32 *, 0xC);
    M2C_FIELD(temp_r3_4, f32 *, 4) = (f32) M2C_FIELD(var_r5, f32 *, 0x10);
    M2C_FIELD(temp_r3_4, f32 *, 8) = (f32) M2C_FIELD(var_r5, f32 *, 0x14);
    M2C_FIELD(temp_r3_2, s32 *, 0x2B4) = (s32) (M2C_FIELD(temp_r3_2, s32 *, 0x2B4) + 1);
block_25:
    var_r28 += 2;
    var_r5 += 0x18;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_21;
    }
    if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0x2B4) <= 0) {
        goto block_28;
    }
    fn_800D335C((u32) &arg_sp10, temp_r3_2 + 0x2AC, temp_r3_2, 0xBBU, 0U, 0U, 0U, 1U, lbl_16_rodata_294);
    arg_sp18 = M2C_FIELD(temp_r3_2, s32 *, 0x2AC);
    arg_sp1C = M2C_FIELD(temp_r3_2, s32 *, 0x2B0);
    fn_800D2EF8(&arg_sp18, temp_r3_2 + 0x40);
    arg_sp20 = M2C_FIELD(temp_r3_2, s32 *, 0x2AC);
    arg_sp24 = M2C_FIELD(temp_r3_2, s32 *, 0x2B0);
    fn_800D1B50(&arg_sp20, M2C_FIELD(temp_r3_2, s32 *, 0x2B4), temp_r3_2 + 0xC0, 0, 0);
block_28:
    M2C_FIELD(temp_r3_2, f32 *, 0x2A0) = (f32) M2C_FIELD(&lbl_16_data_0, f32 *, 0x224);
    M2C_FIELD(temp_r3_2, u32 *, 0x2B8) = fn_8009145C(0x5CU, temp_r3_2 + 0x70, 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_16_rodata_244, lbl_16_rodata_23C);
block_29:
    M2C_FIELD(arg0, f32 *, 0x218) = (f32) M2C_FIELD(&lbl_16_data_0, f32 *, 0x220);
    M2C_FIELD(var_r23, f32 *, 0x328) = (f32) lbl_16_rodata_260;
    return;
block_30:
    M2C_FIELD(arg0, f32 *, 0x218) = (f32) lbl_16_rodata_244;
block_31:
    return;
}
