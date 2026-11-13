#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80225920;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern u8 lbl_80385C90;
extern const f32 lbl_80387358;
extern const f32 lbl_8038735C;

u32 fn_800324F8(u32 arg0, u32 arg1) {
    s16 temp_r4;
    s16 temp_r4_2;
    s16 temp_r4_3;
    s32 var_r0;
    u8 var_r6;
    u8 var_r6_2;
    u8 var_r6_3;
    void *var_r31;

    if ((s32) arg1 >= 0) {
        goto block_2;
    }
    return 0U;
block_2:
    var_r31 = M2C_FIELD(arg0, void **, 0xF0);
    if (var_r31 != NULL) {
        goto block_4;
    }
    var_r0 = -1;
    goto block_9;
block_4:
    if ((u32) (M2C_FIELD(var_r31, s32 *, 0) + 0x10000) != 0xFFFF) {
        goto block_6;
    }
    var_r0 = -1;
    goto block_9;
block_6:
    if ((u32) M2C_FIELD(var_r31, u32 *, 0xF0) == arg0) {
        goto block_8;
    }
    var_r0 = -2;
    goto block_9;
block_8:
    var_r0 = 0;
block_9:
    if (var_r0 == 0) {
        goto block_11;
    }
    var_r31 = NULL;
block_11:
    if (var_r31 == NULL) {
        goto block_13;
    }
    if ((u8) M2C_FIELD(var_r31, u8 *, 4) == 5) {
        goto block_14;
    }
block_13:
    return 0U;
block_14:
    if ((s32) arg1 == 0xF) {
        goto block_34;
    }
    if ((s32) arg1 >= 0xF) {
        goto block_18;
    }
    if ((s32) arg1 >= 0xE) {
        goto block_20;
    }
    goto block_62;
block_18:
    if ((s32) arg1 >= 0x11) {
        goto block_62;
    }
    goto block_48;
block_20:
    var_r6 = 1;
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
        goto block_22;
    }
    var_r6 = lbl_80385C90;
block_22:
    if ((s32) arg1 == 0xF) {
        goto block_29;
    }
    if ((s32) arg1 >= 0xF) {
        goto block_26;
    }
    if ((s32) arg1 >= 0xE) {
        goto block_28;
    }
    goto block_31;
block_26:
    if ((s32) arg1 >= 0x11) {
        goto block_31;
    }
    goto block_30;
block_28:
    M2C_FIELD(arg0, s16 *, 0xDE) = (s16) (M2C_FIELD(arg0, s16 *, 0xDE) + *((u8 *)&lbl_80225920 + (var_r6 * 6)));
    goto block_31;
block_29:
    M2C_FIELD(arg0, s16 *, 0xDE) = (s16) (M2C_FIELD(arg0, s16 *, 0xDE) + M2C_FIELD(((u8 *)&lbl_80225920 + (var_r6 * 6)), s16 *, 2));
    goto block_31;
block_30:
    M2C_FIELD(arg0, s16 *, 0xDE) = (s16) (M2C_FIELD(arg0, s16 *, 0xDE) + M2C_FIELD(((u8 *)&lbl_80225920 + (var_r6 * 6)), s16 *, 4));
block_31:
    temp_r4 = M2C_FIELD(arg0, s16 *, 0xE0);
    if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) <= temp_r4) {
        goto block_33;
    }
    M2C_FIELD(arg0, s16 *, 0xDE) = temp_r4;
block_33:
    fn_80091A44((u32) M2C_FIELD(arg0, u8 *, 0xE6), 0x94U, 0U, 0U, 0U, lbl_80387358, lbl_8038735C, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
    goto block_63;
block_34:
    var_r6_2 = 1;
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
        goto block_36;
    }
    var_r6_2 = lbl_80385C90;
block_36:
    if ((s32) arg1 == 0xF) {
        goto block_43;
    }
    if ((s32) arg1 >= 0xF) {
        goto block_40;
    }
    if ((s32) arg1 >= 0xE) {
        goto block_42;
    }
    goto block_45;
block_40:
    if ((s32) arg1 >= 0x11) {
        goto block_45;
    }
    goto block_44;
block_42:
    M2C_FIELD(arg0, s16 *, 0xDE) = (s16) (M2C_FIELD(arg0, s16 *, 0xDE) + *((u8 *)&lbl_80225920 + (var_r6_2 * 6)));
    goto block_45;
block_43:
    M2C_FIELD(arg0, s16 *, 0xDE) = (s16) (M2C_FIELD(arg0, s16 *, 0xDE) + M2C_FIELD(((u8 *)&lbl_80225920 + (var_r6_2 * 6)), s16 *, 2));
    goto block_45;
block_44:
    M2C_FIELD(arg0, s16 *, 0xDE) = (s16) (M2C_FIELD(arg0, s16 *, 0xDE) + M2C_FIELD(((u8 *)&lbl_80225920 + (var_r6_2 * 6)), s16 *, 4));
block_45:
    temp_r4_2 = M2C_FIELD(arg0, s16 *, 0xE0);
    if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) <= temp_r4_2) {
        goto block_47;
    }
    M2C_FIELD(arg0, s16 *, 0xDE) = temp_r4_2;
block_47:
    fn_80091A44((u32) M2C_FIELD(arg0, u8 *, 0xE6), 0x93U, 0U, 0U, 0U, lbl_80387358, lbl_8038735C, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
    goto block_63;
block_48:
    var_r6_3 = 1;
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
        goto block_50;
    }
    var_r6_3 = lbl_80385C90;
block_50:
    if ((s32) arg1 == 0xF) {
        goto block_57;
    }
    if ((s32) arg1 >= 0xF) {
        goto block_54;
    }
    if ((s32) arg1 >= 0xE) {
        goto block_56;
    }
    goto block_59;
block_54:
    if ((s32) arg1 >= 0x11) {
        goto block_59;
    }
    goto block_58;
block_56:
    M2C_FIELD(arg0, s16 *, 0xDE) = (s16) (M2C_FIELD(arg0, s16 *, 0xDE) + *((u8 *)&lbl_80225920 + (var_r6_3 * 6)));
    goto block_59;
block_57:
    M2C_FIELD(arg0, s16 *, 0xDE) = (s16) (M2C_FIELD(arg0, s16 *, 0xDE) + M2C_FIELD(((u8 *)&lbl_80225920 + (var_r6_3 * 6)), s16 *, 2));
    goto block_59;
block_58:
    M2C_FIELD(arg0, s16 *, 0xDE) = (s16) (M2C_FIELD(arg0, s16 *, 0xDE) + M2C_FIELD(((u8 *)&lbl_80225920 + (var_r6_3 * 6)), s16 *, 4));
block_59:
    temp_r4_3 = M2C_FIELD(arg0, s16 *, 0xE0);
    if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) <= temp_r4_3) {
        goto block_61;
    }
    M2C_FIELD(arg0, s16 *, 0xDE) = temp_r4_3;
block_61:
    fn_80091A44((u32) M2C_FIELD(arg0, u8 *, 0xE6), 0x93U, 0U, 0U, 0U, lbl_80387358, lbl_8038735C, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
    goto block_63;
block_62:
    fn_80084434((u32) var_r31, arg1);
block_63:
    return (u32) var_r31;
}
