#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80070B80(M2C_UNK);
extern "C" M2C_UNK fn_80070C78(void *, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015CD34();
extern "C" M2C_UNK fn_8015CD98();
extern "C" M2C_UNK fn_8015D214(M2C_UNK);
extern "C" M2C_UNK fn_8015D484(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015D840(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015D8DC(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801621B0(M2C_UNK, M2C_UNK);

extern "C" f32 lbl_8038A5D8;
extern "C" f32 lbl_8038A5E8;

extern "C" u32 fn_801184EC(u32 arg0, f32 farg0, f32 farg1, f32 farg2) {
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))

    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f31;
    f32 var_f30;
    s32 var_r31;
    u32 temp_r29;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 var_r30;
    u32 var_r3;
    u32 var_r4;

    var_r3 = arg0;
    temp_r29 = var_r3;
    var_r30 = 0;
    if ((s32) M2C_FIELD(var_r3, u8 *, 0xEC) != 1) {
        goto block_9;
    }
    arg_sp10 = M2C_FIELD(temp_r29, f32 *, 0x1B0);
    arg_sp14 = M2C_FIELD(temp_r29, f32 *, 0x1B4);
    arg_sp18 = M2C_FIELD(temp_r29, f32 *, 0x1B8);
    fn_80070C78(&arg_sp10, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
    temp_ret = fn_80070B80(M2C_ERROR(/* Read from unset register $f1 */));
    temp_f1 = (*( f32 *)(void *)&(temp_ret));
    var_r3 = temp_ret;
    var_r4 = (u32) (u64) temp_ret;
    temp_f0 = M2C_FIELD(temp_r29, f32 *, 0x1CC);
    var_f30 = temp_f1;
    if (!(temp_f0 < temp_f1)) {
        goto block_3;
    }
    var_f30 = temp_f0;
block_3:
    if (!(var_f30 > lbl_8038A5D8)) {
        goto block_6;
    }
    fn_8015D214(temp_r29 + 0x180);
    fn_8015D840(M2C_ERROR(/* Read from unset register $r3 */), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
    fn_801621B0(0x26C, M2C_ERROR(/* Read from unset register $r4 */));
    var_r31 = 0;
    temp_f31 = lbl_8038A5E8;
loop_5:
    fn_8015CD34();
    fn_8015D840(M2C_ERROR(/* Read from unset register $r3 */), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
    temp_ret_2 = fn_801621B0(0x268, M2C_ERROR(/* Read from unset register $r4 */));
    fn_8015D840(temp_ret_2, (s32) (u32) (u64) temp_ret_2, M2C_ERROR(/* Read from unset register $r5 */));
    fn_801621B0(0x264, M2C_ERROR(/* Read from unset register $r4 */));
    fn_8015CD98();
    var_r30 += 0x4000;
    temp_ret_3 = fn_8015D484(var_r30, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    var_r3 = temp_ret_3;
    var_r4 = (u32) (u64) temp_ret_3;
    var_r31 += 1;
    if (var_r31 < 4) {
        goto loop_5;
    }
block_6:
    if ((M2C_FIELD & 0xFF)(temp_r29, u8 *, 0xE1) != 1) {
        goto block_9;
    }
    fn_80070C78( (void *)(M2C_UNK)(temp_r29 + 0x80) , (s32) var_r4, M2C_ERROR(/* Read from unset register $r5 */));
    temp_ret_4 = fn_80070B80(M2C_ERROR(/* Read from unset register $f1 */));
    var_r3 = temp_ret_4;
    if (lbl_8038A5D8 == (*( f32 *)(void *)&(temp_ret_4))) {
        goto block_9;
    }
    fn_8015D214(temp_r29 + 0x40);
    fn_8015D840(M2C_ERROR(/* Read from unset register $r3 */), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
    fn_8015D8DC(M2C_ERROR(/* Read from unset register $r3 */), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
    var_r3 = fn_801621B0(0x5CD, M2C_ERROR(/* Read from unset register $r4 */));
block_9:
    return var_r3;
}
