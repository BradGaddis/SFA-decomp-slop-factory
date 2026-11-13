#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" u32 fn_8003CB48(u32 arg0, u32 arg1) {
    M2C_UNK (*temp_r12_3)(void *);
    u32 (*temp_r12)(u32);
    u32 (*temp_r12_2)(u32);
    u32 var_r30;
    u32 var_r3;
    u8 temp_r29;
    u8 temp_r31;
    void __restrict[0] var_r30_2;

    var_r3 = arg0;
    var_r30 = var_r3;
    if (var_r30 != 0) {
        temp_r29 = M2C_FIELD(var_r30, u8 *, 0xD);
loop_2:
        temp_r12 = M2C_FIELD(var_r30, u32 (**)(u32), 0x20);
        if ((temp_r12 != NULL) && !(M2C_FIELD(var_r30, u16 *, 6) & 0x8000) && (arg1 == 0)) {
            var_r3 = temp_r12(var_r30);
        }
        temp_r12_2 = M2C_FIELD(var_r30, u32 (**)(u32), 0x24);
        if (temp_r12_2 != NULL) {
            var_r3 = temp_r12_2(var_r30);
        }
        if (M2C_FIELD(var_r30, u16 *, 6) & 0x4000) {
            var_r3 = var_r30;
            if ((var_r30 != 0) && ((u16) M2C_FIELD(var_r30, u16 *, 8) != 0)) {
                temp_r31 = M2C_FIELD(var_r30, u8 *, 0xD);
                var_r30_2 = M2C_FIELD(var_r30, void **, 0x18);
loop_15:
                if ((var_r30_2 != NULL) && ((s32) temp_r31 < (s32) M2C_FIELD(var_r30_2, u8 *, 0xD))) {
                    temp_r12_3 = M2C_FIELD(var_r30_2, M2C_UNK (**)(void *), 0x24);
                    if (temp_r12_3 != NULL) {
                        temp_r12_3(var_r30_2);
                    }
                    var_r3 = (u32) var_r30_2;
                    var_r30_2 = M2C_FIELD(var_r30_2, void **, 0x18);
                    goto loop_15;
                }
            }
            var_r30 = var_r3;
        }
        var_r30 = M2C_FIELD(var_r30, u32 *, 0x18);
        if ((var_r30 != 0) && ((s32) temp_r29 < (s32) M2C_FIELD(var_r30, u8 *, 0xD))) {
            goto loop_2;
        }
    }
    return var_r3;
}
