#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8022C1E0;
extern const f32 lbl_803882D0;
extern const f32 lbl_803882D4;

u32 fn_80082808(u32 arg0) {
    s16 temp_r28_2;
    s16 temp_r28_3;
    s16 temp_r28_4;
    s16 temp_r30;
    s16 temp_r31;
    s16 temp_r4_2;
    s32 temp_r0;
    s32 temp_r4;
    s32 temp_r4_3;
    s32 var_r0;
    u32 temp_r6;
    u8 temp_r28;
    u8 temp_r31_2;
    void *temp_r3;
    void *temp_r3_2;
    void *var_r3;
    u8 *temp_r5;

    if (((s8) M2C_FIELD(arg0, u8 *, 0x1FC) == 0) || ((s8) M2C_FIELD(arg0, u8 *, 0x118) == 0)) {
        temp_r28 = M2C_FIELD(arg0, u8 *, 0x200);
        temp_r3 = M2C_FIELD(arg0, void **, 0x32C);
        temp_r31 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
        if (temp_r31 != 1) {
            temp_r4 = (s8) temp_r28 + 0x7D;
            if ((s16) M2C_FIELD(temp_r3, s16 *, 6) != temp_r4) {
                fn_80094D18((u32) temp_r3, (u32) temp_r4, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
                if (!temp_r31) {
                    fn_80094D18(arg0 + 0x330, (s8) temp_r28 + 0x7D, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
                }
            }
        }
        M2C_FIELD(arg0, u8 *, 0x1FE) = 1U;
        M2C_FIELD(arg0, s8 *, 0x1FF) = 8;
        M2C_FIELD(arg0, s8 *, 0x367) = 0;
        M2C_FIELD(arg0, s8 *, 0x215) = 0;
        M2C_FIELD(arg0, f32 *, 0x264) = (f32) lbl_803882D4;
        return 8U;
    }
    var_r3 = M2C_FIELD(arg0, void **, 0x32C);
    if ((s8) M2C_FIELD(var_r3, u8 *, 0x20) != 0) {
        temp_r4_2 = M2C_FIELD(var_r3, s16 *, 6);
        temp_r0 = temp_r4_2 - 0x8E;
        if ((temp_r0 >= 0) && (temp_r0 < 0x11)) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        if (var_r0 != 0) {
            M2C_FIELD(arg0, s8 *, 0x215) = 1;
            fn_80091A44((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), 0xCEU, 0U, (u32) *((u8 *)&lbl_8022C1E0 + 0x184 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FB) * 2)), arg0, lbl_803882D0, lbl_803882D4, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
            temp_r5 = (u8 *)&lbl_8022C1E0 + 0x178;
            var_r3 = M2C_FIELD(arg0, void **, 0x32C);
            temp_r6 = (s8) M2C_FIELD(arg0, u8 *, 0x1FB) * 2;
            temp_r30 = *(temp_r5 + temp_r6);
            temp_r28_2 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
            if ((temp_r28_2 != 1) && ((s16) M2C_FIELD(var_r3, s16 *, 6) != temp_r30)) {
                var_r3 = (void *) (fn_80094D18((u32) var_r3, (u32) temp_r30, (u32) temp_r5, temp_r6, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */)));
                if (temp_r28_2 == 0) {
                    return fn_80094D18(arg0 + 0x330, (u32) temp_r30, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
                }
            }
            /* Duplicate return node #30. Try simplifying control flow for better match */
            return (u32) var_r3;
        }
        if (temp_r4_2 == 0x14) {
            if ((s8) M2C_FIELD(var_r3, u8 *, 0x21) != 0) {
                var_r3 = (void *) (fn_80015AFC(0U));
                if ((int) var_r3 < 0x80) {
                    var_r3 = M2C_FIELD(arg0, void **, 0x32C);
                    temp_r28_3 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
                    if ((temp_r28_3 != 1) && ((s16) M2C_FIELD(var_r3, s16 *, 6) != 0x15)) {
                        var_r3 = (void *) (fn_80094D18((u32) var_r3, 0x15U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */)));
                        if (temp_r28_3 == 0) {
                            return fn_80094D18(arg0 + 0x330, 0x15U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
                        }
                    }
                }
            }
            /* Duplicate return node #30. Try simplifying control flow for better match */
            return (u32) var_r3;
        }
        if (temp_r4_2 == 0x15) {
            M2C_FIELD(arg0, f32 *, 0x264) = (f32) lbl_803882D4;
            temp_r31_2 = M2C_FIELD(arg0, u8 *, 0x200);
            temp_r3_2 = M2C_FIELD(arg0, void **, 0x32C);
            temp_r28_4 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
            if (temp_r28_4 != 1) {
                temp_r4_3 = (s8) temp_r31_2 + 0x7D;
                if ((s16) M2C_FIELD(temp_r3_2, s16 *, 6) != temp_r4_3) {
                    fn_80094D18((u32) temp_r3_2, (u32) temp_r4_3, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
                    if (temp_r28_4 == 0) {
                        fn_80094D18(arg0 + 0x330, (s8) temp_r31_2 + 0x7D, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
                    }
                }
            }
            var_r3 = (void *)8;
            M2C_FIELD(arg0, u8 *, 0x1FE) = 1U;
            M2C_FIELD(arg0, s8 *, 0x1FF) = 8;
            M2C_FIELD(arg0, s8 *, 0x367) = 0;
        }
        /* Duplicate return node #30. Try simplifying control flow for better match */
        return (u32) var_r3;
    }
    return (u32) var_r3;
}
