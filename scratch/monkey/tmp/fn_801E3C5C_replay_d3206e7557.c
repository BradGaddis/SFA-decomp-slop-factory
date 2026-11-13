#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8021B678;
__declspec(section ".data") extern M2C_UNK lbl_8037F0B0;

void fn_801E3C5C(u32 arg0, u32 arg1) {
    u16 s0;
    u32 var_r4;
    u32 temp_r3;
    u32 b0;

    if (arg0 == 0) {
        goto block_2;
    }
    /* add `extern f32 fn_801E52E4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3 = fn_801E52E4((s32) arg0);
    M2C_FIELD(&lbl_8037F0B0, u32 *, 0xC) = arg0;
    M2C_FIELD(&lbl_8037F0B0, u32 *, 8) = temp_r3;
    goto block_3;
block_2:
    M2C_FIELD(&lbl_8037F0B0, u32 *, 0xC) = 0U;
    M2C_FIELD(&lbl_8037F0B0, u32 *, 8) = 0U;
block_3:
    if ((s32) arg1 == 0) {
        goto block_6;
    }
    *((u8 *)&lbl_8037F0B0 + 0x114 + (M2C_FIELD(&lbl_8037F0B0, s32 *, 0x110) * 4)) = arg1;
    if ((s32) M2C_FIELD(&lbl_8037F0B0, s32 *, 0x110) >= 0xF) {
        goto block_6;
    }
    M2C_FIELD(&lbl_8037F0B0, s32 *, 0x110) = (s32) (M2C_FIELD(&lbl_8037F0B0, s32 *, 0x110) + 1);
block_6:
    if ((s32) arg1 == 0xFF000F15) {
        goto block_25;
    }
    if ((s32) arg1 >= 0xFF000F15) {
        goto block_14;
    }
    if ((s32) arg1 == 0xFF00040C) {
        goto block_24;
    }
    if ((s32) arg1 >= 0xFF00040C) {
        goto block_12;
    }
    if ((s32) arg1 == 0xFF000408) {
        goto block_24;
    }
    goto block_27;
block_12:
    if ((s32) arg1 == 0xFF000C04) {
    goto block_27;
    }
    goto block_27;
block_14:
    if ((s32) arg1 == 0xFF000F1C) {
        goto block_24;
    }
    if ((s32) arg1 >= 0xFF000F1C) {
        goto block_19;
    }
    if ((s32) arg1 >= 0xFF000F19) {
        goto block_27;
    }
    if ((s32) arg1 >= 0xFF000F17) {
        goto block_23;
    }
    goto block_28;
block_19:
    if ((s32) arg1 >= -1) {
        goto block_27;
    }
    if ((s32) arg1 >= -3) {
        goto block_22;
    }
        goto block_26;
block_22:
    var_r4 = (u32) (u64) fn_801F7320((u32) ((u8 *)&lbl_8037F0B0 + 0x10), (u32) ((u8 *)&lbl_8021B678 + 0x9C), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_28;
block_23:
    var_r4 = (u32) (u64) fn_801F7320((u32) ((u8 *)&lbl_8037F0B0 + 0x10), (u32) ((u8 *)&lbl_8021B678 + 0xB0), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_28;
block_24:
    var_r4 = (u32) (u64) fn_801F7320((u32) ((u8 *)&lbl_8037F0B0 + 0x10), (u32) ((u8 *)&lbl_8021B678 + 0x110), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_27;
block_25:
    var_r4 = (u32) (u64) fn_801F7320((u32) ((u8 *)&lbl_8037F0B0 + 0x10), (u32) ((u8 *)&lbl_8021B678 + 0x164), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_28;
block_26:
    var_r4 = (u32) (u64) fn_801F7320((u32) ((u8 *)&lbl_8037F0B0 + 0x10), (u32) ((u8 *)&lbl_8021B678 + 0x1D4), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_28;
block_27:
    var_r4 = (u32) (u64) fn_801F7320((u32) ((u8 *)&lbl_8037F0B0 + 0x10), (u32) ((u8 *)&lbl_8021B678 + 0x258), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
block_28:
    fn_801E0538((s32) ((u8 *)&lbl_8037F0B0 + 0x10), (s32) var_r4);
    return;
}
