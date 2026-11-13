#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern u8 *lbl_80386040;
extern u8 lbl_8038604C;
extern u8 lbl_8038604D;
extern const f32 lbl_80388E88;
extern f32 lbl_80388E8C;
extern const f32 lbl_80388E90;
extern f32 lbl_80388E94;
extern const f32 lbl_80388EA0;
extern f32 lbl_80388EA4;
extern const f32 lbl_80388EA8;

void fn_800A9C90(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    u8 sp_frame[32] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x10))
#define arg_sp10 (*(f32 *)(sp_frame + 0x0))
#define arg_sp14 (*(f32 *)(sp_frame + 0x4))
#define arg_sp18 (*(f32 *)(sp_frame + 0x8))
#define arg_sp20 (*(f32 *)(sp_frame + 0x10))
#define arg_sp24 (*(f32 *)(sp_frame + 0x14))
#define arg_sp28 (*(f32 *)(sp_frame + 0x18))
#define arg_sp2C (*(M2C_UNK *)(sp_frame + 0x1C))
#define arg_sp38 (*(f32 *)(sp_frame + 0x28))
#define arg_sp3C (*(f32 *)(sp_frame + 0x2C))
#define arg_sp40 (*(f32 *)(sp_frame + 0x30))

    f32 temp_f1;
    u32 temp_r5;
    u32 temp_ret;

    __typeof__(fn_800ACD5C()) __m2c_bw1;
    if ((s8) lbl_8038604C == 0) {
        goto block_12;
    }
    temp_r5 = M2C_FIELD(lbl_80386040, u32 *, 0x120);
    if (temp_r5 < (u32) (M2C_FIELD(lbl_80386040, s32 *, 0x124) - 1)) {
        goto block_3;
    }
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (M2C_FIELD(lbl_80386040, f32 *, 0xA8) == (f32) (M2C_FIELD(M2C_FIELD((lbl_80386040 + (temp_r5 * 4)), void **, 0x130), s32 *, 0x14) - 4)) {
        goto block_12;
    }
block_3:
    if ((s8) M2C_FIELD(arg0, u8 *, 0x76) == 0) {
        goto block_5;
    }
    fn_8017703C(lbl_80388E88, lbl_80388E88, lbl_80388E90, lbl_80388E94, lbl_80388E88, lbl_80388E8C);
    fn_80180218(0x1C71U, lbl_80388EA0, lbl_80388EA4, lbl_80388EA8, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
block_5:
    if ((s8) M2C_FIELD(arg0, u8 *, 0x77) != 0) {
        goto block_12;
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0x76) == 0) {
        goto block_10;
    }
    fn_8015CD34();
    fn_8015D1C4();
    __m2c_bw1 = (fn_800ACD5C());
    temp_f1 = (*( f32 *)(void *)&__m2c_bw1);
    if ((s8) lbl_8038604D == 0) {
        goto block_9;
    }
    fn_800AAEF0(arg0, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
block_9:
    fn_8015CD98();
block_10:
    temp_ret = fn_80177EC8(0, (s32) (u32) (u64) fn_80177E7C(0, (s32) (u32) (u64) fn_8008C92C((u32) &arg_sp2C, (u32) &arg_sp38, (u32) &arg_sp20, (u32) &arg_sp10, arg0, 0x40U, 0U, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */)), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */)), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */));
    fn_80177F38(temp_ret, (s32) (u32) (u64) temp_ret, M2C_ERROR(/* Read from unset register $r5 */));
    if ((s8) M2C_FIELD(lbl_80386040, u8 *, 0x77) != 0) {
        goto block_12;
    }
    fn_8015CD34();
    fn_8015D1C4();
    fn_800ACA60();
    fn_8015CD98();
block_12:
    return;
}
