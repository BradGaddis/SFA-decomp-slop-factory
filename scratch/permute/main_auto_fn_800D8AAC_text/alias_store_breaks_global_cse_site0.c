#include "types.h"

extern u32 fn_800D6E60();                               /* extern */
extern void *lbl_803861D8;
extern u32 lbl_803861DC;
extern void *lbl_803861E0;
extern M2C_UNK *lbl_803861E4;

u32 fn_800D8AAC(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    M2C_UNK *temp_r4;
    M2C_UNK *temp_r5;
    M2C_UNK *temp_r5_2;
    M2C_UNK *temp_r5_3;
    M2C_UNK *temp_r5_4;
    M2C_UNK *var_r4;
    M2C_UNK *var_r4_3;
    M2C_UNK *var_r4_5;
    u32 var_r4_2;
    u32 var_r4_4;
    u32 var_r4_6;
    u8 temp_r6;
    u8 temp_r6_2;
    u8 temp_r6_3;
    void *var_r0;
    void *var_r3;

    M2C_FIELD(arg0, M2C_UNK **, 0x30) = (M2C_UNK *) (arg0 + 0x2C);
    M2C_FIELD(arg0, u8 *, 0x34) = 0U;
    lbl_803861D8 = M2C_FIELD(arg0, void **, 4);
    *((s32 *) &lbl_803861DC) = arg0;
    lbl_803861E0 = M2C_FIELD(arg0, void **, 0x10);
    goto loop_13;
block_1:
    goto loop_8;
block_2:
    if (!(M2C_FIELD(temp_r5, u8 *, 5) & (1 << temp_r6))) {
        goto block_7;
    }
    var_r4 = M2C_FIELD(temp_r5, M2C_UNK **, 0);
    var_r0 = temp_r5 + ((M2C_FIELD(arg0, u8 *, 0x35) * temp_r6) + 8);
    if (var_r4 == NULL) {
        goto block_5;
    }
    goto block_6;
block_5:
    var_r4 = NULL;
block_6:
    lbl_803861E4 = var_r4;
    goto loop_46;
block_7:
    M2C_FIELD(arg0, u8 *, 0x34) = (u8) (M2C_FIELD(arg0, u8 *, 0x34) + 1);
loop_8:
    temp_r6 = M2C_FIELD(arg0, u8 *, 0x34);
    if (temp_r6 < (u8) M2C_FIELD(temp_r5, u8 *, 4)) {
        goto block_2;
    }
    var_r4_2 = 0U;
    goto loop_11;
block_10:
    var_r4_2 += 1;
    M2C_FIELD(arg0, M2C_UNK **, 0x30) = (M2C_UNK *) *M2C_FIELD(arg0, M2C_UNK **, 0x30);
loop_11:
    if (var_r4_2 < (u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), u8 *, 0x76)) {
        goto block_10;
    }
    M2C_FIELD(arg0, u8 *, 0x34) = 0U;
loop_13:
    temp_r5 = (int *) (*M2C_FIELD(arg0, M2C_UNK **, 0x30));
    if (temp_r5 != NULL) {
        goto block_1;
    }
    var_r0 = NULL;
    goto loop_46;
block_16:
    goto loop_23;
block_17:
    if (!(M2C_FIELD(temp_r5_2, u8 *, 5) & (1 << temp_r6_2))) {
        goto block_22;
    }
    var_r4_3 = M2C_FIELD(temp_r5_2, M2C_UNK **, 0);
    var_r3 = temp_r5_2 + ((M2C_FIELD(arg0, u8 *, 0x35) * temp_r6_2) + 8);
    if (var_r4_3 == NULL) {
        goto block_20;
    }
    goto block_21;
block_20:
    var_r4_3 = NULL;
block_21:
    lbl_803861E4 = var_r4_3;
    goto block_30;
block_22:
    M2C_FIELD(arg0, u8 *, 0x34) = (u8) (M2C_FIELD(arg0, u8 *, 0x34) + 1);
loop_23:
    temp_r6_2 = M2C_FIELD(arg0, u8 *, 0x34);
    if (temp_r6_2 < (u8) M2C_FIELD(temp_r5_2, u8 *, 4)) {
        goto block_17;
    }
    var_r4_4 = 0U;
    goto loop_26;
block_25:
    var_r4_4 += 1;
    M2C_FIELD(arg0, M2C_UNK **, 0x30) = (M2C_UNK *) *M2C_FIELD(arg0, M2C_UNK **, 0x30);
loop_26:
    if (var_r4_4 < (u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), u8 *, 0x76)) {
        goto block_25;
    }
    M2C_FIELD(arg0, u8 *, 0x34) = 0U;
loop_28:
    temp_r5_2 = (int *) (*M2C_FIELD(arg0, M2C_UNK **, 0x30));
    if (temp_r5_2 != NULL) {
        goto block_16;
    }
    var_r3 = NULL;
block_30:
    fn_800E1948(var_r3);
    temp_r4 = (int *) (*M2C_FIELD(arg0, M2C_UNK **, 0x30));
    M2C_FIELD(temp_r4, u8 *, 5) = (u8) (M2C_FIELD(temp_r4, u8 *, 5) & ~(1 << M2C_FIELD(arg0, u8 *, 0x34)));
    temp_r5_3 = M2C_FIELD(arg0, M2C_UNK **, 0x30);
    if ((u8) M2C_FIELD(*temp_r5_3, u8 *, 5) != 0) {
        goto loop_44;
    }
    fn_800D7268(M2C_FIELD(M2C_FIELD(arg0, void **, 4), u32 *, 0x40), arg0 + 0x28, (u32) temp_r5_3, (u32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), u8 *, 0x76), ((s32)0), ((s32)0));
    M2C_FIELD(arg0, u8 *, 0x34) = 0U;
    goto loop_44;
block_32:
    goto loop_39;
block_33:
    if (!(M2C_FIELD(temp_r5_4, u8 *, 5) & (1 << temp_r6_3))) {
        goto block_38;
    }
    var_r4_5 = M2C_FIELD(temp_r5_4, M2C_UNK **, 0);
    var_r0 = temp_r5_4 + ((M2C_FIELD(arg0, u8 *, 0x35) * temp_r6_3) + 8);
    if (var_r4_5 == NULL) {
        goto block_36;
    }
    goto block_37;
block_36:
    var_r4_5 = NULL;
block_37:
    lbl_803861E4 = var_r4_5;
    goto loop_46;
block_38:
    M2C_FIELD(arg0, u8 *, 0x34) = (u8) (M2C_FIELD(arg0, u8 *, 0x34) + 1);
loop_39:
    temp_r6_3 = M2C_FIELD(arg0, u8 *, 0x34);
    if (temp_r6_3 < (u8) M2C_FIELD(temp_r5_4, u8 *, 4)) {
        goto block_33;
    }
    var_r4_6 = 0U;
    goto loop_42;
block_41:
    var_r4_6 += 1;
    M2C_FIELD(arg0, M2C_UNK **, 0x30) = (M2C_UNK *) *M2C_FIELD(arg0, M2C_UNK **, 0x30);
loop_42:
    if (var_r4_6 < (u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), u8 *, 0x76)) {
        goto block_41;
    }
    M2C_FIELD(arg0, u8 *, 0x34) = 0U;
loop_44:
    temp_r5_4 = (int *) (*M2C_FIELD(arg0, M2C_UNK **, 0x30));
    if (temp_r5_4 != NULL) {
        goto block_32;
    }
    var_r0 = NULL;
loop_46:
    if (var_r0 != NULL) {
        goto loop_28;
    }
    return fn_800D6E60(arg0 + 0x14);
}
