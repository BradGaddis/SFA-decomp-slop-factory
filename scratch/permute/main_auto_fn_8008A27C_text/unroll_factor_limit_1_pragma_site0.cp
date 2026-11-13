#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80016D70(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80070B80(M2C_UNK);
extern "C" M2C_UNK fn_80070C78(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8008ABB4();
extern "C" M2C_UNK fn_8008ABF4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80162610(M2C_UNK);

extern "C" const f32 lbl_80388478;
extern "C" f32 lbl_80388480;
extern "C" const f32 lbl_80388484;

extern "C" void fn_8008A27C(u32 arg0, f32 farg0, f32 farg1, f32 farg2) {
    f32 var_f31;
    u8 temp_r3;

    if (M2C_FIELD(arg0, s16 *, 0xF6) & 2) {
        fn_80070C78(arg0 + 0x13C, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
        if (M2C_ERROR(/* Read from unset register $f1 */) == lbl_80388478) {
            var_f31 = M2C_BITWISE(f32, fn_80070B80(M2C_ERROR(/* Read from unset register $f1 */)));
            if ((s8) M2C_FIELD(arg0, u8 *, 0xEC) != 0) {
                temp_r3 = M2C_FIELD(arg0, u8 *, 0xEB);
                if ((s8) temp_r3 > 0) {
                    var_f31 *= (f32) (s8) temp_r3 / lbl_80388480;
                }
            }
            if (var_f31 > lbl_80388484) {
                fn_80162610(1);
                if ((s8) M2C_FIELD(arg0, u8 *, 0xEA) > 0) {
                    fn_8008ABF4(arg0 + 0x11C, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */));
                }
                fn_80016D70((s32) M2C_FIELD(arg0, s16 *, 0xEE), arg0 + 0xF8, M2C_ERROR(/* Read from unset register $r5 */));
                if ((s8) M2C_FIELD(arg0, u8 *, 0xEA) > 0) {
                    fn_8008ABB4();
                }
            }
        }
    }
}
