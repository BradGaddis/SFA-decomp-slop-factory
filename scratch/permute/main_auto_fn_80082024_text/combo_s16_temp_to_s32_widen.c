#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8022C1E0;
extern const f32 lbl_803882D0;
extern const f32 lbl_803882D4;

void fn_80082024(u32 arg0) {
    s32 temp_r30;
    s32 temp_r4;
    u8 temp_r28;
    void *temp_r3;

    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0x260) == lbl_803882D4) {
        M2C_FIELD(arg0, s8 *, 0x215) = 0;
        if (fn_80032A8C(arg0, M2C_FIELD(arg0, u32 *, 0x100)) == 0) {
            M2C_FIELD(arg0, u16 *, 0xEA) = (u16) M2C_FIELD(M2C_FIELD(arg0, u32 *, 0x100), u16 *, 0xEA);
            M2C_FIELD(arg0, u16 *, 0xEC) = (u16) M2C_FIELD(M2C_FIELD(arg0, u32 *, 0x100), u16 *, 0xEC);
            M2C_FIELD(arg0, s32 *, 0x2D4) = 0;
            M2C_FIELD(arg0, s32 *, 0x2D4) = 0;
            M2C_FIELD(arg0, s8 *, 0x3A4) = 0;
            M2C_FIELD(arg0, f32 *, 0x148) = (f32) (M2C_FIELD(arg0, f32 *, 0x148) + M2C_FIELD(arg0, f32 *, 0x318));
            M2C_FIELD(arg0, f32 *, 0x14C) = (f32) (M2C_FIELD(arg0, f32 *, 0x14C) + M2C_FIELD(arg0, f32 *, 0x31C));
            M2C_FIELD(arg0, f32 *, 0x150) = (f32) (M2C_FIELD(arg0, f32 *, 0x150) + M2C_FIELD(arg0, f32 *, 0x320));
            fn_800790F4((void *) arg0, (s32) M2C_FIELD(arg0, u32 *, 0x100));
            fn_80091A44((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), 0x9DU, 0U, 0U, 0U, lbl_803882D0, lbl_803882D4, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
            return;
        }
        M2C_FIELD(arg0, u32 *, 0x100) = 0U;
        M2C_FIELD(arg0, s32 *, 0x2D4) = 0;
        M2C_FIELD(arg0, s32 *, 0x2D4) = 0;
        M2C_FIELD(arg0, s8 *, 0x3A4) = 0;
        M2C_FIELD(arg0, f32 *, 0x148) = (f32) (M2C_FIELD(arg0, f32 *, 0x148) + M2C_FIELD(arg0, f32 *, 0x318));
        M2C_FIELD(arg0, f32 *, 0x14C) = (f32) (M2C_FIELD(arg0, f32 *, 0x14C) + M2C_FIELD(arg0, f32 *, 0x31C));
        M2C_FIELD(arg0, f32 *, 0x150) = (f32) (M2C_FIELD(arg0, f32 *, 0x150) + M2C_FIELD(arg0, f32 *, 0x320));
        M2C_FIELD(arg0, s8 *, 0x216) = 0;
        temp_r28 = M2C_FIELD(arg0, u8 *, 0x200);
        temp_r3 = M2C_FIELD(arg0, void **, 0x32C);
        temp_r30 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
        if (temp_r30 != 1) {
            temp_r4 = (s8) temp_r28 + 0x7D;
            if ((s16) M2C_FIELD(temp_r3, s16 *, 6) != temp_r4) {
                fn_80094D18((s32) temp_r3, temp_r4, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
                if (temp_r30 == 0) {
                    fn_80094D18(arg0 + 0x330, (s8) temp_r28 + 0x7D, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
                }
            }
        }
        M2C_FIELD(arg0, u8 *, 0x1FE) = 1U;
        M2C_FIELD(arg0, s8 *, 0x1FF) = 2;
        M2C_FIELD(arg0, s8 *, 0x367) = 0;
    }
}