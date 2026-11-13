#include "types.h"

extern u8 *lbl_80386040;
extern u8 lbl_8038604C;
extern u8 lbl_8038604D;
extern const f32 lbl_80388E88;
extern f32 lbl_80388E8C;
extern const f32 lbl_80388E90;
extern f32 lbl_80388E94;

void fn_800A9A38(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    f32 temp_f1;
    u32 temp_r3;
    u32 temp_r6;
    u32 temp_ret;

    __typeof__(fn_800ACD5C()) __m2c_bw1;
    if ((s8) lbl_8038604C == 0) {
        goto block_12;
    }
    if ((s8) M2C_FIELD(lbl_80386040, u8 *, 0x77) == 0) {
        goto block_3;
    }
    return;
block_3:
    fn_801775E4();
    fn_8017703C(lbl_80388E88, lbl_80388E88, lbl_80388E90, lbl_80388E94, lbl_80388E88, lbl_80388E8C);
    fn_8015D1C4();
    __m2c_bw1 = (fn_800ACD5C());
    temp_f1 = (*( f32 *)(void *)&__m2c_bw1);
    if ((s8) !lbl_8038604D) {
        goto block_5;
    }
    fn_800AAEF0((u32) lbl_80386040, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
block_5:
    temp_r3 = M2C_FIELD(arg0, u32 *, 0x38);
    if (temp_r3 == 0) {
        goto block_11;
    }
    if ((void *) lbl_80386040 == NULL) {
        goto block_10;
    }
    temp_r6 = M2C_FIELD(lbl_80386040, u32 *, 0x120);
    if (temp_r6 < (u32) (M2C_FIELD(lbl_80386040, s32 *, 0x124) - 1)) {
        goto block_10;
    }
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (M2C_FIELD(lbl_80386040, f32 *, 0xA8) != (f32) (M2C_FIELD(M2C_FIELD((lbl_80386040 + (temp_r6 * 4)), void **, 0x130), s32 *, 0x14) - 2)) {
        goto block_10;
    }
    temp_ret = fn_80176098(lbl_80388E88, lbl_80388E88, lbl_80388E88, lbl_80388E88);
    fn_80176218(1U, (u32) (u64) temp_ret, (*( f32 *)(void *)&(temp_ret)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
    goto block_11;
block_10:
    fn_8003CA20(temp_r3);
block_11:
    fn_80177604();
block_12:
    return;
}