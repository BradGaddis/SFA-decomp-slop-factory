#include "types.h"

u32 fn_8017F250(u32 arg0) {
    M2C_UNK *sp14;
    M2C_UNK *sp10;
    M2C_UNK *spC;
    M2C_UNK *sp8;
    M2C_UNK *temp_r5;
    M2C_UNK *var_r6;

    var_r6 = M2C_FIELD(arg0, M2C_UNK **, 0x44);
    sp14 = var_r6;
    sp10 = var_r6;
    if ((u32) M2C_FIELD(arg0, u32 *, 0x88) == (u32) M2C_FIELD(arg0, u32 *, 0x84)) {

    } else {
        var_r6 = M2C_FIELD(arg0, M2C_UNK **, 4);
        *M2C_FIELD(var_r6, M2C_UNK **, 4) = (int)(M2C_FIELD(var_r6, M2C_UNK **, 0));
        M2C_FIELD(M2C_FIELD(var_r6, M2C_UNK **, 0), M2C_UNK **, 4) = (M2C_UNK *) M2C_FIELD(var_r6, M2C_UNK **, 4);
        M2C_FIELD(arg0, u32 *, 0x88) = (u32) (M2C_FIELD(arg0, u32 *, 0x88) + 1);
    }
    if (!(var_r6 != NULL)) {
            return 0U;
        }
            M2C_FIELD(var_r6, s32 *, 0xC) = (s32) M2C_FIELD(M2C_ERROR(/* Read from unset register $r5 */), s32 *, 4);
            M2C_FIELD(var_r6, s32 *, 0x10) = (s32) M2C_FIELD(M2C_ERROR(/* Read from unset register $r5 */), s32 *, 8);
            M2C_FIELD(var_r6, u16 *, 0x14) = (u16) M2C_FIELD(M2C_ERROR(/* Read from unset register $r5 */), u16 *, 0xC);
            M2C_FIELD(var_r6, u16 *, 0x16) = (u16) M2C_FIELD(M2C_ERROR(/* Read from unset register $r5 */), u16 *, 0xE);
            M2C_FIELD(var_r6, s32 *, 0x18) = (s32) M2C_FIELD(M2C_ERROR(/* Read from unset register $r5 */), s32 *, 0x10);
            M2C_FIELD(var_r6, s32 *, 0x1C) = (s32) M2C_FIELD(M2C_ERROR(/* Read from unset register $r5 */), s32 *, 0x14);
            M2C_FIELD(var_r6, s32 *, 0x20) = (s32) M2C_FIELD(M2C_ERROR(/* Read from unset register $r5 */), s32 *, 0x18);
            M2C_FIELD(var_r6, s32 *, 0x24) = (s32) M2C_FIELD(M2C_ERROR(/* Read from unset register $r5 */), s32 *, 0x1C);
            M2C_FIELD(var_r6, s16 *, 0x28) = (s16) M2C_FIELD(M2C_ERROR(/* Read from unset register $r5 */), s16 *, 0x20);
            M2C_FIELD(var_r6, u16 *, 0x2A) = (u16) M2C_FIELD(M2C_ERROR(/* Read from unset register $r5 */), u16 *, 0x22);
            M2C_FIELD(var_r6, s32 *, 0x2C) = (s32) M2C_FIELD(M2C_ERROR(/* Read from unset register $r5 */), s32 *, 0x24);
            M2C_FIELD(var_r6, s32 *, 0x30) = (s32) M2C_FIELD(M2C_ERROR(/* Read from unset register $r5 */), s32 *, 0x28);
            M2C_FIELD(var_r6, s32 *, 0x34) = (s32) M2C_FIELD(M2C_ERROR(/* Read from unset register $r5 */), s32 *, 0x2C);
            M2C_FIELD(var_r6, s32 *, 0x38) = (s32) M2C_FIELD(M2C_ERROR(/* Read from unset register $r5 */), s32 *, 0x30);
            M2C_FIELD(var_r6, s32 *, 0x3C) = (s32) M2C_FIELD(M2C_ERROR(/* Read from unset register $r5 */), s32 *, 0x34);
            M2C_FIELD(var_r6, M2C_UNK **, 0) = sp10;
            M2C_FIELD(var_r6, M2C_UNK **, 4) = (M2C_UNK *) M2C_FIELD(sp10, M2C_UNK **, 4);
            *M2C_FIELD(sp10, M2C_UNK **, 4) = (int)(var_r6);
            M2C_FIELD(sp10, M2C_UNK **, 4) = var_r6;
            } else {
            var_r6 = (int *)(arg0 + 0x44);
            }
            sp8 = var_r6;
            if (fn_8017EE04(arg0 + 0x90, M2C_ERROR(/* Read from unset register $r4 */), (u32) (var_r6 + 8)) == 0) {
            spC = sp8;
            if ((u32) M2C_FIELD(arg0, u32 *, 0x88) != 0U) {
            *M2C_FIELD(sp8, M2C_UNK **, 4) = (int)(M2C_FIELD(sp8, M2C_UNK **, 0));
            M2C_FIELD(M2C_FIELD(sp8, M2C_UNK **, 0), M2C_UNK **, 4) = (M2C_UNK *) M2C_FIELD(sp8, M2C_UNK **, 4);
            temp_r5 = M2C_FIELD(arg0, M2C_UNK **, 4);
            M2C_FIELD(sp8, M2C_UNK **, 0) = temp_r5;
            M2C_FIELD(sp8, M2C_UNK **, 4) = (M2C_UNK *) M2C_FIELD(temp_r5, M2C_UNK **, 4);
            *M2C_FIELD(temp_r5, M2C_UNK **, 4) = (int)(sp8);
            M2C_FIELD(temp_r5, M2C_UNK **, 4) = sp8;
            M2C_FIELD(arg0, u32 *, 0x88) = (u32) (M2C_FIELD(arg0, u32 *, 0x88) - 1);
    }
    return (u32) (sp8 + 8);
}
