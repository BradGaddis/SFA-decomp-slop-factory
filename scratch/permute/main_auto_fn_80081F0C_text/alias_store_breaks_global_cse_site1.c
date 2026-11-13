#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8022C1E0;
extern const f32 lbl_803882D4;
extern const f32 lbl_80388338;

u32 fn_80081F0C(u32 arg0) {
    s16 temp_r31;
    s32 temp_r4;
    u32 temp_r28;
    u32 var_r3;
    u8 temp_r29;
    void *temp_r3;

    var_r3 = arg0;
    *((s32 *) &temp_r28) = var_r3;
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(var_r3, f32 *, 0x260) == lbl_803882D4) {
        M2C_FIELD(temp_r28, s8 *, 0x216) = 0;
        M2C_FIELD(temp_r28, s32 *, 0x100) = 0;
        M2C_FIELD(temp_r28, s32 *, 0x2D4) = 0;
        M2C_FIELD(temp_r28, s32 *, 0x2D4) = 0;
        M2C_FIELD(temp_r28, s8 *, 0x3A4) = 0;
        M2C_FIELD(temp_r28, f32 *, 0x148) = (f32) (M2C_FIELD(temp_r28, f32 *, 0x148) + M2C_FIELD(temp_r28, f32 *, 0x318));
        M2C_FIELD(temp_r28, f32 *, 0x14C) = (f32) (M2C_FIELD(temp_r28, f32 *, 0x14C) + M2C_FIELD(temp_r28, f32 *, 0x31C));
        M2C_FIELD(temp_r28, f32 *, 0x150) = (f32) (M2C_FIELD(temp_r28, f32 *, 0x150) + M2C_FIELD(temp_r28, f32 *, 0x320));
        temp_r29 = M2C_FIELD(temp_r28, u8 *, 0x200);
        temp_r3 = M2C_FIELD(temp_r28, void **, 0x32C);
        temp_r31 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(temp_r28, u8 *, 0x1FE) * 0xC)), s16 *, 8);
        if (!(temp_r31 != 1)) {
        return var_r3;
    }
        temp_r4 = (s8) temp_r29 + 0x21;
        if ((s16) M2C_FIELD(temp_r3, s16 *, 6) != temp_r4) {
        fn_80094B80((u32) temp_r3, (u32) temp_r4, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_80388338));
        if (temp_r31 == 0) {
        fn_80094B80(temp_r28 + 0x330, (s8) temp_r29 + 0x21, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_80388338));
        }
        }
        }
        var_r3 = 1;
        M2C_FIELD(temp_r28, s8 *, 0x1FE) = 1;
        M2C_FIELD(temp_r28, s8 *, 0x1FF) = 2;
}
