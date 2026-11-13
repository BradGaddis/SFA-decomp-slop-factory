#include "types.h"

void *long2str_801F8DA4(s32, s32, s32 *, s32, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
extern M2C_UNK @stringBase0_8021CB18;

u32 double2hex_801F8758(s32 arg0, void *arg1, u32 arg2, u32 arg3, f64 farg0) {
    M2C_UNK sp40;
    s32 sp3C;
    s32 sp38;
    s8 sp35;
    s8 sp34;
    s8 sp33;
    s8 sp32;
    s8 sp31;
    s8 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    f64 sp18;
    s16 sp12;
    s8 sp10;
    f64 sp8;
    s32 var_ctr;
    s32 var_r8;
    s8 var_r0;
    s8 var_r3;
    u32 temp_r5;
    u32 var_r30;
    u32 var_r30_2;
    u8 temp_r0;
    u8 temp_r7;
    u8 *temp_r3;
    u8 *var_r4;
    u8 *var_r4_2;
    u8 *var_r4_3;

    sp8 = farg0;
    sp18 = farg0;
    if ((s32) M2C_FIELD(arg1, s32 *, 0xC) <= 0x1FD) {
        goto block_2;
    }
    return 0U;
block_2:
    sp10 = 0;
    sp12 = 0x20;
    fn_801F3ACC((u32) &sp10, (u32) &sp40, arg2, arg3);
    if (sp45 != 0x49) {
        goto block_11;
    }
    if (!((*( s16 *)(void *)&(sp18)) & 0x8000)) {
        goto block_7;
    }
    var_r30 = arg0 - 5;
    if ((u8) M2C_FIELD(arg1, u8 *, 5) != 0x41) {
        goto block_6;
    }
    fn_801FA8E4(var_r30, (u32) (&@stringBase0_8021CB18 + 1), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
    goto block_10;
block_6:
    fn_801FA8E4(var_r30, (u32) (&@stringBase0_8021CB18 + 6), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
    goto block_10;
block_7:
    var_r30 = arg0 - 4;
    if ((u8) M2C_FIELD(arg1, u8 *, 5) != 0x41) {
        goto block_9;
    }
    fn_801FA8E4(var_r30, (u32) (&@stringBase0_8021CB18 + 0xB), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
    goto block_10;
block_9:
    fn_801FA8E4(var_r30, (u32) (&@stringBase0_8021CB18 + 0xF), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
block_10:
    return var_r30;
block_11:
    if (sp45 != 0x4E) {
        goto block_20;
    }
    if (!((*( u8 *)(void *)&(sp8)) & 0x80)) {
        goto block_16;
    }
    var_r30_2 = arg0 - 5;
    if ((u8) M2C_FIELD(arg1, u8 *, 5) != 0x41) {
        goto block_15;
    }
    fn_801FA8E4(var_r30_2, (u32) (&@stringBase0_8021CB18 + 0x13), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
    goto block_19;
block_15:
    fn_801FA8E4(var_r30_2, (u32) (&@stringBase0_8021CB18 + 0x18), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
    goto block_19;
block_16:
    var_r30_2 = arg0 - 4;
    if ((u8) M2C_FIELD(arg1, u8 *, 5) != 0x41) {
        goto block_18;
    }
    fn_801FA8E4(var_r30_2, (u32) (&@stringBase0_8021CB18 + 0x1D), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
    goto block_19;
block_18:
    fn_801FA8E4(var_r30_2, (u32) (&@stringBase0_8021CB18 + 0x21), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
block_19:
    return var_r30_2;
block_20:
    sp30 = 1;
    sp31 = 1;
    sp32 = 0;
    sp33 = 0;
    sp34 = 0;
    sp35 = 0x64;
    sp38 = 0;
    sp3C = 1;
    sp20 = (s32) sp30;
    sp24 = (s32) sp34;
    sp28 = 0;
    sp2C = 1;
    temp_r3 = long2str_801F8DA4((s16) (((u32) (*( s16 *)(void *)&(sp18)) >> 4U) & 0x7FF) - 0x3FF, arg0, &sp20, (s32) sp30, 0x64, 0, 1);
    if ((u8) M2C_FIELD(arg1, u8 *, 5) != 0x61) {
        goto block_22;
    }
    var_r4_2 = temp_r3 - 1;
    M2C_FIELD(temp_r3, s8 *, -1) = 0x70;
    goto block_23;
block_22:
    var_r4_2 = temp_r3 - 1;
    M2C_FIELD(temp_r3, s8 *, -1) = 0x50;
block_23:
    var_r8 = M2C_FIELD(arg1, s32 *, 0xC);
    var_ctr = var_r8;
    if (var_r8 < 1) {
        goto block_32;
    }
loop_24:
    temp_r5 = (u32) var_r8 >> 0x1FU;
    temp_r7 = *(&sp8 + (((s32) (temp_r5 + var_r8) >> 1) + 1));
    var_r3 = (temp_r7 >> 4U) & 0xF;
    if ((((var_r8 & 1) ^ temp_r5) - temp_r5) == 0) {
        goto block_26;
    }
    var_r3 = temp_r7 & 0xF;
block_26:
    if (var_r3 >= 0xA) {
        goto block_28;
    }
    var_r0 = var_r3 + 0x30;
    goto block_31;
block_28:
    if ((u8) M2C_FIELD(arg1, u8 *, 5) != 0x61) {
        goto block_30;
    }
    var_r0 = var_r3 + 0x57;
    goto block_31;
block_30:
    var_r0 = var_r3 + 0x37;
block_31:
    var_r4_2 -= 1;
    M2C_FIELD(var_r4_2, s8 *, -1) = var_r0;
    var_r8 -= 1;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_24;
    }
block_32:
    if ((s32) M2C_FIELD(arg1, s32 *, 0xC) != 0) {
        goto block_34;
    }
    if ((u8) M2C_FIELD(arg1, u8 *, 3) == 0) {
        goto block_35;
    }
block_34:
    var_r4_2 -= 1;
    M2C_FIELD(var_r4_2, s8 *, -1) = 0x2E;
block_35:
    M2C_FIELD(var_r4_2, s8 *, -1) = 0x31;
    if ((u8) M2C_FIELD(arg1, u8 *, 5) != 0x61) {
        goto block_37;
    }
    var_r4_3 = var_r4_2 - 2;
    M2C_FIELD(var_r4_2, s8 *, -2) = 0x78;
    goto block_38;
block_37:
    var_r4_3 = var_r4_2 - 2;
    M2C_FIELD(var_r4_2, s8 *, -2) = 0x58;
block_38:
    var_r4 = var_r4_3 - 1;
    M2C_FIELD(var_r4_3, s8 *, -1) = 0x30;
    if (!((*( s16 *)(void *)&(sp18)) & 0x8000)) {
        goto block_40;
    }
    var_r4 -= 1;
    M2C_FIELD(var_r4, s8 *, -1) = 0x2D;
    goto block_44;
block_40:
    temp_r0 = M2C_FIELD(arg1, u8 *, 1);
    if (temp_r0 != 1) {
        goto block_42;
    }
    var_r4 -= 1;
    M2C_FIELD(var_r4, s8 *, -1) = 0x2B;
    goto block_44;
block_42:
    if (temp_r0 != 2) {
        goto block_44;
    }
    var_r4 -= 1;
    M2C_FIELD(var_r4, s8 *, -1) = 0x20;
block_44:
    return (u32) var_r4;
}