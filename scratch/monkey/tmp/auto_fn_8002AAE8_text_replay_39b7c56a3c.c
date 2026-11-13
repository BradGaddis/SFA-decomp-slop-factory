#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80223480;
extern const f32 lbl_803871E8;

u32 fn_8002AAE8(u32 arg0, u32 arg1, f32 farg0) {
    u8 sp_frame[52] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s32 *)(sp_frame - 0x10))
#define arg_sp14 (*(M2C_UNK *)(sp_frame - 0xC))
#define arg_sp20 (*(M2C_UNK *)(sp_frame + 0x0))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x10))
#define arg_sp34 (*(s16 *)(sp_frame + 0x14))
#define arg_sp60 (*(s32* *)(sp_frame + 0x40))

    f32 temp_f1;
    f32 temp_f1_2;

    f32 __m2c_bw1;
    f32 __m2c_bw2;
    __m2c_bw1 = (fn_80066520(arg1, (u32) &arg_sp30, M2C_ERROR(/* Read from unset register $r5 */), 0x40CU, farg0));
    temp_f1 = (*( f32 *)(void *)&__m2c_bw1);
    if (!(temp_f1 < (M2C_FIELD(arg1, f32 *, 4) - farg0))) {
        goto block_7;
    }
    M2C_FIELD(arg0, s32 **, 0) = NULL;
    if (arg_sp34 != 0x1F) {
        goto block_6;
    }
    if (!((M2C_FIELD(arg1, f32 *, 4) - temp_f1) < lbl_803871E8)) {
        goto block_6;
    }
    return 0x1FU;
block_6:
    return 0U;
block_7:
    if (arg_sp60 != NULL) {
        goto block_11;
    }
    M2C_FIELD(arg0, s32 **, 0) = NULL;
    return (u32) arg_sp34;
block_11:
    fn_8015D214(arg_sp60 + 0x40);
    fn_8015EAE8(&arg_sp20, &lbl_80223480);
    __m2c_bw2 = (fn_800319F0((u32) &arg_sp14, (u32) &arg_sp10, (u32) &arg_sp20, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
    temp_f1_2 = (*( f32 *)(void *)&__m2c_bw2);
    M2C_FIELD(arg0, s32 *, 0x1C) = arg_sp10;
    fn_8015DE64(temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    fn_8015EA1C(arg0 + 0x10, (void *) arg1, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */), M2C_ERROR(/* Unable to find stack arg 0x0 in block */), M2C_ERROR(/* Unable to find stack arg 0x4 in block */), M2C_ERROR(/* Unable to find stack arg 0x8 in block */));
    M2C_FIELD(arg0, s32 **, 0) = arg_sp60;
    if (arg_sp60 == NULL) {
        goto block_13;
    }
    M2C_FIELD(arg0, s32 *, 4) = (s32) *arg_sp60;
block_13:
    return (u32) arg_sp34;
}