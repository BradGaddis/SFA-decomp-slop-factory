#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern M2C_UNK fn_11_3E04C(); /* extern */
extern M2C_UNK fn_11_3E3D4();                              /* extern */
extern M2C_UNK fn_11_3E41C();                              /* extern */
extern M2C_UNK fn_80011CCC();                /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_1080;
__declspec(section ".data") extern f32 lbl_11_rodata_109C;
__declspec(section ".data") extern f32 lbl_11_rodata_10F0;
__declspec(section ".data") extern f32 lbl_11_rodata_10F4;

void fn_11_2161C(u8 *arg0) {
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))

    s32 temp_r30;
    u32 temp_ret_5;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 temp_ret;

    temp_r30 = M2C_FIELD(arg0, s32 *, 0x1AC) + 0x38;
    if (lbl_11_rodata_1080 == M2C_FIELD(arg0, f32 *, 0x128)) {
        goto block_2;
    }
    fn_11_3E3D4();
block_2:
    if ((u32) M2C_FIELD(arg0, u32 *, 0x1B0) == 0U) {
        goto block_4;
    }
    fn_11_3E41C();
block_4:
    fn_11_3E04C(arg0, M2C_FIELD(arg0, s16 *, 0xF4), temp_r30, 0, 0, 0);
    fn_80011CCC(&arg_sp10, M2C_FIELD(arg0, s32 *, 0x1AC) + 0x1E8);
    fn_8015D214((s32) (arg0 + 0x40));
    temp_ret = fn_8015D974(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */));
    fn_801621B0(0x881, (s32) (u32) (u64) fn_8015D484(-0x4000U, (u32) (u64) temp_ret, M2C_ERROR(/* Read from unset register $r5 */), (*( f32 *)(void *)&(temp_ret)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    fn_80011CCC(&arg_sp10, M2C_FIELD(arg0, s32 *, 0x1AC) + 0x1B8);
    fn_8015D214((s32) (arg0 + 0x40));
    fn_8015D974(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */));
    fn_8015D840((s32) &lbl_11_rodata_109C, (s32) &lbl_11_rodata_10F4, (s32) &lbl_11_rodata_10F0);
    temp_ret_2 = fn_8015D2A4(0x4000U, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    fn_801621B0(0x882, (s32) (u32) (u64) fn_8015D484(-0x4000U, (u32) (u64) temp_ret_2, M2C_ERROR(/* Read from unset register $r5 */), (*( f32 *)(void *)&(temp_ret_2)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    fn_80011CCC(&arg_sp10, M2C_FIELD(arg0, s32 *, 0x1AC) + 0x2A8);
    fn_8015D214((s32) (arg0 + 0x40));
    temp_ret_3 = fn_8015D974(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */));
    temp_ret_4 = fn_8015D2A4(0x8000U, (u32) (u64) temp_ret_3, M2C_ERROR(/* Read from unset register $r5 */), (*( f32 *)(void *)&(temp_ret_3)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    fn_801621B0(0x87F, (s32) (u32) (u64) fn_8015D484(-0x4000U, (u32) (u64) temp_ret_4, M2C_ERROR(/* Read from unset register $r5 */), (*( f32 *)(void *)&(temp_ret_4)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    fn_80011CCC(&arg_sp10, M2C_FIELD(arg0, s32 *, 0x1AC) + 0x278);
    fn_8015D214((s32) (arg0 + 0x40));
    fn_8015D974(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */));
    fn_8015D840((s32) &lbl_11_rodata_109C, (s32) &lbl_11_rodata_10F4, (s32) &lbl_11_rodata_10F0);
    temp_ret_5 = fn_8015D2A4(-0x4000U, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    fn_801621B0(0x880, (s32) (u32) (u64) fn_8015D484(-0x4000U, (u32) (u64) temp_ret_5, M2C_ERROR(/* Read from unset register $r5 */), (*( f32 *)(void *)&(temp_ret_5)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    return;
}
