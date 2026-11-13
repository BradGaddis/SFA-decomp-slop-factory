#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8003B898(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

extern "C" const f32 lbl_80387540;

extern "C" void fn_8004059C(u32 arg0, u32 arg1) {
    f32 temp_f0;
    f32 var_f2;

    if ((arg1 != 0) || (M2C_FIELD(arg0, f32 *, 0x130) < lbl_80387540)) {
        var_f2 = lbl_80387540;
        M2C_FIELD(arg0, f32 *, 0x130) = (f32) (M2C_FIELD(arg0, f32 *, 0x130) + M2C_FIELD(arg0, f32 *, 0x134));
        temp_f0 = M2C_FIELD(arg0, f32 *, 0x130);
        if (temp_f0 > var_f2) {

        } else {
            var_f2 = temp_f0;
        }
        M2C_FIELD(arg0, f32 *, 0x130) = var_f2;
        fn_8003B898(arg0 + 4, arg0 + 0xCC, arg0 + 0x68, M2C_FIELD(arg0, s32 *, 0x138), M2C_ERROR(/* Read from unset register $r7 */));
        fn_8003B898(arg0 + 0x10, arg0 + 0xD8, arg0 + 0x74, M2C_FIELD(arg0, s32 *, 0x138), M2C_ERROR(/* Read from unset register $r7 */));
        fn_8003B898(arg0 + 0x1C, arg0 + 0xE4, arg0 + 0x80, M2C_FIELD(arg0, s32 *, 0x138), M2C_ERROR(/* Read from unset register $r7 */));
        fn_8003B898(arg0 + 0x28, arg0 + 0xF0, arg0 + 0x8C, M2C_FIELD(arg0, s32 *, 0x138), M2C_ERROR(/* Read from unset register $r7 */));
        fn_8003B898(arg0 + 0x34, arg0 + 0xFC, arg0 + 0x98, M2C_FIELD(arg0, s32 *, 0x138), M2C_ERROR(/* Read from unset register $r7 */));
        fn_8003B898(arg0 + 0x40, arg0 + 0x108, arg0 + 0xA4, M2C_FIELD(arg0, s32 *, 0x138), M2C_ERROR(/* Read from unset register $r7 */));
        fn_8003B898(arg0 + 0x4C, arg0 + 0x114, arg0 + 0xB0, M2C_FIELD(arg0, s32 *, 0x138), M2C_ERROR(/* Read from unset register $r7 */));
        fn_8003B898(arg0 + 0x58, arg0 + 0x120, arg0 + 0xBC, M2C_FIELD(arg0, s32 *, 0x138), M2C_ERROR(/* Read from unset register $r7 */));
    }
}
