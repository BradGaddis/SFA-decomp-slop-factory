#include "types.h"

extern void fn_16_994();
extern void fn_16_99C();
extern void fn_16_D4C();
__declspec(section ".data") extern M2C_UNK lbl_16_rodata_228;
__declspec(section ".data") extern const f32 lbl_16_rodata_288;
__declspec(section ".data") extern f32 lbl_16_rodata_28C;
__declspec(section ".data") extern const f32 lbl_16_rodata_290;
extern M2C_UNK lbl_802B2900;

void fn_16_1040(s32 arg0) {
    u8 sp_frame[24] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))

    s32 *temp_r3_4;
    s32 temp_r0;
    s32 var_r28;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 var_r30;

    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x400);
    temp_r3 = temp_ret;
    if ((temp_r3 == 0)) {
        goto block_22;
    }
    fn_8002010C(temp_r3, 1U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
    M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_16_D4C);
    M2C_FIELD(temp_r3, s32 *, 0x2C) = 0;
    M2C_FIELD(temp_r3, s32 *, 0xC8) = arg0;
    if ((u32) arg0 == 0U) {
        goto block_3;
    }
    M2C_FIELD(temp_r3, u8 ***, 0xCC) = (unsigned char **) ((s32) M2C_FIELD(arg0, M2C_UNK *, 0));
block_3:
    var_r28 = 0;
    var_r30 = temp_r3;
loop_4:
    if (fn_80110754((s32) (u8) (var_r28 + 1)) != 0) {
        goto block_21;
    }
    arg_sp10 = M2C_FIELD(&lbl_16_rodata_228, f32 *, 0);
    arg_sp14 = M2C_FIELD(&lbl_16_rodata_228, f32 *, 4);
    arg_sp18 = M2C_FIELD(&lbl_16_rodata_228, f32 *, 8);
    temp_ret_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x400);
    temp_r3_2 = temp_ret_2;
    if (temp_r3_2 == 0) {
        goto block_19;
    }
    fn_8002010C(temp_r3_2, 4U, (*( f32 *)(void *)&(temp_ret_2)), ((s32)0));
    M2C_FIELD(temp_r3_2, s8 *, 0xAC) = 2;
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0x20) = (int *) (&fn_16_99C);
    M2C_FIELD(temp_r3_2, s32 *, 0x2C) = 0;
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0xC4) = (int *) (&fn_16_994);
    M2C_FIELD(temp_r3_2, f32 *, 0x80) = arg_sp10;
    M2C_FIELD(temp_r3_2, f32 *, 0x84) = arg_sp14;
    M2C_FIELD(temp_r3_2, f32 *, 0x88) = arg_sp18;
    M2C_FIELD(temp_r3_2, f32 *, 0x160) = arg_sp10;
    M2C_FIELD(temp_r3_2, f32 *, 0x164) = arg_sp14;
    M2C_FIELD(temp_r3_2, f32 *, 0x168) = arg_sp18;
    M2C_FIELD(temp_r3_2, f32 *, 0x164) = (f32) lbl_16_rodata_288;
    M2C_FIELD(temp_r3_2, s32 *, 0x150) = 0;
    fn_80020BC4(temp_r3_2 + 0x100);
    M2C_FIELD(temp_r3_2, f32 *, 0x114) = (f32) lbl_16_rodata_28C;
    M2C_FIELD(temp_r3_2, f32 *, 0x118) = (f32) lbl_16_rodata_290;
    M2C_FIELD(temp_r3_2, s32 *, 0x12C) = 0x3000;
    M2C_FIELD(temp_r3_2, s32 *, 0x130) = 0x400;
    M2C_FIELD(temp_r3_2, s32 *, 0x134) = 0x10;
    M2C_FIELD(temp_r3_2, s32 *, 0x138) = 0x2000;
    M2C_FIELD(temp_r3_2, s32 *, 0x13C) = -0x2000;
    M2C_FIELD(temp_r3_2, s16 *, 0xDE) = 0x96;
    temp_r3_3 = fn_800554C8(temp_r3_2, 0U, 0U, 0U);
    M2C_FIELD(temp_r3_2, u32 *, 0x174) = temp_r3_3;
    if (temp_r3_3 == 0) {
        goto block_10;
    }
    M2C_FIELD(temp_r3_2, u8 ***, 0x178) = (unsigned char **) ((s32) M2C_FIELD(temp_r3_3, M2C_UNK *, 0));
block_10:
    temp_r3_4 = M2C_FIELD(temp_r3_2, s32 **, 0x10);
    M2C_FIELD(temp_r3_2, s32 **, 0x17C) = temp_r3_4;
    if (temp_r3_4 == NULL) {
        goto block_12;
    }
    M2C_FIELD(temp_r3_2, s32 *, 0x180) = (s32) *temp_r3_4;
block_12:
    temp_r0 = var_r28 + 1;
    if (temp_r0 == 3) {
        goto block_16;
    }
    if (3 <= temp_r0) {
        goto block_18;
    }
    if (!(temp_r0 < 2)) {
        goto block_17;
    }
    goto block_18;
block_16:
    M2C_FIELD(temp_r3_2, s16 *, 0x184) = 1;
    M2C_FIELD(temp_r3_2, s16 *, 0x186) = 0xD;
    goto block_19;
block_17:
    M2C_FIELD(temp_r3_2, s16 *, 0x184) = 2;
    M2C_FIELD(temp_r3_2, s16 *, 0x186) = 0xE;
    goto block_19;
block_18:
    M2C_FIELD(temp_r3_2, s16 *, 0x184) = 0;
    M2C_FIELD(temp_r3_2, s16 *, 0x186) = 0xC;
block_19:
    M2C_FIELD(var_r30, u32 *, 0xD0) = temp_r3_2;
    if (temp_r3_2 == 0) {
        goto block_21;
    }
    M2C_FIELD(var_r30, s32 *, 0xD4) = (s32) M2C_FIELD(temp_r3_2, s32 *, 0);
block_21:
    var_r28 += 1;
    var_r30 += 8;
    if (var_r28 < 3) {
        goto loop_4;
    }
block_22:
    return;
}
