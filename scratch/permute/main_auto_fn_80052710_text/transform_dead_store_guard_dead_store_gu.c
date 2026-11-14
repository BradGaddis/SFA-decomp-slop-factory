#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern u32 fn_80047C18();             /* extern */
extern f32 lbl_80385B00;
extern const f32 lbl_80387918;
extern f32 lbl_80387934;
extern const f32 lbl_8038793C;
extern const f32 lbl_8038796C;
extern const f32 lbl_80387994;
extern f32 lbl_80387998;

u32 fn_80052710(u32 arg0) {
    M2C_UNK sp70;
    M2C_UNK sp4C;
    M2C_UNK sp28;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    s16 spC;
    s16 spA;
    s16 sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 var_f0;
    f32 var_f1;
    u32 var_r3;
    void *temp_r6;

    f32 __m2c_bw1;
    u8 *sp24;
    u8 *sp20;
    __typeof__(fn_80054840(arg0)) __m2c_bw2;
    __typeof__(fn_80052F80(arg0)) __m2c_bw3;
    if ((s32) M2C_FIELD(arg0, s32 *, 0x2AC) != 0) {
        goto block_2;
    }
    fn_80045D54(arg0);
    M2C_FIELD(arg0, s32 *, 0x2AC) = (s32) (M2C_FIELD(arg0, s32 *, 0x2AC) + 1);
block_2:
    fn_80054C98(arg0, ((s32)0), ((s32)0), M2C_FIELD(arg0, f32 *, 0x134), M2C_FIELD(arg0, f32 *, 0x138), ((s32)0), ((s32)0), ((s32)0));
    M2C_FIELD(arg0, f32 *, 0x2E0) = (f32) ((M2C_FIELD(arg0, f32 *, 0x304) * lbl_80385B00) + M2C_FIELD(arg0, f32 *, 0x2E0));
    var_f1 = M2C_FIELD(arg0, f32 *, 0x13C);
    if (!(var_f1 < lbl_80387918)) {
        goto block_4;
    }
    var_f1 = -var_f1;
block_4:
    M2C_FIELD(arg0, f32 *, 0x2E4) = var_f1;
    var_f0 = lbl_80387934;
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x2E4);
    if (!(temp_f1 > var_f0)) {
        goto block_6;
    }
    goto block_7;
block_6:
    *((s32 *) &var_f0) = temp_f1;
block_7:
    M2C_FIELD(arg0, f32 *, 0x2E4) = var_f0;
    __m2c_bw2 = (fn_80054840(arg0));
    __m2c_bw1 = (fn_80054264(arg0, (*( f32 *)(void *)&__m2c_bw2), ((s32)0)));
    fn_80053628(arg0, (*( f32 *)(void *)&__m2c_bw1), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    temp_r6 = M2C_FIELD(arg0, void **, 0x2B0);
    sp8 = (s16) M2C_FIELD(temp_r6, s32 *, 0x20);
    spA = (s16) M2C_FIELD(temp_r6, s32 *, 0x24);
    spC = (s16) M2C_FIELD(temp_r6, s32 *, 0x28);
    fn_8001295C((s32) &sp28, (s32) &sp8, 4);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x34) != 1) {
        goto block_9;
    }
    sp10 = M2C_FIELD(arg0, f32 *, 0x2B4) + M2C_FIELD(arg0, f32 *, 0x364);
    sp14 = M2C_FIELD(arg0, f32 *, 0x2B8) + M2C_FIELD(arg0, f32 *, 0x368);
    sp18 = M2C_FIELD(arg0, f32 *, 0x2BC) + M2C_FIELD(arg0, f32 *, 0x36C);
    fn_800131C4(&sp1C, &sp10, &sp28);
    sp8 = (s16) (lbl_8038796C * (M2C_FIELD(arg0, f32 *, 0x2D8) - M2C_FIELD(arg0, f32 *, 0x360)));
    goto block_10;
block_9:
    fn_800131C4(&sp1C, arg0 + 0x2B4, &sp28);
    sp8 = (s16) (lbl_8038796C * M2C_FIELD(arg0, f32 *, 0x2D8));
block_10:
    spA = 0x8000 - (s32) (lbl_8038796C * M2C_FIELD(arg0, f32 *, 0x2DC));
    spC = (s16) (lbl_8038796C * M2C_FIELD(arg0, f32 *, 0x2E0));
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x2B0), f32 *, 0) + sp1C);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x2B0), f32 *, 4) + (u32) sp20);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x2B0), f32 *, 8) + (u32) sp24);
    fn_8001295C((s32) &sp4C, (s32) &sp8, 4);
    fn_80013228(&sp70, &sp4C, &sp28);
    fn_80011F78((u32) &sp70, (u32) &sp8, ((s32)0), ((s32)0), ((s32)0));
    M2C_FIELD(arg0, s32 *, 0x90) = (s32) sp8;
    M2C_FIELD(arg0, s32 *, 0x94) = (s32) spA;
    if (M2C_FIELD(arg0, s32 *, 0x94)) M2C_FIELD(arg0, s32 *, 0x98) = (s32) spC;
    sp10 = M2C_FIELD(arg0, f32 *, 0x2B4);
    sp14 = M2C_FIELD(arg0, f32 *, 0x2B8);
    sp18 = M2C_FIELD(arg0, f32 *, 0x2BC);
    fn_800131C4(&sp1C, &sp10, &sp28);
    M2C_FIELD(arg0, f32 *, 0x348) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x2B0), f32 *, 0) + sp1C);
    if (M2C_FIELD(arg0, f32 *, 0x348)) M2C_FIELD(arg0, f32 *, 0x34C) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x2B0), f32 *, 4) + (u32) sp20);
    M2C_FIELD(arg0, f32 *, 0x350) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x2B0), f32 *, 8) + (u32) sp24);
    sp14 += lbl_8038793C;
    fn_800131C4(&sp1C, &sp10, &sp28);
    M2C_FIELD(arg0, f32 *, 0x338) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x2B0), f32 *, 0) + sp1C);
    M2C_FIELD(arg0, f32 *, 0x33C) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x2B0), f32 *, 4) + (u32) sp20);
    M2C_FIELD(arg0, f32 *, 0x340) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x2B0), f32 *, 8) + (u32) sp24);
    __m2c_bw3 = (fn_80052F80(arg0));
    var_r3 = fn_80046ABC(arg0, (*( f32 *)(void *)&__m2c_bw3), ((s32)0), ((s32)0));
    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x2E0);
    if (temp_f1_2 < lbl_80387994) {
        goto block_12;
    }
    if (!(temp_f1_2 > lbl_80387998)) {
        goto block_13;
    }
block_12:
    M2C_FIELD(arg0, f32 *, 0x2E0) = fn_8003C7E8((s32) var_r3);
    M2C_FIELD(arg0, u8 *, 0x10D) = (u8) (M2C_FIELD(arg0, u8 *, 0x10D) & ~8);
    var_r3 = fn_80047C18(arg0, 0, 0);
block_13:
    return var_r3;
}
