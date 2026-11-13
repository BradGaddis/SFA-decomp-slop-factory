#include "types.h"

f32 fn_8015D214(s32);                               /* extern */
extern const f32 lbl_80389F54;
extern f32 lbl_80389F58;

void fn_8010555C(u32 arg0) {
    u16 s0;
    s32 sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    s32 var_r31;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 var_r3;
    void *__restrict temp_r31;
    u32 var_r4;

    sp8 = M2C_FIELD(arg0, s32 *, 0x80);
    spC = M2C_FIELD(arg0, s32 *, 0x84);
    sp10 = M2C_FIELD(arg0, s32 *, 0x88);
    temp_f1 = M2C_BITWISE(f32, fn_800FB058((u32) &sp8, M2C_FIELD(arg0, f32 *, 0x198)));
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (temp_f1 == M2C_FIELD(arg0, f32 *, 0x19C)) {
        var_r31 = 0;
    } else {
        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
        if (temp_f1 == M2C_FIELD(arg0, f32 *, 0x1A0)) {
            var_r31 = 1;
        } else {
            var_r31 = 2;
        }
    }
    fn_80019A1C(0U, (u32) (u64) fn_80019BE0(fn_8015D214(arg0 + 0x40), M2C_ERROR(/* Read from unset register $f2 */)), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */));
    fn_80019C50(arg0 + 0x1C0);
    fn_80019808(0U, arg0 + 0x1E8, arg0 + 0x1D0);
    temp_r31 = (void *)(arg0 + (var_r31 * 4));
    temp_ret = fn_80070990(M2C_FIELD(temp_r31, u32 *, 0x1A4), arg0 + 0x40, lbl_80389F54, M2C_ERROR(/* Read from unset register $f2 */));
    temp_f1_2 = M2C_BITWISE(f32, temp_ret);
    var_r3 = temp_ret;
    var_r4 = (u32) (u64) temp_ret;
    if (temp_f1_2 > lbl_80389F58) {
        temp_ret_2 = fn_800A22B4(M2C_FIELD(temp_r31, u32 *, 0x1A4), temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
        var_r3 = temp_ret_2;
        var_r4 = (u32) (u64) temp_ret_2;
    }
    fn_800198B8(var_r3, var_r4, M2C_ERROR(/* Read from unset register $r5 */));
    fn_80019B90();
}
