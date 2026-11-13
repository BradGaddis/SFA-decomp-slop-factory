#include "types.h"

extern void fn_800F55E8();
__declspec(section ".data") extern M2C_UNK lbl_80215700;

u32 fn_800F54D4(u32 arg0) {
    M2C_UNK sp6C;
    M2C_UNK sp8;
    s32 temp_r29;
    s32 temp_r3;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 var_r30;
    u32 var_r3;

    if (arg0 == 0) {
        goto block_2;
    }
    return fn_8001A884((s32) arg0, (s32) ((u8 *)&lbl_80215700 + 0x120), 0x80000, (s32) &fn_800F55E8);
block_2:
    temp_ret = fn_80194654((u32) ((u8 *)&lbl_80215700 + 0x120), 1U, 0U, 3U, 0U);
    temp_r3 = temp_ret;
    if (temp_r3 >= 0) {
        goto block_4;
    }
    var_r3 = fn_801F7320((u32) &sp8, (u32) ((u8 *)&lbl_80215700 + 0xFC), (*( f32 *)(void *)&(temp_ret)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    var_r30 = 0;
    goto block_7;
block_4:
    temp_r29 = fn_801952E4(temp_r3);
    fn_80195374(temp_r3);
    temp_ret_2 = fn_8015FFD4(temp_r29);
    var_r30 = temp_ret_2;
    if (var_r30 != 0) {
        goto block_6;
    }
    var_r3 = fn_80194930((u32) temp_r3, (u32) (u64) fn_801F7320((u32) &sp6C, (u32) ((u8 *)&lbl_80215700 + 0x138), (*( f32 *)(void *)&(temp_ret_2)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)), M2C_ERROR(/* Read from unset register $r5 */));
    var_r30 = 0;
    goto block_7;
block_6:
    var_r3 = fn_80194930((u32) temp_r3, (u32) (u64) fn_801949DC((u32) temp_r3, var_r30, (u32) temp_r29, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */)), M2C_ERROR(/* Read from unset register $r5 */));
block_7:
    if (!var_r30) {
        goto block_9;
    }
    fn_800F562C(var_r30);
    var_r3 = fn_80160030((s32) var_r30);
block_9:
    return var_r3;
}
