#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern f32 lbl_11_rodata_1680;
__declspec(section ".data") extern f32 lbl_11_rodata_168C;
__declspec(section ".data") extern f32 lbl_11_rodata_1690;
__declspec(section ".data") extern f32 lbl_11_rodata_1694;

f32 fn_11_418AC(void * __restrict arg0, void * __restrict arg1, u32 arg3, f32 farg0) {
    void *self = arg0;
    u8 sp_frame[80] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x10))

    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    s32 temp_r3_3;
    u16 temp_r3_2;
    u32 temp_r3;
    u32 var_r29;

    temp_r3 = fn_8001DB04(0U);
    if (temp_r3 != 0) {
        goto block_2;
    }
    return lbl_11_rodata_1690;
block_2:
    fn_8015E8A8(&arg_sp20, temp_r3 + 0x80, self);
    temp_f1 = M2C_BITS_F32(fn_8015ECE4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
    if (lbl_11_rodata_1680 != temp_f1) {
        goto block_4;
    }
    return lbl_11_rodata_1680;
block_4:
    temp_r3_2 = fn_8015F1BC(arg_sp20, arg_sp28, M2C_ERROR(/* Read from unset register $f3 */)) - M2C_FIELD(arg1, s32 *, 4);
    if ((s32) temp_r3_2 < (s32) ((s32) ((arg3 >> 0x1FU) + arg3) >> 1)) {
        goto block_6;
    }
    temp_r3_3 = -(s32) arg3;
    if ((s32) temp_r3_2 <= (s32) (u16) ((s32) (((u32) temp_r3_3 >> 0x1FU) + temp_r3_3) >> 1)) {
        goto block_7;
    }
block_6:
    var_r29 = 1U;
    goto block_8;
block_7:
    return lbl_11_rodata_1690;
block_8:
    arg_sp10 = M2C_FIELD(temp_r3, f32 *, 0x80);
    temp_f1_2 = M2C_FIELD(temp_r3, f32 *, 0x84);
    arg_sp14 = temp_f1_2;
    arg_sp18 = M2C_FIELD(temp_r3, f32 *, 0x88);
    if ((u8) M2C_FIELD(temp_r3, u8 *, 4) != 7) {
        goto block_10;
    }
    arg_sp14 = temp_f1_2 + lbl_11_rodata_1694;
    goto block_11;
block_10:
    arg_sp14 = temp_f1_2 + lbl_11_rodata_168C;
block_11:
    fn_8015E8A8(&arg_sp20, &arg_sp10, self);
    if (lbl_11_rodata_1680 != M2C_BITS_F32(fn_8015ECE4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)))) {
        goto block_13;
    }
    return lbl_11_rodata_1680;
block_13:
    fn_8015E904(&arg_sp20, &arg_sp20);
    arg_sp10 = M2C_FIELD(self, f32 *, 0);
    temp_f0 = M2C_FIELD(self, f32 *, 4);
    arg_sp14 = temp_f0;
    arg_sp18 = M2C_FIELD(self, f32 *, 8);
    arg_sp14 = temp_f0 + lbl_11_rodata_168C;
    if (!(temp_f1 > farg0)) {
        goto block_15;
    }
    return lbl_11_rodata_1690;
block_15:
    if (!(M2C_BITS_F32(fn_80061F84((u32) &arg_sp10, (u32) &arg_sp20, (u32) &arg_sp30, 0U, 0x20U, lbl_11_rodata_168C, temp_f1, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */))) > lbl_11_rodata_1680)) {
        goto block_17;
    }
    var_r29 = 0U;
block_17:
    if (var_r29 != 1U) {
        goto block_19;
    }
    return temp_f1;
block_19:
    return lbl_11_rodata_1690;
}
