#include "types.h"
extern u32 sp40;

__declspec(section ".data") extern M2C_UNK lbl_8029BD9C;
extern s32 lbl_80385C18;
extern s32 lbl_80385C28;

u32 fn_8001915C(u32 arg0) {
    M2C_UNK sp8;
    M2C_UNK *var_r10;
    f32 temp_f1;
    s32 temp_r4;
    s32 temp_r5;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 var_ctr_2;
    s32 var_r31;
    s32 var_r3;
    s32 var_r8;
    u32 temp_r0;
    u32 var_ctr;
    void *__restrict temp_r9;
    void __restrict[0] temp_r9_2;
    void *__restrict temp_r9_3;
    u32 b0;

    if ((s32) lbl_80385C18 <= 0) {
        return -1U;
    }
    var_r31 = 0;
    temp_f1 = M2C_BITWISE(f32, fn_8001747C(M2C_BITWISE(f32, fn_8001A598(arg0, (u32) &sp8, (u32) &lbl_8029BD9C, M2C_ERROR(/* Read from unset register $r6 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    if (sp40 != 3) {
        var_r31 = -1;
        lbl_80385C28 = 0x20;
    }
    if (var_r31 != 0) {
        fn_8001A658(M2C_FIELD(&lbl_8029BD9C, u32 *, 0x18), (u32) (u64) fn_8001747C(temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
        if ((s32) lbl_80385C18 > 0) {
            temp_r4 = lbl_80385C18 - 1;
            var_r8 = 0;
            var_r10 = &lbl_8029BD9C;
            var_r3 = temp_r4;
            if ((temp_r4 > 0) != 0) {
                temp_r0 = (u32) temp_r4 >> 1U;
                var_ctr = temp_r0;
                if (temp_r0 != 0) {
                    do {
                        temp_r5 = (var_r8 + 1) * 0x1C;
                        temp_r6 = var_r8 + 2;
                        var_r8 += 2;
                        temp_r9 = (u8 *)&lbl_8029BD9C + temp_r5;
                        M2C_FIELD(var_r10, s32 *, 0) = (s32) M2C_FIELD(temp_r9, s32 *, 0);
                        M2C_FIELD(var_r10, s32 *, 4) = (s32) M2C_FIELD(temp_r9, s32 *, 4);
                        M2C_FIELD(var_r10, s32 *, 8) = (s32) M2C_FIELD(temp_r9, s32 *, 8);
                        M2C_FIELD(var_r10, s32 *, 0xC) = (s32) M2C_FIELD(temp_r9, s32 *, 0xC);
                        M2C_FIELD(var_r10, s32 *, 0x10) = (s32) M2C_FIELD(temp_r9, s32 *, 0x10);
                        M2C_FIELD(var_r10, s32 *, 0x14) = (s32) M2C_FIELD(temp_r9, s32 *, 0x14);
                        temp_r9_2 = (u8 *)&lbl_8029BD9C + (temp_r6 * 0x1C);
                        M2C_FIELD(var_r10, s32 *, 0x18) = (s32) M2C_FIELD(temp_r9, s32 *, 0x18);
                        M2C_FIELD(var_r10, s32 *, 0x1C) = (s32) M2C_FIELD(temp_r9_2, s32 *, 0);
                        M2C_FIELD(var_r10, s32 *, 0x20) = (s32) M2C_FIELD(temp_r9_2, s32 *, 4);
                        M2C_FIELD(var_r10, s32 *, 0x24) = (s32) M2C_FIELD(temp_r9_2, s32 *, 8);
                        M2C_FIELD(var_r10, s32 *, 0x28) = (s32) M2C_FIELD(temp_r9_2, s32 *, 0xC);
                        M2C_FIELD(var_r10, s32 *, 0x2C) = (s32) M2C_FIELD(temp_r9_2, s32 *, 0x10);
                        M2C_FIELD(var_r10, s32 *, 0x30) = (s32) M2C_FIELD(temp_r9_2, s32 *, 0x14);
                        M2C_FIELD(var_r10, s32 *, 0x34) = (s32) M2C_FIELD(temp_r9_2, s32 *, 0x18);
                        var_r10 += 0x38;
                        var_ctr -= 1;
                    } while (var_ctr != 0);
                    var_r3 &= 1;
                    if (var_r3 != 0) {
                        goto block_10;
                    }
                } else {
block_10:
                    var_ctr_2 = var_r3;
                    do {
                        temp_r6_2 = var_r8 + 1;
                        var_r8 += 1;
                        temp_r9_3 = (u8 *)&lbl_8029BD9C + (temp_r6_2 * 0x1C);
                        M2C_FIELD(var_r10, s32 *, 0) = (s32) M2C_FIELD(temp_r9_3, s32 *, 0);
                        M2C_FIELD(var_r10, s32 *, 4) = (s32) M2C_FIELD(temp_r9_3, s32 *, 4);
                        M2C_FIELD(var_r10, s32 *, 8) = (s32) M2C_FIELD(temp_r9_3, s32 *, 8);
                        M2C_FIELD(var_r10, s32 *, 0xC) = (s32) M2C_FIELD(temp_r9_3, s32 *, 0xC);
                        M2C_FIELD(var_r10, s32 *, 0x10) = (s32) M2C_FIELD(temp_r9_3, s32 *, 0x10);
                        M2C_FIELD(var_r10, s32 *, 0x14) = (s32) M2C_FIELD(temp_r9_3, s32 *, 0x14);
                        M2C_FIELD(var_r10, s32 *, 0x18) = (s32) M2C_FIELD(temp_r9_3, s32 *, 0x18);
                        var_r10 += 0x1C;
                        var_ctr_2 -= 1;
                    } while (var_ctr_2 != 0);
                }
            }
            lbl_80385C18 = temp_r4;
        }
    }
    return (u32) var_r31;
}
