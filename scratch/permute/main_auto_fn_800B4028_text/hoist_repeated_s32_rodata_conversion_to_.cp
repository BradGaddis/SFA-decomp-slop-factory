#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800C3AB8(M2C_UNK);
extern "C" M2C_UNK fn_800C3AF8(M2C_UNK);

extern "C" void *lbl_80386068;
extern "C" u8 *lbl_80386118;
extern "C" s32 lbl_80386124;
extern "C" const f32 lbl_80388FE4;
extern "C" const f32 lbl_80388FE8;
extern "C" const f32 lbl_80388FEC;
extern "C" f32 lbl_80388FF0;
extern "C" const f32 lbl_80388FF4;
extern "C" f32 lbl_80388FF8;
extern "C" const f32 lbl_80388FFC;
extern "C" const f32 lbl_80389038;

extern "C" u32 fn_800B4028(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6) {
    s32 var_r10;
    u8 var_r3;
    s32 var_r8;
    s32 var_r9_2;
    u32 var_r6;
    u32 var_r8_2;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r3_2;
    s32 var_r7;
    void **var_r11;
    void **var_r9;
    void *temp_r31;
    void *temp_r3;
    void *temp_r4;
    void *temp_r4_2;
    void *temp_r4_3;
    u8 *var_r5;
    u8 *var_r7_2;

    temp_r31 = lbl_80386118;
    if (temp_r31 == NULL) {
        goto block_29;
    }
    temp_r3 = M2C_FIELD(temp_r31, void **, 0x4C);
    if (temp_r3 == NULL) {
        goto block_11;
    }
    temp_r0 = M2C_FIELD(temp_r3, u8 *, 0xD);
    if (temp_r0 == 5) {
        goto block_11;
    }
    if (temp_r0 == 0) {
        goto block_11;
    }
    M2C_FIELD(temp_r31, f32 *, 0x6C) = (f32) lbl_80388FE8;
    if (fn_800C3AB8(M2C_FIELD(lbl_80386068, s32 *, 0x3C)) != 0U) {
        goto block_6;
    }
    fn_800C3AF8(M2C_FIELD(lbl_80386068, s32 *, 0x3C));
block_6:
    temp_r4 = M2C_FIELD(temp_r31, void **, 0x4C);
    temp_r0_2 = M2C_FIELD(temp_r4, u8 *, 0xD);
    if (temp_r0_2 == 5) {
        goto block_10;
    }
    if (temp_r0_2 == 0) {
        goto block_10;
    }
    temp_r3_2 = M2C_FIELD(temp_r4, u8 *, 0xE);
    if (temp_r3_2 >= 0xFFU) {
        goto block_10;
    }
    M2C_FIELD(temp_r4, u8 *, 0xE) = (u8) (temp_r3_2 + 1);
block_10:
    temp_r4_2 = M2C_FIELD(temp_r31, void **, 0x4C);
    M2C_FIELD(temp_r4_2, f32 *, 0x18) = (f32) (s8) M2C_FIELD(temp_r4_2, u8 *, 0xC);
    M2C_FIELD(M2C_FIELD(temp_r31, void **, 0x4C), u8 *, 0xD) = 4U;
block_11:
    temp_r4_3 = M2C_FIELD(temp_r31, void **, 0x4C);
    if (temp_r4_3 == NULL) {
        goto block_15;
    }
    var_r3 = 0;
    if ((s8) M2C_FIELD(temp_r4_3, u8 *, 0xC) != -1) {
        goto block_14;
    }
    var_r3 = 5;
block_14:
    M2C_FIELD(temp_r4_3, u8 *, 0xD) = var_r3;
    M2C_FIELD(temp_r31, void **, 0x4C) = NULL;
block_15:
    M2C_FIELD(temp_r31, f32 *, 0x3C) = (f32) lbl_80388FE8;
    M2C_FIELD(temp_r31, s16 *, 0x38) = 0;
    if (a = (s32) lbl_80386124;   /* once, before the first call that uses it */ == 0) {
        goto block_27;
    }
    if ((void *) lbl_80386118 == NULL) {
        goto block_27;
    }
    var_r9 = (void **) (lbl_80386118 + 0x40);
    if (var_r9 == NULL) {
        goto block_27;
    }
    lbl_80386124 = 0;
    var_r7 = 0;
    var_r8 = 0;
    goto loop_26;
block_19:
    var_r5 = (unsigned char *) (*var_r9);
    var_r6 = 0U;
    goto loop_24;
block_20:
    if ((s32) M2C_FIELD(var_r5, u8 *, 0xD) == 1) {
        goto block_22;
    }
    goto block_23;
block_22:
    M2C_FIELD(var_r5, u8 *, 0xD) = 0U;
block_23:
    var_r6 += 1;
    var_r5 += 0x20;
loop_24:
    if (var_r6 < (u32) *(var_r8 + (lbl_80386118 + 0x58))) {
        goto block_20;
    }
    var_r8 += 4;
    var_r7 += 1;
    var_r9 += 4;
loop_26:
    if (var_r7 < (s32) M2C_FIELD(lbl_80386118, u8 *, 0x68)) {
        goto block_19;
    }
block_27:
    if ((void *) lbl_80386118 == NULL) {
        goto block_29;
    }
    M2C_FIELD(lbl_80386118, s32 *, 0x388) = 1;
block_29:
    if ((void *) lbl_80386118 == NULL) {
        goto block_37;
    }
    var_r11 = (void **) (lbl_80386118 + 0x40);
    if (var_r11 == NULL) {
        goto block_37;
    }
    var_r9_2 = 0;
    var_r10 = 0;
    goto loop_36;
block_32:
    var_r8_2 = 0U;
    var_r7_2 = (unsigned char *) (*var_r11);
    goto loop_34;
block_33:
    M2C_FIELD(var_r7_2, s8 *, 0xE) = 0;
    var_r8_2 += 1;
    M2C_FIELD(var_r7_2, s8 *, 0xD) = 0;
    M2C_FIELD(var_r7_2, s8 *, 0xF) = 0;
    M2C_FIELD(var_r7_2, s16 *, 0x10) = 0;
    M2C_FIELD(var_r7_2, f32 *, 0x18) = (f32) lbl_80389038;
    M2C_FIELD(var_r7_2, f32 *, 0x14) = (f32) lbl_80389038;
    M2C_FIELD(var_r7_2, f32 *, 0x1C) = (f32) lbl_80389038;
    var_r7_2 += 0x20;
loop_34:
    if (var_r8_2 < (u32) *(var_r10 + (lbl_80386118 + 0x58))) {
        goto block_33;
    }
    var_r10 += 4;
    var_r9_2 += 1;
    var_r11 += 4;
loop_36:
    if (var_r9_2 < (s32) M2C_FIELD(lbl_80386118, u8 *, 0x68)) {
        goto block_32;
    }
block_37:
    if ((void *) lbl_80386118 == NULL) {
        goto block_39;
    }
    M2C_FIELD(lbl_80386118, s32 *, 0x80) = -1;
    M2C_FIELD(lbl_80386118, s32 *, 0x94) = 0x10100020;
    M2C_FIELD(lbl_80386118, f32 *, 0x140) = (f32) (lbl_80388FEC + (f32) M2C_FIELD(lbl_80386118, u16 *, 0x72));
    M2C_FIELD(lbl_80386118, f32 *, 0x144) = (f32) (lbl_80388FF0 + (f32) M2C_FIELD(lbl_80386118, u16 *, 0x74));
    M2C_FIELD(lbl_80386118, f32 *, 0x158) = (f32) lbl_80388FE4;
    M2C_FIELD(lbl_80386118, f32 *, 0x154) = (f32) lbl_80388FE4;
    M2C_FIELD(lbl_80386118, f32 *, 0x150) = (f32) lbl_80388FE4;
    M2C_FIELD(lbl_80386118, f32 *, 0x15C) = (f32) lbl_80388FE8;
    M2C_FIELD(lbl_80386118, f32 *, 0x160) = (f32) lbl_80388FE8;
    M2C_FIELD(lbl_80386118, f32 *, 0x164) = (f32) lbl_80388FE8;
    M2C_FIELD(lbl_80386118, f32 *, 0x170) = (f32) M2C_FIELD(lbl_80386118, f32 *, 0x140);
    M2C_FIELD(lbl_80386118, f32 *, 0x174) = (f32) M2C_FIELD(lbl_80386118, f32 *, 0x144);
    M2C_FIELD(lbl_80386118, s32 *, 0x178) = (s32) M2C_FIELD(lbl_80386118, s32 *, 0x148);
    M2C_FIELD(lbl_80386118, s32 *, 0x17C) = (s32) M2C_FIELD(lbl_80386118, s32 *, 0x14C);
    M2C_FIELD(lbl_80386118, f32 *, 0x180) = (f32) M2C_FIELD(lbl_80386118, f32 *, 0x150);
    M2C_FIELD(lbl_80386118, f32 *, 0x184) = (f32) M2C_FIELD(lbl_80386118, f32 *, 0x154);
    M2C_FIELD(lbl_80386118, f32 *, 0x188) = (f32) M2C_FIELD(lbl_80386118, f32 *, 0x158);
    M2C_FIELD(lbl_80386118, f32 *, 0x18C) = (f32) M2C_FIELD(lbl_80386118, f32 *, 0x15C);
    M2C_FIELD(lbl_80386118, f32 *, 0x190) = (f32) M2C_FIELD(lbl_80386118, f32 *, 0x160);
    M2C_FIELD(lbl_80386118, f32 *, 0x194) = (f32) M2C_FIELD(lbl_80386118, f32 *, 0x164);
    M2C_FIELD(lbl_80386118, s32 *, 0x198) = (s32) M2C_FIELD(lbl_80386118, s32 *, 0x168);
    M2C_FIELD(lbl_80386118, s32 *, 0x19C) = (s32) M2C_FIELD(lbl_80386118, s32 *, 0x16C);
    M2C_FIELD(lbl_80386118, f32 *, 0x1A0) = (f32) M2C_FIELD(lbl_80386118, f32 *, 0x140);
    M2C_FIELD(lbl_80386118, f32 *, 0x1A4) = (f32) M2C_FIELD(lbl_80386118, f32 *, 0x144);
    M2C_FIELD(lbl_80386118, s32 *, 0x1A8) = (s32) M2C_FIELD(lbl_80386118, s32 *, 0x148);
    M2C_FIELD(lbl_80386118, s32 *, 0x1AC) = (s32) M2C_FIELD(lbl_80386118, s32 *, 0x14C);
    M2C_FIELD(lbl_80386118, f32 *, 0x1B0) = (f32) M2C_FIELD(lbl_80386118, f32 *, 0x150);
    M2C_FIELD(lbl_80386118, f32 *, 0x1B4) = (f32) M2C_FIELD(lbl_80386118, f32 *, 0x154);
    M2C_FIELD(lbl_80386118, f32 *, 0x1B8) = (f32) M2C_FIELD(lbl_80386118, f32 *, 0x158);
    M2C_FIELD(lbl_80386118, f32 *, 0x1BC) = (f32) M2C_FIELD(lbl_80386118, f32 *, 0x15C);
    M2C_FIELD(lbl_80386118, f32 *, 0x1C0) = (f32) M2C_FIELD(lbl_80386118, f32 *, 0x160);
    M2C_FIELD(lbl_80386118, f32 *, 0x1C4) = (f32) M2C_FIELD(lbl_80386118, f32 *, 0x164);
    M2C_FIELD(lbl_80386118, s32 *, 0x1C8) = (s32) M2C_FIELD(lbl_80386118, s32 *, 0x168);
    M2C_FIELD(lbl_80386118, s32 *, 0x1CC) = (s32) M2C_FIELD(lbl_80386118, s32 *, 0x16C);
    M2C_FIELD(lbl_80386118, f32 *, 0x1D0) = (f32) M2C_FIELD(lbl_80386118, f32 *, 0x140);
    M2C_FIELD(lbl_80386118, f32 *, 0x1D4) = (f32) M2C_FIELD(lbl_80386118, f32 *, 0x144);
    M2C_FIELD(lbl_80386118, s32 *, 0x1D8) = (s32) M2C_FIELD(lbl_80386118, s32 *, 0x148);
    M2C_FIELD(lbl_80386118, s32 *, 0x1DC) = (s32) M2C_FIELD(lbl_80386118, s32 *, 0x14C);
    M2C_FIELD(lbl_80386118, f32 *, 0x1E0) = (f32) M2C_FIELD(lbl_80386118, f32 *, 0x150);
    M2C_FIELD(lbl_80386118, f32 *, 0x1E4) = (f32) M2C_FIELD(lbl_80386118, f32 *, 0x154);
    M2C_FIELD(lbl_80386118, f32 *, 0x1E8) = (f32) M2C_FIELD(lbl_80386118, f32 *, 0x158);
    M2C_FIELD(lbl_80386118, f32 *, 0x1EC) = (f32) M2C_FIELD(lbl_80386118, f32 *, 0x15C);
    M2C_FIELD(lbl_80386118, f32 *, 0x1F0) = (f32) M2C_FIELD(lbl_80386118, f32 *, 0x160);
    M2C_FIELD(lbl_80386118, f32 *, 0x1F4) = (f32) M2C_FIELD(lbl_80386118, f32 *, 0x164);
    M2C_FIELD(lbl_80386118, s32 *, 0x1F8) = (s32) M2C_FIELD(lbl_80386118, s32 *, 0x168);
    M2C_FIELD(lbl_80386118, s32 *, 0x1FC) = (s32) M2C_FIELD(lbl_80386118, s32 *, 0x16C);
    M2C_FIELD(lbl_80386118, f32 *, 0x170) = (f32) (M2C_FIELD(lbl_80386118, f32 *, 0x170) + lbl_80388FF4);
    M2C_FIELD(lbl_80386118, f32 *, 0x190) = (f32) lbl_80388FF8;
    M2C_FIELD(lbl_80386118, f32 *, 0x1A4) = (f32) (M2C_FIELD(lbl_80386118, f32 *, 0x1A4) + lbl_80388FFC);
    M2C_FIELD(lbl_80386118, f32 *, 0x1C4) = (f32) lbl_80388FF8;
    M2C_FIELD(lbl_80386118, f32 *, 0x1D0) = (f32) (M2C_FIELD(lbl_80386118, f32 *, 0x1D0) + lbl_80388FF4);
    M2C_FIELD(lbl_80386118, f32 *, 0x1D4) = (f32) (M2C_FIELD(lbl_80386118, f32 *, 0x1D4) + lbl_80388FFC);
    M2C_FIELD(lbl_80386118, f32 *, 0x1F0) = (f32) lbl_80388FF8;
    M2C_FIELD(lbl_80386118, f32 *, 0x1F4) = (f32) lbl_80388FF8;
block_39:
    return (u32) lbl_80386118;
}
