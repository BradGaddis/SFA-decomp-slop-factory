#pragma ppc_unroll_factor_limit 1
#include "types.h"

u64 fn_8015D214(s32);                               /* extern */
extern void *__restrict lbl_80385B10;
extern f32 lbl_80386EF8;
extern const f32 lbl_80386EFC;
extern volatile f32 lbl_80386F00;
extern volatile f32 lbl_80386F04;

void fn_8001FA30(u32 arg0) {
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f1;
    f32 temp_f31;
    f32 temp_f3;
    u32 temp_r4;
    u32 temp_ret;

    if ((M2C_FIELD(arg0, u8 *, 5) & 0x20) && ((s32) M2C_FIELD(arg0, s32 *, 0xA8) > 0)) {
        fn_80070C78(arg0 + 0x80, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
        temp_f1 = M2C_BITWISE(f32, fn_80070B80(M2C_ERROR(/* Read from unset register $f1 */)));
        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
        if (temp_f1 != lbl_80386EFC) {
            temp_f3 = M2C_FIELD(arg0, f32 *, 0xE8);
            if (temp_f3 > lbl_80386EFC) {
                temp_f31 = (lbl_80386F00 * temp_f3) + lbl_80386F00;
                sp8 = M2C_FIELD(arg0, f32 *, 0x70) - M2C_FIELD(lbl_80385B10, f32 *, 0x40);
                spC = M2C_FIELD(arg0, f32 *, 0x74) - M2C_FIELD(lbl_80385B10, f32 *, 0x44);
                sp10 = M2C_FIELD(arg0, f32 *, 0x78) - M2C_FIELD(lbl_80385B10, f32 *, 0x48);
                fn_80162610(1);
                temp_ret = fn_8016255C(0U, lbl_80386EFC, lbl_80386F04 * M2C_BITWISE(f32, fn_8015ECE4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))));
                fn_801625C0(temp_ret, (s32) (u32) (u64) temp_ret, M2C_ERROR(/* Read from unset register $r5 */));
            }
            temp_r4 = (u32) fn_8015D214(arg0 + 0x40);
            M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
            if (temp_f1 == lbl_80386EF8) {
                fn_80162108((u32) M2C_FIELD(arg0, s32 *, 0xA8));
            } else {
                fn_801621B0(M2C_FIELD(arg0, s32 *, 0xA8), (s32) temp_r4);
            }
            if (M2C_FIELD(arg0, f32 *, 0xE8) > lbl_80386EFC) {
                fn_8008ABB4();
                fn_80162610(0);
            }
        }
    }
}
