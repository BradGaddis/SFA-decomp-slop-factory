#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80094B80(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_8022C1E0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;

extern "C" void fn_80081DF4(u32 arg0) {
    s32 temp_r30;
    s32 temp_r4;
    s32 var_r4;
    u8 temp_r28;
    void *temp_r3;

    if ((s8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x32C), u8 *, 0x20) != 0) {
        var_r4 = 0x78;
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) {
            var_r4 = 0x1E;
        }
        M2C_FIELD(arg0, f32 *, 0x254) = (f32) var_r4;
        M2C_FIELD(arg0, s8 *, 0x216) = 0;
        temp_r28 = M2C_FIELD(arg0, u8 *, 0x200);
        temp_r3 = M2C_FIELD(arg0, void **, 0x32C);
        temp_r30 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
        if (temp_r30 != 1) {
            temp_r4 = (s8) temp_r28 + 0x21;
            if ((s16) M2C_FIELD(temp_r3, s16 *, 6) != temp_r4) {
                fn_80094B80((s32) temp_r3, temp_r4, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
                if (temp_r30 == 0) {
                    fn_80094B80(arg0 + 0x330, (s8) temp_r28 + 0x21, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
                }
            }
        }
        M2C_FIELD(arg0, u8 *, 0x1FE) = 1U;
        M2C_FIELD(arg0, s8 *, 0x1FF) = 2;
        M2C_FIELD(arg0, s8 *, 0x367) = 0;
    }
}
