#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8021987C;
__declspec(section ".data") extern M2C_UNK lbl_803632C0;

u32 fn_801AA8C0(u32 arg0) {
    u16 s0;
    s32 temp_r3;
    u32 var_r30;

    if (((u32 (*)()) M2C_FIELD(&lbl_803632C0, u32 (**)(), 0x3C)) != NULL) {
        var_r30 = M2C_FIELD(&lbl_803632C0, u32 (**)(), 0x3C)();
    } else {
        if (((M2C_UNK (*)(s32)) M2C_FIELD(&lbl_803632C0, M2C_UNK (**)(s32), 0xD0)) != NULL) {
            M2C_FIELD(&lbl_803632C0, M2C_UNK (**)(s32), 0xD0)(M2C_FIELD(((u8 *)&lbl_803632C0 + 0xD0), s32 *, 4));
            if ((s32) M2C_FIELD(&lbl_803632C0, s32 *, 4) == 0) {
                M2C_FIELD(&lbl_803632C0, s32 *, 8) = 1;
            }
            M2C_FIELD(&lbl_803632C0, s32 *, 4) = (s32) (M2C_FIELD(&lbl_803632C0, s32 *, 4) + 1);
        }
        temp_r3 = M2C_FIELD(arg0, M2C_UNK *, 0);
        M2C_FIELD(arg0, M2C_UNK *, 0) = 1;
        var_r30 = (u32) ((1 - temp_r3) | (temp_r3 - 1)) >> 0x1FU;
        if (((M2C_UNK (*)(s32)) M2C_FIELD(&lbl_803632C0, M2C_UNK (**)(s32), 0xC8)) != NULL) {
            M2C_FIELD(&lbl_803632C0, s32 *, 4) = (s32) (M2C_FIELD(&lbl_803632C0, s32 *, 4) - 1);
            if ((s32) M2C_FIELD(&lbl_803632C0, s32 *, 4) == 0) {
                if ((s32) M2C_FIELD(&lbl_803632C0, s32 *, 8) != 1) {
                    fn_801AB4BC((u32) &lbl_8021987C, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                }
                M2C_FIELD(&lbl_803632C0, s32 *, 8) = 0;
            }
            M2C_FIELD(&lbl_803632C0, M2C_UNK (**)(s32), 0xC8)(M2C_FIELD(((u8 *)&lbl_803632C0 + 0xC8), s32 *, 4));
        }
    }
    return var_r30;
}
