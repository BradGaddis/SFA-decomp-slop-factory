#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_13_bss_450;
__declspec(section ".data") extern M2C_UNK lbl_13_bss_460;
__declspec(section ".data") extern f32 lbl_13_rodata_188;
__declspec(section ".data") extern f64 lbl_13_rodata_198;
__declspec(section ".data") extern f32 lbl_13_rodata_1A4;
__declspec(section ".data") extern f32 lbl_13_rodata_1B0;
extern M2C_UNK lbl_802A3050;

f32 fn_13_2560(u32 arg0, u32 arg1, s32 arg2, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x40))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x30))

    u32 *var_r8;

    __typeof__(fn_800284DC(arg0, arg1, (u32) &arg_sp10, (u32) arg2)) __m2c_bw1;
    if (!(arg2 < 0)) {
        return lbl_13_rodata_1A4;
    }
        goto block_2;
        }
        if (arg2 < 0xA8) {
        goto block_3;
        }
        block_2:
        return lbl_13_rodata_188;
        block_3:
        var_r8 = M2C_FIELD(&lbl_13_bss_450, u32 **, 0);
        if (var_r8 == NULL) {
        goto block_6;
        }
        if ((u32) *var_r8 != (u32) M2C_FIELD(&lbl_13_bss_450, u32 *, 4)) {
        goto block_6;
        }
        goto block_7;
        block_6:
        var_r8 = NULL;
        block_7:
        if (var_r8 != NULL) {
        goto block_9;
block_9:
    fn_80030E34((u32) &arg_sp10, arg1, (u32) &lbl_13_bss_460, (u32) (var_r8 + 0x80), (f32) *(&lbl_802A3050 + (arg2 * 0x28)) / lbl_13_rodata_1B0, (f32) lbl_13_rodata_198, farg2, farg3, farg4, farg5);
    __m2c_bw1 = (fn_800284DC(arg0, arg1, (u32) &arg_sp10, (u32) arg2));
    return (*( f32 *)(void *)&__m2c_bw1);
}