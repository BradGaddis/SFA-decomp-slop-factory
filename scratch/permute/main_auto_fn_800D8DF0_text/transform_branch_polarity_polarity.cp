#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800E184C(M2C_UNK, M2C_UNK);

extern "C" s32 lbl_803861D8;
extern "C" u32 lbl_803861DC;
extern "C" void *lbl_803861E0;
extern "C" M2C_UNK *lbl_803861E4;

extern "C" u32 fn_800D8DF0(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6) {
    M2C_UNK *temp_r8;
    M2C_UNK *temp_r8_2;
    M2C_UNK *var_r7;
    M2C_UNK *var_r7_3;
    u32 var_r7_2;
    u32 var_r7_4;
    u8 temp_r9;
    u8 temp_r9_2;
    void *var_r0;
    void *var_r0_2;
    void *var_r6;

    M2C_FIELD(arg0, M2C_UNK **, 0x30) = (M2C_UNK *) (arg0 + 0x2C);
    M2C_FIELD(arg0, u8 *, 0x34) = 0U;
    lbl_803861D8 = M2C_FIELD(arg0, s32 *, 4);
    lbl_803861DC = arg0;
    lbl_803861E0 = M2C_FIELD(arg0, void **, 0x10);
    goto loop_13;
block_1:
    goto loop_8;
block_2:
    if (!(M2C_FIELD(temp_r8, u8 *, 5) & (1 << temp_r9))) {
        goto block_7;
    }
    var_r7 = M2C_FIELD(temp_r8, M2C_UNK **, 0);
    var_r0 = (void *) ((u8 *) temp_r8 + ((M2C_FIELD(arg0, u8 *, 0x35) * temp_r9) + 8));
    if (!(var_r7 == NULL)) {
        return arg0;
    }
        goto block_5;
        }
        goto block_6;
        block_5:
        var_r7 = (M2C_UNK *) 0;
        block_6:
        lbl_803861E4 = var_r7;
        goto block_15;
        block_7:
        M2C_FIELD(arg0, u8 *, 0x34) = (u8) (M2C_FIELD(arg0, u8 *, 0x34) + 1);
        loop_8:
        temp_r9 = M2C_FIELD(arg0, u8 *, 0x34);
        if (temp_r9 < (u8) M2C_FIELD(temp_r8, u8 *, 4)) {
        goto block_2;
        }
        var_r7_2 = 0U;
        goto loop_11;
        block_10:
        var_r7_2 += 1;
        M2C_FIELD(arg0, M2C_UNK **, 0x30) = (M2C_UNK *) *M2C_FIELD(arg0, M2C_UNK **, 0x30);
        loop_11:
        if (var_r7_2 < (u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), u8 *, 0x76)) {
        goto block_10;
        }
        M2C_FIELD(arg0, u8 *, 0x34) = 0U;
        loop_13:
        temp_r8 = (int *) (*M2C_FIELD(arg0, M2C_UNK **, 0x30));
        if (temp_r8 != NULL) {
        goto block_1;
        }
        var_r0 = (void *) 0;
        block_15:
        var_r6 = var_r0;
        goto loop_34;
        block_16:
        if ((s32) arg1 != (s32) M2C_FIELD(var_r6, u8 *, 5)) {
        goto block_18;
        }
        return fn_800E184C((u32) var_r6, arg2);
        block_18:
        M2C_FIELD(arg0, u8 *, 0x34) = (u8) (M2C_FIELD(arg0, u8 *, 0x34) + 1);
        goto loop_31;
        block_19:
        goto loop_26;
        block_20:
        if (!(M2C_FIELD(temp_r8_2, u8 *, 5) & (1 << temp_r9_2))) {
        goto block_25;
        }
        var_r7_3 = M2C_FIELD(temp_r8_2, M2C_UNK **, 0);
        var_r0_2 = (void *) ((u8 *) temp_r8_2 + ((M2C_FIELD(arg0, u8 *, 0x35) * temp_r9_2) + 8));
        if (var_r7_3 == NULL) {
        goto block_23;
        }
        goto block_24;
        block_23:
        var_r7_3 = (M2C_UNK *) 0;
        block_24:
        lbl_803861E4 = var_r7_3;
        goto block_33;
        block_25:
        M2C_FIELD(arg0, u8 *, 0x34) = (u8) (M2C_FIELD(arg0, u8 *, 0x34) + 1);
        loop_26:
        temp_r9_2 = M2C_FIELD(arg0, u8 *, 0x34);
        if (temp_r9_2 < (u8) M2C_FIELD(temp_r8_2, u8 *, 4)) {
        goto block_20;
        }
        var_r7_4 = 0U;
        goto loop_29;
        block_28:
        var_r7_4 += 1;
        M2C_FIELD(arg0, M2C_UNK **, 0x30) = (M2C_UNK *) *M2C_FIELD(arg0, M2C_UNK **, 0x30);
        loop_29:
        if (var_r7_4 < (u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), u8 *, 0x76)) {
        goto block_28;
        }
        M2C_FIELD(arg0, u8 *, 0x34) = 0U;
        loop_31:
        temp_r8_2 = (int *) (*M2C_FIELD(arg0, M2C_UNK **, 0x30));
        if (temp_r8_2 != NULL) {
        goto block_19;
        }
        var_r0_2 = (void *) 0;
        block_33:
        var_r6 = var_r0_2;
        loop_34:
        if (var_r6 != NULL) {
        goto block_16;
}
