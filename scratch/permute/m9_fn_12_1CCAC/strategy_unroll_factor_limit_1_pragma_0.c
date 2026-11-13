#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern M2C_UNK fn_12_1C710(); /* extern */
__declspec(section ".data") extern f32 lbl_12_bss_3C;
__declspec(section ".data") extern M2C_UNK lbl_12_data_9F0;
__declspec(section ".data") extern f32 lbl_12_rodata_B60;
__declspec(section ".data") extern f32 lbl_12_rodata_B88;
__declspec(section ".data") extern f32 lbl_12_rodata_B90;
__declspec(section ".data") extern f32 lbl_12_rodata_B94;

void fn_12_1CCAC(u8 *arg0) {
    u8 sp_frame[296] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame + 0x0))
#define arg_sp10 (*(s32 *)(sp_frame + 0x10))
#define arg_sp14 (*(f32 *)(sp_frame + 0x14))
#define arg_sp18 (*(f32 *)(sp_frame + 0x18))
#define arg_sp1C (*(s32 *)(sp_frame + 0x1C))
#define arg_sp20 (*(s16 *)(sp_frame + 0x20))
#define arg_sp24 (*(u16 *)(sp_frame + 0x24))
#define arg_sp28 (*(f32 *)(sp_frame + 0x28))
#define arg_sp2C (*(f32 *)(sp_frame + 0x2C))
#define arg_sp30 (*(f32 *)(sp_frame + 0x30))
#define arg_sp40 (*(f32 *)(sp_frame + 0x40))
#define arg_sp44 (*(f32 *)(sp_frame + 0x44))
#define arg_sp48 (*(f32 *)(sp_frame + 0x48))
#define arg_spC0 (*(f32 *)(sp_frame + 0xC0))
#define arg_spC4 (*(f32 *)(sp_frame + 0xC4))
#define arg_spC8 (*(f32 *)(sp_frame + 0xC8))

    M2C_UNK *var_r31;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f26;
    f32 temp_f3_2;
    f32 temp_f2;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f28;
    f32 temp_f4;
    f32 var_f1;
    f32 var_f29;
    f32 var_f30;
    s32 temp_r4;
    u8 temp_r3;

    fn_80106DBC(&arg_sp1C, &arg_sp18);
    M2C_FIELD(arg0, f32 *, 0xC0) = (f32) ((f32) arg_sp1C + arg_sp18);
    temp_r3 = M2C_FIELD(arg0, u8 *, 0xD0);
    if ((s8) temp_r3 <= 1) {
        goto block_2;
    }
    M2C_FIELD(arg0, u8 *, 0xD0) = (u8) (temp_r3 - 1);
    return;
block_2:
    if ((s8) temp_r3 == 0) {
        goto block_4;
    }
    M2C_FIELD(arg0, f32 *, 0xC4) = (f32) (M2C_FIELD(arg0, f32 *, 0xC0) - lbl_12_rodata_B88);
block_4:
    temp_f28 = lbl_12_rodata_B60;
    var_r31 = &lbl_12_data_9F0;
    goto loop_18;
block_5:
    temp_f2 = M2C_FIELD(arg0, f32 *, 0xC0);
    if (!(temp_f2 > M2C_FIELD(var_r31, f32 *, 0))) {
        goto block_17;
    }
    if (!(temp_f2 < temp_f1)) {
        goto block_17;
    }
    temp_f3 = temp_f2 - M2C_FIELD(arg0, f32 *, 0xC4);
    if (!(temp_f3 > lbl_12_rodata_B60)) {
        goto block_9;
    }
    var_f29 = (lbl_12_rodata_B90 - M2C_FIELD(arg0, f32 *, 0xCC)) * (M2C_FIELD(var_r31, f32 *, 0x10) * __fres(temp_f3));
    goto block_10;
block_9:
    var_f29 = lbl_12_rodata_B60;
block_10:
    var_f30 = M2C_FIELD(arg0, f32 *, 0xC4);
    temp_f31 = lbl_12_rodata_B60;
    goto loop_15;
block_11:
    temp_f26 = M2C_FIELD(arg0, f32 *, 0xCC);
    fn_80106DBC(&arg_sp10, &arg_sp14);
    fn_80106DE0((s32) &arg_sp40, arg_sp10, M2C_ERROR(/* Read from unset register $r5 */));
    fn_80106DE0((s32) &arg_spC0, 1 + arg_sp10, M2C_ERROR(/* Read from unset register $r5 */));
    temp_f4 = arg_sp44 - arg_spC4;
    temp_f3_2 = arg_sp40 - arg_spC0;
    temp_f1_2 = arg_sp48 - arg_spC8;
    temp_f0 = (temp_f1_2 * temp_f1_2) + ((temp_f3_2 * temp_f3_2) + (temp_f4 * temp_f4));
    if (!(temp_f0 > temp_f31)) {
        goto block_13;
    }
    var_f1 = temp_f26 * (f32) __frsqrte(temp_f0);
    goto block_14;
block_13:
    var_f1 = lbl_12_rodata_B60;
block_14:
    lbl_12_bss_3C = var_f1;
    M2C_FIELD(arg0, f32 *, 0xC8) = (f32) (M2C_FIELD(arg0, f32 *, 0xC0) + var_f1);
    temp_r4 = (s32) M2C_FIELD(arg0, f32 *, 0xC8);
    arg_sp1C = temp_r4;
    arg_sp18 = M2C_FIELD(arg0, f32 *, 0xC8) - (f32) temp_r4;
    fn_80106DE0((s32) (arg0 + 0x40), temp_r4, M2C_ERROR(/* Read from unset register $r5 */));
    arg_sp28 = M2C_FIELD(arg0, f32 *, 0x40);
    arg_sp2C = M2C_FIELD(arg0, f32 *, 0x44);
    arg_sp30 = M2C_FIELD(arg0, f32 *, 0x48);
    arg_sp20 = (s16) -M2C_FIELD(arg0, s32 *, 0x60);
    arg_sp20 = (s16) M2C_FIELD(arg0, s32 *, 0x64);
    arg_sp24 = 0;
    fn_12_1C710(&arg_sp28, &arg_sp20, (s8) *(var_r31 + ((fn_80015AB8(2) & 3) + 8)), (s8) M2C_FIELD(var_r31, u8 *, 0x14), M2C_FIELD(arg0, f32 *, 0xC8), M2C_FIELD(var_r31, f32 *, 0xC), lbl_12_rodata_B94);
    M2C_FIELD(arg0, f32 *, 0xCC) = (f32) (M2C_FIELD(arg0, f32 *, 0xCC) + var_f29);
    var_f30 += M2C_FIELD(var_r31, f32 *, 0x10);
loop_15:
    if (var_f30 < M2C_FIELD(arg0, f32 *, 0xC0)) {
        goto block_11;
    }
    M2C_FIELD(arg0, f32 *, 0xC4) = var_f30;
block_17:
    var_r31 += 0x18;
loop_18:
    temp_f1 = M2C_FIELD(var_r31, f32 *, 4);
    if (temp_f1 > temp_f28) {
        goto block_5;
    }
    M2C_FIELD(arg0, f32 *, 0xCC) = (f32) lbl_12_rodata_B90;
    M2C_FIELD(arg0, u8 *, 0xD0) = 0U;
    return;
}
