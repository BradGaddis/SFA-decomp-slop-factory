#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FB050;
extern s32 lbl_80386920;
extern u32 lbl_80386A08;
extern u32 lbl_80386A20;

u32 fn_801750C4(u32 arg0, u32 arg1) {
    u32 temp_r30;
    s32 temp_r29;
    u32 b0;

    lbl_80386A20 = arg0;
    if (arg0 & ~0xFFFFFFE0) {
        OSReport(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        return -1U;
    }
    if (arg1 & 0x7F) {
        OSReport(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        return -1U;
    }
    lbl_80386A08 = arg1;
    M2C_FIELD(&lbl_802FB050, u32 *, 0x20) = arg0;
    M2C_FIELD(&lbl_802FB050, s32 *, 0x24) = 4;
    temp_r29 = arg0 + 0x40;
    temp_r30 = (u32) (arg1 - 0x40) >> 1U;
    fn_8018188C((s32) &lbl_802FB050, temp_r29, (s32) temp_r30);
    fn_8018188C((s32) ((u8 *)&lbl_802FB050 + 0x10), temp_r29 + temp_r30, (s32) temp_r30);
    lbl_80386920 = 0;
    fn_801752CC();
    lbl_80386920 = 1;
    fn_801752CC();
    fn_8017530C();
    return 0U;
}
