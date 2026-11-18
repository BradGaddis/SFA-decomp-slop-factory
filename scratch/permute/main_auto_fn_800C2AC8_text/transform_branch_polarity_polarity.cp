#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800B4690(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

extern "C" M2C_UNK memcpy(void *, void *, M2C_UNK);              /* extern */
extern "C" void *lbl_802D2510;
extern "C" u8 *lbl_80386118;
extern "C" s32 lbl_80386124;

extern "C" s32 fn_800C2AC8(u32 arg0, void *arg5, void **arg6) {
    s32 s32c_386124 = (s32) lbl_80386124;
    void **sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 var_r10;
    s32 var_r10_2;
    s32 var_r11;
    s32 var_r31;
    s32 var_r6;
    u16 temp_r6;
    u32 temp_r6_4;
    u32 temp_r6_5;
    u32 var_ctr;
    u32 var_ctr_2;
    u8 temp_r6_2;
    u8 temp_r6_3;
    void **temp_r0;
    void **var_r30;
    void **var_r8_3;
    void **var_r9;
    u8 *var_r12;
    u8 *var_r29;
    void *var_r7;
    u8 *var_r7_2;
    void *var_r8;
    u8 *var_r8_2;

    var_r8 = arg5;
    var_r9 = arg6;
    if (s32c_386124 != 0) {
        goto block_2;
    }
    return 0;
block_2:
    var_r31 = 0;
    var_r30 = &lbl_802D2510;
    temp_r0 = (void **) (lbl_80386118 + 0x40);
    goto loop_52;
block_3:
    temp_r6 = M2C_FIELD(lbl_80386118, u16 *, 0x38);
    var_r7 = *var_r30;
    if ((s32) temp_r6 >= 8) {
        goto block_7;
    }
    if ((s32) temp_r6 >= 6) {
        goto block_48;
    }
    if ((s32) temp_r6 >= 1) {
        goto block_8;
    }
    goto block_48;
block_7:
    if ((s32) temp_r6 >= 0xD) {
        goto block_48;
    }
block_8:
    temp_r6_2 = M2C_FIELD(var_r7, u8 *, 0xA);
    if ((s32) temp_r6_2 == 0xA) {
        goto block_21;
    }
    if ((s32) temp_r6_2 >= 0xA) {
        goto block_13;
    }
    if ((s32) temp_r6_2 == 8) {
        goto block_23;
    }
    if ((s32) temp_r6_2 >= 8) {
        goto block_22;
    }
    goto block_48;
block_13:
    if ((s32) temp_r6_2 == 0xC) {
        goto block_16;
    }
    if ((s32) temp_r6_2 >= 0xC) {
        goto block_48;
    }
    goto block_17;
block_16:
    var_r6 = 1;
    goto block_49;
block_17:
    temp_r6_3 = M2C_FIELD(M2C_FIELD(lbl_80386118, void **, 0x4C), u8 *, 0xA);
    if (!(temp_r6_3 == 0xC)) {
        return 0;
    }
        goto block_19;
        }
        if (temp_r6_3 != 0xB) {
        goto block_20;
        }
        block_19:
        var_r6 = 0;
        goto block_49;
        block_20:
        var_r6 = 1;
        goto block_49;
        block_21:
        var_r6 = 0;
        goto block_49;
        block_22:
        var_r6 = 0;
        goto block_49;
        block_23:
        var_r8 = M2C_FIELD(lbl_80386118, void **, 0x4C);
        if ((u8) M2C_FIELD(var_r8, u8 *, 0xA) != 8) {
        goto block_47;
        }
        var_r9 = temp_r0;
        var_r29 = lbl_80386118;
        var_r11 = 0;
        goto loop_32;
        block_25:
        temp_r6_4 = M2C_FIELD(var_r29, u32 *, 0x58);
        var_r10 = 0;
        var_r8_2 = (unsigned char *) (*var_r9);
        var_ctr = temp_r6_4;
        if (temp_r6_4 <= 0U) {
        goto block_31;
        }
        loop_26:
        if ((s32) M2C_FIELD(var_r8_2, u16 *, 4) != (s32) M2C_FIELD(var_r8, u16 *, 4)) {
        goto block_30;
        }
        if (&sp8 == NULL) {
        goto block_29;
        }
        sp8 = var_r11;
        block_29:
        *((s32 *) &spC) = var_r10;
        goto block_33;
        block_30:
        var_r10 += 1;
        var_r8_2 += 0x20;
        var_ctr -= 1;
        if (var_ctr != 0U) {
        goto loop_26;
        }
        block_31:
        var_r29 += 4;
        var_r11 += 1;
        var_r9 += 4;
        loop_32:
        if (var_r11 < (s32) M2C_FIELD(lbl_80386118, u8 *, 0x68)) {
        goto block_25;
        }
        block_33:
        var_r8_3 = temp_r0;
        var_r12 = lbl_80386118;
        var_r10_2 = 0;
        goto loop_41;
        block_34:
        temp_r6_5 = M2C_FIELD(var_r12, u32 *, 0x58);
        var_r9 = (void **) 0;
        var_r7_2 = (unsigned char *) (*var_r8_3);
        var_ctr_2 = temp_r6_5;
        if (temp_r6_5 <= 0U) {
        goto block_40;
        }
        loop_35:
        if ((s32) M2C_FIELD(var_r7_2, u16 *, 4) != (s32) M2C_FIELD(var_r7, u16 *, 4)) {
        goto block_39;
        }
        if (&sp10 == NULL) {
        goto block_38;
        }
        sp10 = var_r10_2;
        block_38:
        sp14 = var_r9;
        goto block_42;
        block_39:
        var_r9 += 1;
        var_r7_2 += 0x20;
        var_ctr_2 -= 1;
        if (var_ctr_2 != 0U) {
        goto loop_35;
        }
        block_40:
        var_r12 += 4;
        var_r10_2 += 1;
        var_r8_3 += 4;
        loop_41:
        if (var_r10_2 < (s32) M2C_FIELD(lbl_80386118, u8 *, 0x68)) {
        goto block_34;
        }
        block_42:
        var_r8 = (void *) 0;
        if (sp8 > sp10) {
        goto block_45;
        }
        if (sp10 != sp8) {
        goto block_46;
        }
        if ((u32) sp14 >= (int) spC) {
        goto block_46;
        }
        block_45:
        var_r8 = (void *)1;
        block_46:
        var_r7 = (void *) (u8) var_r8;
        var_r6 = var_r7 != NULL;
        goto block_49;
        block_47:
        var_r6 = 0;
        goto block_49;
        block_48:
        var_r6 = 1;
        block_49:
        if (var_r6 == 0) {
        goto block_51;
        }
        fn_800B4690(arg0, (u32) M2C_FIELD(*var_r30, u16 *, 4), (u32) lbl_80386124, (u32) var_r6, (u32) var_r7, (u32) var_r8, (u32) var_r9);
        memcpy( (void *)(M2C_UNK)(var_r30) , (void *)(M2C_UNK)(var_r30 + 4) , ((lbl_80386124 - var_r31) - 1) * 4);
        lbl_80386124 -= 1;
        return -1;
        block_51:
        var_r31 += 1;
        var_r30 += 4;
        loop_52:
        if (var_r31 < s32c_386124) {
        goto block_3;
}
