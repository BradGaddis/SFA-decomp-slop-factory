#include "types.h"
extern u32 fn_801275DC();

__declspec(section ".data") extern M2C_UNK lbl_80215B58;
__declspec(section ".data") extern M2C_UNK lbl_80260458;
extern u8 lbl_80386148;

u32 fn_801274EC(u32 arg0) {
    s32 temp_r30;
    s32 var_r3;
    void *temp_r31;
    u32 b0;

    if ((u32) M2C_FIELD(&lbl_80260458, u32 *, 0) != 0U) {
        fn_80160030((s32) M2C_FIELD(&lbl_80260458, u32 *, 0));
        M2C_FIELD(&lbl_80260458, u32 *, 0) = 0U;
        M2C_FIELD(&lbl_80260458, s32 *, 0xC) = 0;
        M2C_FIELD(&lbl_80260458, s32 *, 0x10) = 0;
    }
    temp_r31 = (u8 *)&lbl_80260458 + 0x14;
    fn_801F7320((u32) temp_r31, (u32) &lbl_80215B58, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    if ((s8) lbl_80386148 != 0) {
        var_r3 = fn_800C54D8();
    } else {
        var_r3 = fn_80057E34(temp_r31);
    }
    temp_r30 = (var_r3 + 0x1F) & 0xFFFFFFE0;
    if (temp_r30 != 0) {
        var_r3 = fn_8015FFD4(temp_r30);
        if ((u32) var_r3 != 0U) {
            M2C_FIELD(&lbl_80260458, u32 *, 0) = (u32) var_r3;
            if ((s8) lbl_80386148 != 0) {
                return fn_800C53EC(var_r3, (s32) fn_801275DC);
            }
            var_r3 = fn_8001A884(var_r3, (s32) temp_r31, temp_r30, (s32) fn_801275DC);
            /* Duplicate return node #10. Try simplifying control flow for better match */
            return (u32) var_r3;
        }
    }
    return (u32) var_r3;
}
