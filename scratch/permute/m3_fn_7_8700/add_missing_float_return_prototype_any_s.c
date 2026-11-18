#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_7_data_4E0;
__declspec(section ".data") extern f32 lbl_7_rodata_280;
__declspec(section ".data") extern f32 lbl_7_rodata_2D0;
extern M2C_UNK lbl_802995E0;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802A2D20;
extern u8 lbl_80385C90;

void fn_7_8700(void *arg0) {
    f32 temp_f2;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r4_3;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 temp_r5_3;
    s32 temp_r5_5;
    s32 temp_r5_6;
    s32 temp_r7;
    s32 temp_r7_2;
    s32 var_r25;
    s32 var_r26;
    s32 var_r3;
    s32 var_r8;
    s8 var_r27;
    u32 temp_r3;
    u32 temp_r4_4;
    u8 temp_r6;
    u8 var_r27_2;
    u8 *temp_r28;
    void *temp_r3_2;
    void *temp_r4_5;
    void *temp_r5_4;
    void *temp_r6_2;

    var_r27 = 0;
    if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x1E) == 0) {
        goto block_2;
    }
    M2C_FIELD(arg0, u8 *, 0x273) = (u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x140);
    return;
block_2:
    M2C_FIELD(arg0, s32 *, 0x2C8) = fn_8001CAB4(fn_8001C7CC((s32) (&lbl_802995E0 + 0x6E)));
    if ((s32) M2C_FIELD(&lbl_802A2D20, s32 *, 0xA4) == 0) {
        goto block_4;
    }
    var_r27 = 1;
block_4:
    M2C_FIELD(arg0, u8 *, 0xA5) = (u8) lbl_80385C90;
    M2C_FIELD(arg0, void **, 0x10C) = (void *) ((u8 *)&lbl_7_data_4E0 + 0x570 + (((s8) M2C_FIELD(arg0, u8 *, 0xA5) * 0x78) + (M2C_FIELD(&lbl_802A2B60, u8 *, 0x140) * 0xC)));
    if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x1D) == 1) {
        goto block_13;
    }
    if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x1D) >= 1) {
        goto block_8;
    }
    if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x1D) >= 0) {
        goto block_10;
    }
    goto block_13;
block_8:
    if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x1D) >= 3) {
        goto block_13;
    }
    goto block_12;
block_10:
    M2C_FIELD(M2C_FIELD(arg0, s32 *, 0x2C8), u8 *, 0x13) = (u8) (M2C_FIELD(&lbl_802A2B60, u8 *, 0x140) + 1);
    M2C_FIELD(M2C_FIELD(arg0, s32 *, 0x2C8), u8 *, 0x12) = (u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0);
    temp_r5 = M2C_FIELD(arg0, s32 *, 0x2C8);
    temp_r6 = M2C_FIELD(temp_r5, u8 *, 0x13);
    if ((s8) M2C_FIELD(temp_r5, u8 *, 0x14) >= (s8) temp_r6) {
        goto block_13;
    }
    M2C_FIELD(temp_r5, u8 *, 0x14) = temp_r6;
    goto block_13;
block_12:
    M2C_FIELD(arg0, u8 *, 0x273) = (u8) (M2C_FIELD(&lbl_802A2B60, u8 *, 0x140) + 1);
block_13:
    M2C_FIELD(M2C_FIELD(arg0, s32 *, 0x2C8), s32 *, 0x68) = (s32) M2C_FIELD(&lbl_802A2D20, s32 *, 0xC);
    if ((s32) M2C_FIELD(&lbl_802A2D20, s32 *, 0xC) <= 0x270F) {
        goto block_15;
    }
    M2C_FIELD(M2C_FIELD(arg0, s32 *, 0x2C8), s32 *, 0x68) = 0x270F;
block_15:
    M2C_FIELD(arg0, f32 *, 0x23C) = (f32) M2C_FIELD(&lbl_802A2D20, f32 *, 0x1C);
    if (!(M2C_FIELD(&lbl_802A2D20, f32 *, 0x1C) > lbl_7_rodata_2D0)) {
        goto block_17;
    }
    M2C_FIELD(arg0, f32 *, 0x23C) = (f32) lbl_7_rodata_2D0;
block_17:
    temp_r6_2 = M2C_FIELD(arg0, void **, 0x10C);
    temp_r5_2 = M2C_FIELD(temp_r6_2, s32 *, 0);
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x23C);
    if (!(temp_f2 <= (f32) temp_r5_2)) {
        goto block_19;
    }
    var_r3 = 0;
    goto block_20;
block_19:
    var_r3 = (s32) ((s32) temp_f2 - temp_r5_2) / (s8) *((u8 *)&lbl_7_data_4E0 + 0x564 + M2C_FIELD(&lbl_802A2B60, u8 *, 0x140));
