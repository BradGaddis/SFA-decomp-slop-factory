#include "types.h"

extern M2C_UNK fn_11_42A34(); /* extern */
__declspec(section ".data") extern M2C_UNK lbl_11_rodata_16C4;
__declspec(section ".data") extern f32 lbl_11_rodata_16D0;
__declspec(section ".data") extern f32 lbl_11_rodata_1704;
__declspec(section ".data") extern f32 lbl_11_rodata_1708;

    extern M2C_UNK __m2c_bw1;
void fn_11_42710(s32 arg0, void *arg1, s32 arg2, s32 arg3) {
    f32 __m2c_bw1;
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp20 (*(s32 *)(sp_frame + 0x0))
#define arg_sp24 (*(s32 *)(sp_frame + 0x4))
#define arg_sp28 (*(s32 *)(sp_frame + 0x8))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x10))

    f32 temp_f1;
    s32 temp_r25;
    s32 temp_r30;
    s32 temp_r31;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 temp_r3_5;
    s32 temp_r4;
    s32 var_r24;
    s32 var_r25;
    s32 var_r25_2;
    s32 var_r30;
    s32 var_r31;
    s32 var_r31_2;
    u32 temp_r3;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 temp_ret_5;
    u32 temp_ret_6;

    var_r31 = 0;
    arg_sp20 = M2C_FIELD(&lbl_11_rodata_16C4, s32 *, 0);
    arg_sp24 = M2C_FIELD(&lbl_11_rodata_16C4, s32 *, 4);
    arg_sp28 = M2C_FIELD(&lbl_11_rodata_16C4, s32 *, 8);
    temp_r3 = fn_8001DB04(0U);
    if (temp_r3 == 0) {
        goto block_5;
    }
    fn_8015E8A8(&arg_sp10, temp_r3 + 0x80, arg1);
    __m2c_bw1 = (fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
    temp_f1 = (*( f32 *)(void *)&__m2c_bw1);
    if (!(temp_f1 < lbl_11_rodata_1704)) {
        goto block_3;
    }
    var_r31 = 1;
block_3:
    if (!(temp_f1 < lbl_11_rodata_1708)) {
        goto block_5;
    }
    var_r31 = 2;
block_5:
    if (arg3 != 0x52) {
        goto block_9;
    }
    var_r25 = 0;
    var_r31_2 = 0xE38;
    if (var_r31 == 0) {
        goto block_8;
    }
    var_r25 = -0xE38;
    var_r31_2 = 0xE38 >> 1;
block_8:
    fn_8015D214(arg2);
    temp_r3_2 = -var_r25;
    temp_r30 = (s32) (((u32) temp_r3_2 >> 0x1FU) + temp_r3_2) >> 1;
    temp_ret = fn_8015D2A4((u32) temp_r30, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8015D484((u32) ((s32) (((u32) var_r31_2 >> 0x1FU) + var_r31_2) >> 1), (u32) (u64) temp_ret, ((s32)0), (*( f32 *)(void *)&(temp_ret)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8015EAE8(&arg_sp30, &arg_sp20);
    fn_11_42A34(arg0, arg1, &arg_sp30, arg3, lbl_11_rodata_16D0);
    fn_8015D214(arg2);
    temp_ret_2 = fn_8015D2A4((u32) temp_r30, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    temp_r3_3 = -var_r31_2;
    fn_8015D484((u32) ((s32) (((u32) temp_r3_3 >> 0x1FU) + temp_r3_3) >> 1), (u32) (u64) temp_ret_2, ((s32)0), (*( f32 *)(void *)&(temp_ret_2)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8015EAE8(&arg_sp30, &arg_sp20);
    fn_11_42A34(arg0, arg1, &arg_sp30, arg3, lbl_11_rodata_16D0);
    return;
block_9:
    var_r25_2 = 0x1C71;
    temp_r4 = -0x1C71;
    temp_r3_4 = ((u32) temp_r4 >> 0x1FU) + temp_r4;
    var_r30 = temp_r4;
    var_r24 = temp_r3_4 >> 1;
    if (var_r31 == 0) {
        goto block_11;
    }
    var_r24 = (s32) -var_r24 / 4;
    var_r30 = temp_r3_4 >> 1;
block_11:
    if (var_r31 != 2) {
        goto block_13;
    }
    var_r25_2 = 0x1C71 >> 1;
block_13:
    fn_8015D214(arg2);
    temp_ret_3 = fn_8015D2A4((u32) var_r24, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    temp_r31 = (s32) (((u32) var_r25_2 >> 0x1FU) + var_r25_2) >> 1;
    fn_8015D484((u32) temp_r31, (u32) (u64) temp_ret_3, ((s32)0), (*( f32 *)(void *)&(temp_ret_3)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8015EAE8(&arg_sp30, &arg_sp20);
    fn_11_42A34(arg0, arg1, &arg_sp30, arg3, lbl_11_rodata_16D0);
    fn_8015D214(arg2);
    temp_ret_4 = fn_8015D2A4((u32) var_r24, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    temp_r3_5 = -var_r25_2;
    temp_r25 = (s32) (((u32) temp_r3_5 >> 0x1FU) + temp_r3_5) >> 1;
    fn_8015D484((u32) temp_r25, (u32) (u64) temp_ret_4, ((s32)0), (*( f32 *)(void *)&(temp_ret_4)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8015EAE8(&arg_sp30, &arg_sp20);
    fn_11_42A34(arg0, arg1, &arg_sp30, arg3, lbl_11_rodata_16D0);
    fn_8015D214(arg2);
    temp_ret_5 = fn_8015D2A4((u32) var_r30, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8015D484((u32) temp_r31, (u32) (u64) temp_ret_5, ((s32)0), (*( f32 *)(void *)&(temp_ret_5)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8015EAE8(&arg_sp30, &arg_sp20);
    fn_11_42A34(arg0, arg1, &arg_sp30, arg3, lbl_11_rodata_16D0);
    fn_8015D214(arg2);
    temp_ret_6 = fn_8015D2A4((u32) var_r30, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8015D484((u32) temp_r25, (u32) (u64) temp_ret_6, ((s32)0), (*( f32 *)(void *)&(temp_ret_6)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8015EAE8(&arg_sp30, &arg_sp20);
    fn_11_42A34(arg0, arg1, &arg_sp30, arg3, lbl_11_rodata_16D0);
    return;
}
