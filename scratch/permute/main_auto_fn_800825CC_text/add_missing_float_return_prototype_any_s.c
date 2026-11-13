#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8022C1E0;
__declspec(section ".data") extern M2C_UNK lbl_8022C364;
extern const f32 lbl_803882D0;
extern const f32 lbl_803882D4;
extern const f32 lbl_80388338;

u32 fn_800825CC(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    s16 temp_r28_2;
    s16 temp_r28_3;
    s32 temp_r4;
    s32 temp_r30;
    u32 temp_r31;
    u32 var_r3;
    u8 temp_r0;
    u8 temp_r28;
    void *var_r3_2;

    var_r3 = arg0;
    temp_r31 = var_r3;
    if ((s8) M2C_FIELD(var_r3, u8 *, 0x1FC) == 0) {
        temp_r28 = M2C_FIELD(temp_r31, u8 *, 0x200);
        var_r3_2 = M2C_FIELD(temp_r31, void **, 0x32C);
        temp_r30 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(temp_r31, u8 *, 0x1FE) * 0xC)), s16 *, 8);
        if (temp_r30 != 1) {
            temp_r4 = (s8) temp_r28 + 0x7D;
            if ((s16) M2C_FIELD(var_r3_2, s16 *, 6) != temp_r4) {
                var_r3_2 = (void *)(fn_80094D18((u32) var_r3_2, (u32) temp_r4, arg2, arg3, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */)));
                if (temp_r30 == 0) {
                    var_r3_2 = (void *)(fn_80094D18(temp_r31 + 0x330, (s8) temp_r28 + 0x7D, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */)));
                }
            }
        }
        M2C_FIELD(temp_r31, u8 *, 0x1FE) = 1U;
        return (u32) var_r3_2;
    }
    if ((s32) M2C_FIELD(temp_r31, u8 *, 0x1FF) == 8) {
        M2C_FIELD(temp_r31, s8 *, 0x215) = 1;
        if ((s8) M2C_FIELD(temp_r31, u8 *, 0x350) != 0) {
            M2C_FIELD(temp_r31, u8 *, 0x1FE) = 0xDU;
            M2C_FIELD(temp_r31, u8 *, 0x1FF) = 0U;
            M2C_FIELD(temp_r31, s8 *, 0x367) = 1;
            if (fn_800217B4((s32) (s8) M2C_FIELD(temp_r31, u8 *, 0x1FA), 2) != 0) {
                fn_80091A44((u32) (s8) M2C_FIELD(temp_r31, u8 *, 0x1FA), 0xCCU, 0U, (u32) *((u8 *)&lbl_8022C364 + ((s8) M2C_FIELD(temp_r31, u8 *, 0x1FB) * 2)), temp_r31, lbl_803882D0, lbl_803882D4, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
                temp_r0 = M2C_FIELD(temp_r31, u8 *, 0x1FE);
                var_r3 = (u32) M2C_FIELD(temp_r31, void **, 0x32C);
                temp_r28_2 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) temp_r0 * 0xC)), s16 *, 8);
                if ((temp_r28_2 != 1) && ((s16) M2C_FIELD(var_r3, s16 *, 6) != 0x11)) {
                    var_r3 = fn_80094B80(var_r3, 0x11U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_80388338));
                    if (temp_r28_2 == 0) {
                        return fn_80094B80(temp_r31 + 0x330, 0x11U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_80388338));
                    }
                }
                /* Duplicate return node #17. Try simplifying control flow for better match */
                return var_r3;
            }
            fn_80091A44((u32) (s8) M2C_FIELD(temp_r31, u8 *, 0x1FA), 0xCDU, 0U, (u32) *((u8 *)&lbl_8022C364 + ((s8) M2C_FIELD(temp_r31, u8 *, 0x1FB) * 2)), temp_r31, lbl_803882D0, lbl_803882D4, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
            var_r3 = M2C_FIELD(temp_r31, u32 *, 0x32C);
            temp_r28_3 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(temp_r31, u8 *, 0x1FE) * 0xC)), s16 *, 8);
            if ((temp_r28_3 != 1) && ((s16) M2C_FIELD(var_r3, s16 *, 6) != 0x12)) {
                var_r3 = fn_80094B80(var_r3, 0x12U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_80388338));
                if (temp_r28_3 == 0) {
                    /* add `extern f32 fn_80094B80(s32);` at file scope if retail shows a bare `bl` with no conversion */
                    var_r3 = fn_80094B80(temp_r31 + 0x330, 0x12U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_80388338));
                }
            }
            /* Duplicate return node #17. Try simplifying control flow for better match */
            return var_r3;
        }
    }
    return var_r3;
}
