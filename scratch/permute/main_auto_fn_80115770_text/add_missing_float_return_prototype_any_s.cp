#include "types.h"



extern "C" M2C_UNK M2C_BITS_F32(M2C_UNK);

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8015D1C4();
extern "C" M2C_UNK fn_8015D2A4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015D484(f32, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015D840(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015EAE8(void *, void *);
extern "C" M2C_UNK fn_8015F430();

extern "C" const f32 lbl_8038A580;
extern "C" f32 lbl_8038A584;
extern "C" const f32 lbl_8038A588;
extern "C" f32 lbl_8038A58C;
extern "C" const f32 lbl_8038A590;

extern "C" void fn_80115770(u32 arg0, u32 arg1, f32 farg0) {
    f32 var_f1;
    f32 var_f2;
    s32 temp_r30;
    s32 temp_r30_2;
    u32 temp_ret;

    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (farg0 != lbl_8038A580) {
        goto block_2;
    }
    M2C_FIELD(arg0, f32 *, 0) = (f32) M2C_FIELD(arg1, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 4) = (f32) M2C_FIELD(arg1, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 8) = (f32) M2C_FIELD(arg1, f32 *, 8);
    return;
block_2:
    var_f2 = (f32) (fn_8015F430() >> 0xC);
    if (!(var_f2 > lbl_8038A588)) {
        goto block_4;
    }
    var_f2 -= lbl_8038A584;
block_4:
    temp_r30 = (s32) (lbl_8038A58C * (var_f2 / lbl_8038A590));
    var_f1 = (f32) (fn_8015F430() >> 0xC);
    if (!(var_f1 > lbl_8038A588)) {
        goto block_6;
    }
    var_f1 -= lbl_8038A584;
block_6:
    temp_r30_2 = (s32) ((f32) (s32) (lbl_8038A58C * (var_f1 / lbl_8038A590)) * farg0);
    fn_8015D1C4();
    fn_8015D840(M2C_ERROR(/* Read from unset register $r3 */), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
    /* add `extern f32 fn_8015D484(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_8015D484((u32) (s32) ((f32) temp_r30 * farg0), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    fn_8015D2A4((u32) temp_r30_2, (u32) (u64) temp_ret, M2C_ERROR(/* Read from unset register $r5 */), M2C_BITS_F32(temp_ret), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    fn_8015EAE8((void *) arg0, (void *) arg1);
    return;
}
