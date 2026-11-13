#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80014E84(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015D214(M2C_UNK);
extern "C" M2C_UNK fn_8015D840(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8017FBE4(M2C_UNK, M2C_UNK, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_802A2B50;
__declspec(section ".data") extern M2C_UNK lbl_802DD420;
extern "C" const f32 lbl_8038A8B0;
extern "C" const f32 lbl_8038A8B4;
extern "C" const f32 lbl_8038A8B8;
extern "C" f32 lbl_8038A8BC;

extern "C" void fn_80125804(u32 arg0, f32 farg0, f32 farg1, f32 farg2) {
    u8 sp_frame[64] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame + 0x0))
#define arg_sp10 (*(M2C_UNK *)(sp_frame + 0x10))

    M2C_UNK *var_r5_3;
    M2C_UNK *var_r6;
    M2C_UNK *var_r6_2;
    f32 temp_f1;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f0_4;
    f32 var_f0_5;
    f32 var_f0_6;
    s32 temp_r0;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_ctr_3;
    s32 var_r5;
    s32 var_r5_2;
    s32 var_r6_3;
    u32 temp_r3;
    u32 var_r4;
    u32 var_r7;
    u32 var_r7_2;

    if (arg0 == 0) {
        goto block_46;
    }
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x30);
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (temp_f1 == lbl_8038A8B0) {
        goto block_46;
    }
    temp_r0 = M2C_FIELD(arg0, u8 *, 0x44) & 0xF;
    if (temp_r0 == 1) {
        goto block_15;
    }
    if (temp_r0 >= 1) {
        goto block_23;
    }
    if (temp_r0 >= 0) {
        goto block_7;
    }
    goto block_23;
block_7:
    var_r7 = arg0;
    var_r6 = &lbl_802DD420;
    var_r5 = 0;
    var_ctr = 3;
loop_8:
    M2C_FIELD(var_r6, f32 *, 0) = (f32) M2C_FIELD(var_r7, f32 *, 0);
    M2C_FIELD(var_r6, f32 *, 4) = (f32) M2C_FIELD(var_r7, f32 *, 4);
    M2C_FIELD(var_r6, f32 *, 8) = (f32) M2C_FIELD(var_r7, f32 *, 8);
    M2C_FIELD(var_r6, f32 *, 0x10) = (f32) ((f32) M2C_FIELD(arg0, u8 *, 0x40) / lbl_8038A8B4);
    M2C_FIELD(var_r6, f32 *, 0x14) = (f32) ((f32) M2C_FIELD(arg0, u8 *, 0x41) / lbl_8038A8B4);
    M2C_FIELD(var_r6, f32 *, 0x18) = (f32) ((f32) M2C_FIELD(arg0, u8 *, 0x42) / lbl_8038A8B4);
    if (var_r5 != 1) {
        goto block_10;
    }
    var_f0 = ((f32) M2C_FIELD(arg0, u8 *, 0x43) / lbl_8038A8B4) * (temp_f1 / M2C_FIELD(arg0, f32 *, 0x38));
    goto block_11;
block_10:
    var_f0 = lbl_8038A8B0;
block_11:
    M2C_FIELD(var_r6, f32 *, 0x1C) = var_f0;
    var_r7 += 0xC;
    var_r5 += 1;
    var_r6 += 0x20;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_8;
    }
    if (!(M2C_FIELD(arg0, u8 *, 0x44) & 0x40)) {
        goto block_14;
    }
    M2C_FIELD(&lbl_802DD420, f32 *, 0) = (f32) lbl_8038A8B0;
    M2C_FIELD(&lbl_802DD420, f32 *, 4) = (f32) lbl_8038A8B0;
    M2C_FIELD(&lbl_802DD420, f32 *, 8) = (f32) lbl_8038A8B0;
block_14:
    goto block_40;
block_15:
    var_r7_2 = arg0;
    var_r6_2 = &lbl_802DD420;
    var_r5_2 = 0;
    var_ctr_2 = 3;
loop_16:
    M2C_FIELD(var_r6_2, f32 *, 0) = (f32) M2C_FIELD(var_r7_2, f32 *, 0);
    M2C_FIELD(var_r6_2, f32 *, 4) = (f32) M2C_FIELD(var_r7_2, f32 *, 4);
    M2C_FIELD(var_r6_2, f32 *, 8) = (f32) M2C_FIELD(var_r7_2, f32 *, 8);
    M2C_FIELD(var_r6_2, f32 *, 0x10) = (f32) ((f32) M2C_FIELD(arg0, u8 *, 0x40) / lbl_8038A8B4);
    M2C_FIELD(var_r6_2, f32 *, 0x14) = (f32) ((f32) M2C_FIELD(arg0, u8 *, 0x41) / lbl_8038A8B4);
    M2C_FIELD(var_r6_2, f32 *, 0x18) = (f32) ((f32) M2C_FIELD(arg0, u8 *, 0x42) / lbl_8038A8B4);
    if (var_r5_2 != 1) {
        goto block_18;
    }
    var_f0_2 = ((f32) M2C_FIELD(arg0, u8 *, 0x43) / lbl_8038A8B4) * (temp_f1 / M2C_FIELD(arg0, f32 *, 0x38));
    goto block_19;
