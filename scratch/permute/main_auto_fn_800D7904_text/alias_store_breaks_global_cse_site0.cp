#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800D6B68(f32);
extern "C" M2C_UNK fn_800D6C24();
extern "C" M2C_UNK fn_800D6CA0(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800D6D7C(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800D6DB4();
extern "C" M2C_UNK fn_800DED4C(M2C_UNK);

extern "C" s32 lbl_803861D0;
extern "C" void *lbl_803861D8;
extern "C" u32 lbl_803861DC;
extern "C" void *lbl_803861E0;
extern "C" M2C_UNK *lbl_803861E4;

extern "C" u32 fn_800D7904(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    M2C_UNK *temp_r5_2;
    M2C_UNK *temp_r5_3;
    M2C_UNK *var_r4;
    M2C_UNK *var_r4_3;
    u32 var_r4_2;
    u32 var_r4_4;
    u8 temp_r6;
    u8 temp_r6_2;
    u8 *temp_r4;
    void *temp_r5;
    void *temp_r5_4;
    void *var_r0;
    void *var_r3;

    fn_800D6DB4();
    temp_r4 = (unsigned char *) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), void **, 0x64));
    fn_800D6D7C((s32) arg0, (s32) (temp_r4 + 0x40), M2C_FIELD(temp_r4, s32 *, 0x38));
    temp_r5 = M2C_FIELD(arg0, void **, 0x10);
    fn_800D6D7C((s32) arg0, M2C_FIELD(temp_r5, s32 *, 0xE8), (s32) M2C_FIELD(temp_r5, u16 *, 0xEC));
    fn_800D6CA0(arg0, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_800D6C24();
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 4), u16 *, 0x44) & 8) {
        goto block_2;
    }
    fn_800D6CA0(arg0, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
block_2:
    lbl_803861D0 = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0x30) = (M2C_UNK *) (arg0 + 0x2C);
    M2C_FIELD(arg0, u8 *, 0x34) = 0U;
    lbl_803861D8 = M2C_FIELD(arg0, void **, 4);
    *((s32 *) &lbl_803861DC) = arg0;
    lbl_803861E0 = M2C_FIELD(arg0, void **, 0x10);
    goto loop_15;
block_3:
    goto loop_10;
block_4:
    if (!(M2C_FIELD(temp_r5_2, u8 *, 5) & (1 << temp_r6))) {
        goto block_9;
    }
    var_r4 = M2C_FIELD(temp_r5_2, M2C_UNK **, 0);
    var_r0 = temp_r5_2 + ((M2C_FIELD(arg0, u8 *, 0x35) * temp_r6) + 8);
    if (var_r4 == NULL) {
        goto block_7;
    }
    goto block_8;
block_7:
    var_r4 = (M2C_UNK *) 0;
block_8:
    lbl_803861E4 = var_r4;
    goto block_17;
block_9:
    M2C_FIELD(arg0, u8 *, 0x34) = (u8) (M2C_FIELD(arg0, u8 *, 0x34) + 1);
loop_10:
    temp_r6 = M2C_FIELD(arg0, u8 *, 0x34);
    if (temp_r6 < (u8) M2C_FIELD(temp_r5_2, u8 *, 4)) {
        goto block_4;
    }
    var_r4_2 = 0U;
    goto loop_13;
block_12:
    var_r4_2 += 1;
    M2C_FIELD(arg0, M2C_UNK **, 0x30) = (M2C_UNK *) *M2C_FIELD(arg0, M2C_UNK **, 0x30);
loop_13:
    if (var_r4_2 < (u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), u8 *, 0x76)) {
        goto block_12;
    }
    M2C_FIELD(arg0, u8 *, 0x34) = 0U;
loop_15:
    temp_r5_2 = (int *) (*M2C_FIELD(arg0, M2C_UNK **, 0x30));
    if (temp_r5_2 != NULL) {
        goto block_3;
    }
    var_r0 = (void *) 0;
block_17:
    var_r3 = var_r0;
    goto loop_33;
block_18:
    fn_800DED4C((u32) var_r3);
    M2C_FIELD(arg0, u8 *, 0x34) = (u8) (M2C_FIELD(arg0, u8 *, 0x34) + 1);
    goto loop_31;
block_19:
    goto loop_26;
block_20:
    if (!(M2C_FIELD(temp_r5_3, u8 *, 5) & (1 << temp_r6_2))) {
        goto block_25;
    }
    var_r4_3 = M2C_FIELD(temp_r5_3, M2C_UNK **, 0);
    var_r3 = temp_r5_3 + ((M2C_FIELD(arg0, u8 *, 0x35) * temp_r6_2) + 8);
    if (var_r4_3 == NULL) {
        goto block_23;
    }
    goto block_24;
block_23:
    var_r4_3 = (M2C_UNK *) 0;
block_24:
    lbl_803861E4 = var_r4_3;
    goto loop_33;
block_25:
    M2C_FIELD(arg0, u8 *, 0x34) = (u8) (M2C_FIELD(arg0, u8 *, 0x34) + 1);
loop_26:
    temp_r6_2 = M2C_FIELD(arg0, u8 *, 0x34);
    if (temp_r6_2 < (u8) M2C_FIELD(temp_r5_3, u8 *, 4)) {
        goto block_20;
    }
    var_r4_4 = 0U;
    goto loop_29;
block_28:
    var_r4_4 += 1;
    M2C_FIELD(arg0, M2C_UNK **, 0x30) = (M2C_UNK *) *M2C_FIELD(arg0, M2C_UNK **, 0x30);
loop_29:
    if (var_r4_4 < (u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), u8 *, 0x76)) {
        goto block_28;
    }
    M2C_FIELD(arg0, u8 *, 0x34) = 0U;
loop_31:
    temp_r5_3 = (int *) (*M2C_FIELD(arg0, M2C_UNK **, 0x30));
    if (temp_r5_3 != NULL) {
        goto block_19;
    }
    var_r3 = (void *) 0;
loop_33:
    if (var_r3 != NULL) {
        goto block_18;
    }
    temp_r5_4 = M2C_FIELD(arg0, void **, 4);
    if (M2C_FIELD(temp_r5_4, u16 *, 0x44) & 8) {
        goto block_36;
    }
    var_r3 = (void *) (fn_800D6B68(M2C_FIELD(temp_r5_4, f32 *, 0x188) + (f32) (s8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), u8 *, 0xEF)));
block_36:
    return (u32) var_r3;
}