block_20:
    M2C_FIELD(arg0, s32 *, 0x240) = (s32) (M2C_FIELD(temp_r6_2, s32 *, 4) - var_r3);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x240) >= -0x270F) {
        goto block_22;
    }
    M2C_FIELD(arg0, s32 *, 0x240) = -0x270F;
block_22:
    var_r8 = ((s8) M2C_FIELD(arg0, u8 *, 0xA5) + 1) * (M2C_FIELD(M2C_FIELD(arg0, s32 *, 0x2C8), s32 *, 0x68) + M2C_FIELD(arg0, s32 *, 0x240));
    if (var_r8 >= 0) {
        goto block_24;
    }
    var_r8 = 0;
    goto block_26;
block_24:
    if (var_r8 <= 0x270F) {
        goto block_26;
    }
    var_r8 = 0x270F;
block_26:
    temp_r28 = (unsigned char *) (&lbl_802995E0 + 0x2C);
    *(temp_r28 + ((M2C_FIELD(&lbl_802A2B60, u8 *, 0x140) * 2) & 0x1FE)) = (s16) var_r8;
    if (var_r27 == 0) {
        goto block_28;
    }
    M2C_FIELD(&lbl_802995E0, s16 *, 0x40) = (s16) (M2C_FIELD(&lbl_802995E0, s16 *, 0x40) | (1 << M2C_FIELD(&lbl_802A2B60, u8 *, 0x140)));
block_28:
    temp_r5_3 = M2C_FIELD(&lbl_802995E0, s32 *, 0x28) + var_r8;
    M2C_FIELD(&lbl_802995E0, s32 *, 0x28) = temp_r5_3;
    if (temp_r5_3 <= 0x1869F) {
        goto block_30;
    }
    M2C_FIELD(&lbl_802995E0, s32 *, 0x28) = 0x1869F;
block_30:
    temp_r5_4 = (void *) (M2C_FIELD(arg0, s32 *, 0x2C8) + (M2C_FIELD(&lbl_802A2B60, u8 *, 0x140) * 4));
    if (var_r8 <= (s32) M2C_FIELD(temp_r5_4, s32 *, 0x38)) {
        goto block_34;
    }
    M2C_FIELD(temp_r5_4, s32 *, 0x38) = var_r8;
    if (var_r27 == 0) {
        goto block_33;
    }
    temp_r7 = M2C_FIELD(arg0, s32 *, 0x2C8);
    M2C_FIELD(temp_r7, u16 *, 0x64) = (u16) (M2C_FIELD(temp_r7, u16 *, 0x64) | (1 << M2C_FIELD(&lbl_802A2B60, u8 *, 0x140)));
    goto block_34;
block_33:
    temp_r7_2 = M2C_FIELD(arg0, s32 *, 0x2C8);
    M2C_FIELD(temp_r7_2, u16 *, 0x64) = (u16) (M2C_FIELD(temp_r7_2, u16 *, 0x64) & ~(1 << M2C_FIELD(&lbl_802A2B60, u8 *, 0x140)));
block_34:
    if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x1D) == 1) {
        goto block_44;
    }
    if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x1D) >= 1) {
        goto block_38;
    }
    if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x1D) >= 0) {
        goto block_40;
    }
    goto block_44;
block_38:
    if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x1D) >= 3) {
        goto block_44;
    }
    goto block_42;
block_40:
    M2C_FIELD(M2C_FIELD(arg0, s32 *, 0x2C8), s32 *, 0x2C) = (s32) M2C_FIELD(&lbl_802995E0, s32 *, 0x28);
    M2C_FIELD(M2C_FIELD(arg0, s32 *, 0x2C8), s16 *, 0x60) = (s16) M2C_FIELD(&lbl_802995E0, s16 *, 0x40);
    temp_r4 = M2C_FIELD(arg0, s32 *, 0x2C8);
    if ((s32) M2C_FIELD(&lbl_802995E0, s32 *, 0x28) <= (s32) M2C_FIELD(temp_r4, s32 *, 0x30)) {
        goto block_44;
    }
    M2C_FIELD(temp_r4, s32 *, 0x30) = (s32) M2C_FIELD(&lbl_802995E0, s32 *, 0x28);
    M2C_FIELD(M2C_FIELD(arg0, s32 *, 0x2C8), s16 *, 0x62) = (s16) M2C_FIELD(&lbl_802995E0, s16 *, 0x40);
    goto block_44;