block_18:
    var_f0_2 = lbl_8038A8B0;
block_19:
    M2C_FIELD(var_r6_2, f32 *, 0x1C) = var_f0_2;
    var_r7_2 += 0xC;
    var_r5_2 += 1;
    var_r6_2 += 0x20;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_16;
    }
    if (!(M2C_FIELD(arg0, u8 *, 0x44) & 0x40)) {
        goto block_22;
    }
    M2C_FIELD(&lbl_802DD420, f32 *, 0) = (f32) lbl_8038A8B0;
    M2C_FIELD(&lbl_802DD420, f32 *, 4) = (f32) lbl_8038A8B0;
    M2C_FIELD(&lbl_802DD420, f32 *, 8) = (f32) lbl_8038A8B0;
block_22:
    goto block_40;
block_23:
    var_r4 = arg0;
    var_r5_3 = &lbl_802DD420;
    var_r6_3 = 0;
    var_ctr_3 = 3;
loop_24:
    M2C_FIELD(var_r5_3, f32 *, 0) = (f32) M2C_FIELD(var_r4, f32 *, 0);
    M2C_FIELD(var_r5_3, f32 *, 4) = (f32) M2C_FIELD(var_r4, f32 *, 4);
    M2C_FIELD(var_r5_3, f32 *, 8) = (f32) M2C_FIELD(var_r4, f32 *, 8);
    if (var_r6_3 != 0) {
        goto block_26;
    }
    var_f0_3 = lbl_8038A8B8;
    goto block_27;
block_26:
    var_f0_3 = lbl_8038A8BC;
block_27:
    M2C_FIELD(var_r5_3, f32 *, 0x10) = var_f0_3;
    if (var_r6_3 != 1) {
        goto block_29;
    }
    var_f0_4 = lbl_8038A8B8;
    goto block_30;
block_29:
    var_f0_4 = lbl_8038A8BC;
block_30:
    M2C_FIELD(var_r5_3, f32 *, 0x14) = var_f0_4;
    if (var_r6_3 != 2) {
        goto block_32;
    }
    var_f0_5 = lbl_8038A8B8;
    goto block_33;
block_32:
    var_f0_5 = lbl_8038A8BC;
block_33:
    M2C_FIELD(var_r5_3, f32 *, 0x18) = var_f0_5;
    if (var_r6_3 != 1) {
        goto block_35;
    }
    var_f0_6 = ((f32) M2C_FIELD(arg0, u8 *, 0x43) / lbl_8038A8B4) * (temp_f1 / M2C_FIELD(arg0, f32 *, 0x38));
    goto block_36;
block_35:
    var_f0_6 = lbl_8038A8B0;
block_36:
    M2C_FIELD(var_r5_3, f32 *, 0x1C) = var_f0_6;
    var_r4 += 0xC;
    var_r5_3 += 0x20;
    var_r6_3 += 1;
    var_ctr_3 -= 1;
    if (var_ctr_3 != 0) {
        goto loop_24;
    }
    if (!(M2C_FIELD(arg0, u8 *, 0x44) & 0x40)) {
        goto block_39;
    }
    M2C_FIELD(&lbl_802DD420, f32 *, 0) = (f32) lbl_8038A8B0;
    M2C_FIELD(&lbl_802DD420, f32 *, 4) = (f32) lbl_8038A8B0;
    M2C_FIELD(&lbl_802DD420, f32 *, 8) = (f32) lbl_8038A8B0;
block_39:
block_40:
    temp_r3 = M2C_FIELD(arg0, u32 *, 0x24);
    if (temp_r3 == 0U) {
        goto block_42;
    }
    fn_8015D214((s32) temp_r3);
    goto block_43;
block_42:
    fn_80014E84((u32) &arg_sp10, arg0 + 0x28, 4U, (u32) &lbl_802A2B50);
    fn_8015D214((s32) &arg_sp10);
block_43:
    if (!(M2C_FIELD(arg0, u8 *, 0x44) & 0x40)) {
        goto block_45;
    }
    fn_8015D840(M2C_ERROR(/* Read from unset register $r3 */), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
block_45:
    fn_8017FBE4((s32) &lbl_802DD420, 3, 0);
block_46:
    return;
}