block_42:
    temp_r4_2 = M2C_FIELD(arg0, s32 *, 0x2C8);
    if ((s32) M2C_FIELD(&lbl_802995E0, s32 *, 0x28) <= (s32) M2C_FIELD(temp_r4_2, s32 *, 0x34)) {
        goto block_44;
    }
    M2C_FIELD(temp_r4_2, s32 *, 0x34) = (s32) M2C_FIELD(&lbl_802995E0, s32 *, 0x28);
    M2C_FIELD(M2C_FIELD(arg0, s32 *, 0x2C8), s16 *, 0x66) = (s16) M2C_FIELD(&lbl_802995E0, s16 *, 0x40);
block_44:
    M2C_FIELD(arg0, s32 *, 0x260) = (s32) M2C_FIELD(&lbl_802A2D20, s16 *, 0x16);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x260) <= 0x3E7) {
        goto block_46;
    }
    M2C_FIELD(arg0, s32 *, 0x260) = 0x3E7;
block_46:
    var_r27_2 = 1;
    var_r25 = 0;
    var_r26 = 0;
    M2C_FIELD(arg0, s8 *, 0x26A) = (s8) M2C_FIELD(&lbl_802A2D20, s16 *, 0x18);
    M2C_FIELD(M2C_FIELD(arg0, s32 *, 0x2C8), s16 *, 0x6E) = 1;
loop_47:
    if (fn_80110754((s32) var_r27_2) == 0) {
        goto block_49;
    }
    var_r26 += 1;
    goto block_52;
block_49:
    temp_r4_3 = M2C_FIELD(arg0, s32 *, 0x2C8);
    temp_r5_5 = 1 << var_r27_2;
    M2C_FIELD(temp_r4_3, s16 *, 0x6E) = (s16) (M2C_FIELD(temp_r4_3, s16 *, 0x6E) | temp_r5_5);
    if (!(temp_r5_5 & *((u8 *)&lbl_7_data_4E0 + 0x474 + (M2C_FIELD(&lbl_802A2B60, u8 *, 0x140) * 0x18)))) {
        goto block_52;
    }
    if (!(fn_801107D4((s32) var_r27_2) < lbl_7_rodata_280)) {
        goto block_52;
    }
    var_r25 += 1;
block_52:
    var_r27_2 += 1;
    if ((s32) var_r27_2 < 4) {
        goto loop_47;
    }
    if (var_r26 == 1) {
        goto block_61;
    }
    if (var_r26 >= 1) {
        goto block_62;
    }
    if (var_r26 >= 0) {
        goto block_58;
    }
    goto block_62;
block_58:
    if (var_r25 != 0) {
        goto block_60;
    }
    M2C_FIELD(arg0, s8 *, 0xA6) = 0;
    goto block_63;
block_60:
    /* add `extern f32 fn_8015F430(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3 = fn_8015F430();
    temp_r4_4 = temp_r3 >> 0x1FU;
    M2C_FIELD(arg0, s8 *, 0xA6) = (s8) ((((temp_r3 & 1) ^ temp_r4_4) - temp_r4_4) + 1);
    goto block_63;
block_61:
    M2C_FIELD(arg0, s8 *, 0xA6) = 3;
    goto block_63;
block_62:
    M2C_FIELD(arg0, s8 *, 0xA6) = 4;
block_63:
    temp_r3_2 = (void *) (M2C_FIELD(arg0, s32 *, 0x2C8) + M2C_FIELD(&lbl_802A2B60, u8 *, 0x140));
    if ((s8) M2C_FIELD(temp_r3_2, u8 *, 0x22) >= (s16) M2C_FIELD(&lbl_802A2D20, s16 *, 0x18)) {
        goto block_65;
    }
    M2C_FIELD(temp_r3_2, u8 *, 0x22) = (u8) M2C_FIELD(&lbl_802A2D20, s16 *, 0x18);
block_65:
    temp_r5_6 = M2C_FIELD(arg0, s32 *, 0x2C8);
    if ((s16) M2C_FIELD(temp_r5_6, s16 *, 0x6E) != 0xF) {
        goto block_67;
    }
    M2C_FIELD(temp_r5_6, s16 *, 0x1A) = (s16) (M2C_FIELD(temp_r5_6, s16 *, 0x1A) | (1 << M2C_FIELD(&lbl_802A2B60, u8 *, 0x140)));
block_67:
    if ((s16) *(temp_r28 + ((M2C_FIELD(&lbl_802A2B60, u8 *, 0x140) * 2) & 0x1FE)) < (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x10C), s32 *, 8)) {
        goto block_69;
    }
    temp_r4_5 = (void *) (M2C_FIELD(arg0, s32 *, 0x2C8) + ((3 - (s8) M2C_FIELD(arg0, u8 *, 0xA5)) * 2));
    M2C_FIELD(temp_r4_5, s16 *, 0x1A) = (s16) (M2C_FIELD(temp_r4_5, s16 *, 0x1A) | (1 << M2C_FIELD(&lbl_802A2B60, u8 *, 0x140)));
block_69:
    return;
}
