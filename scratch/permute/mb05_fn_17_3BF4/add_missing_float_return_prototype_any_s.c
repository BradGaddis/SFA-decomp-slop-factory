#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern void fn_17_3F2C();
extern void fn_17_4030();
extern void fn_17_40B4();
extern void fn_17_4220();
__declspec(section ".data") extern M2C_UNK lbl_17_data_70;
__declspec(section ".data") extern f32 lbl_17_rodata_178;
__declspec(section ".data") extern f32 lbl_17_rodata_17C;
__declspec(section ".data") extern const f32 lbl_17_rodata_180;
__declspec(section ".data") extern f32 lbl_17_rodata_184;
__declspec(section ".data") extern const f32 lbl_17_rodata_C0;
__declspec(section ".data") extern const f32 lbl_17_rodata_C8;
__declspec(section ".data") extern const f32 lbl_17_rodata_E0;
__declspec(section ".data") extern const f32 lbl_17_rodata_E4;
__declspec(section ".data") extern const f32 lbl_17_rodata_E8;
extern M2C_UNK lbl_802B2900;

void fn_17_3BF4(s32 arg0, s32 arg1, f32 farg0) {
    u16 s0;
    M2C_UNK *var_r30;
    M2C_UNK *var_r4;
    f32 temp_f1;
    f32 temp_f30;
    f32 temp_f30_2;
    s32 temp_r27;
    s32 temp_r31;
    s32 temp_r3_2;
    s32 temp_ret;
    s32 var_ctr;
    s32 var_r6;
    u32 temp_r3;
    u8 temp_r0;
    u8 var_r5;

    temp_r3 = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x1F0);
    if (temp_r3 == 0) {
        goto block_11;
    }
    var_r30 = NULL;
    temp_ret = fn_8003C9A4(0, (M2C_FIELD(&lbl_17_data_70, u8 *, 0x14) + M2C_FIELD(&lbl_17_data_70, u8 *, 0x2C) + M2C_FIELD(&lbl_17_data_70, u8 *, 0x44) + M2C_FIELD(&lbl_17_data_70, u8 *, 0x5C) + M2C_FIELD(&lbl_17_data_70, u8 *, 0x74)) - 1);
    temp_f1 = (*( f32 *)(void *)&(temp_ret));
    temp_r3_2 = temp_ret;
    var_r4 = &lbl_17_data_70;
    var_r6 = 0;
    var_r5 = M2C_FIELD(&lbl_17_data_70, u8 *, 0x14);
    var_ctr = 5;
loop_2:
    if ((s32) var_r5 <= temp_r3_2) {
        goto block_4;
    }
    var_r30 = (int *) ((u8 *)&lbl_17_data_70 + (var_r6 * 0x18));
    goto block_5;
block_4:
    temp_r0 = M2C_FIELD(var_r4, u8 *, 0x2C);
    var_r4 += 0x18;
    var_r6 += 1;
    var_r5 += temp_r0;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_2;
    }
block_5:
    if (var_r30 != NULL) {
        goto block_7;
    }
    var_r30 = &lbl_17_data_70;
block_7:
    fn_8002010C(temp_r3, 4U, temp_f1, ((s32)0));
    M2C_FIELD(temp_r3, M2C_UNK **, 0xC4) = (int *) (&fn_17_3F2C);
    M2C_FIELD(temp_r3, s8 *, 0xCC) = 6;
    M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_17_4220);
    M2C_FIELD(temp_r3, M2C_UNK **, 0x24) = (int *) (&fn_17_40B4);
    M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *) (&fn_17_4030);
    if ((u16) M2C_FIELD(var_r30, u16 *, 0x10) != 0) {
        goto block_9;
    }
    M2C_FIELD(temp_r3, s32 *, 0x10C) = 1;
    fn_8001F4C0((void *) temp_r3, 1);
    goto block_10;
block_9:
    M2C_FIELD(temp_r3, s32 *, 0x10C) = 0;
    fn_8001F4C0((void *) temp_r3, (s32) M2C_FIELD(var_r30, u16 *, 0x10));
block_10:
    M2C_FIELD(temp_r3, u16 *, 0xE4) = (u16) M2C_FIELD(var_r30, u16 *, 0x12);
    M2C_FIELD(temp_r3, s32 *, 0xA8) = (s32) M2C_FIELD(var_r30, s32 *, 0);
    M2C_FIELD(temp_r3, s32 *, 0x90) = 0;
    M2C_FIELD(temp_r3, s32 *, 0x94) = 0;
    temp_r31 = (s32) ((lbl_17_rodata_E0 * (lbl_17_rodata_E4 * (f32) arg1)) / lbl_17_rodata_E8);
    M2C_FIELD(temp_r3, s32 *, 0x98) = (s32) -temp_r31;
    M2C_FIELD(temp_r3, f32 *, 0xA4) = (f32) lbl_17_rodata_C8;
    M2C_FIELD(temp_r3, f32 *, 0xA0) = (f32) lbl_17_rodata_C8;
    M2C_FIELD(temp_r3, f32 *, 0x9C) = (f32) lbl_17_rodata_C8;
    M2C_FIELD(temp_r3, s8 *, 0xAC) = 4;
    M2C_FIELD(temp_r3, s32 *, 0x100) = (s32) M2C_FIELD(arg0, s32 *, 0x38);
    M2C_FIELD(temp_r3, s32 *, 0x104) = arg0;
    M2C_FIELD(temp_r3, s32 *, 0x108) = arg1;
    M2C_FIELD(temp_r3, s32 *, 0x110) = (s32) M2C_FIELD(var_r30, u16 *, 0xA);
    M2C_FIELD(temp_r3, f32 *, 0x114) = (f32) M2C_FIELD(var_r30, f32 *, 0xC);
    M2C_FIELD(temp_r3, s8 *, 0x118) = 0;
    temp_f30 = fn_8015F068(temp_r31);
    M2C_FIELD(temp_r3, f32 *, 0x11C) = (f32) ((lbl_17_rodata_178 + fn_8003C92C((s32) &lbl_17_rodata_17C, (s32) &lbl_17_rodata_C0)) * temp_f30);
    temp_f30_2 = fn_8015EFD0(temp_r31);
    M2C_FIELD(temp_r3, f32 *, 0x120) = (f32) ((lbl_17_rodata_178 + fn_8003C92C((s32) &lbl_17_rodata_17C, (s32) &lbl_17_rodata_C0)) * temp_f30_2);
    M2C_FIELD(temp_r3, f32 *, 0x124) = (f32) lbl_17_rodata_180;
    M2C_FIELD(temp_r3, f32 *, 0x128) = (f32) (lbl_17_rodata_178 * fn_8015F068(temp_r31));
    M2C_FIELD(temp_r3, f32 *, 0x12C) = (f32) (lbl_17_rodata_178 * fn_8015EFD0(temp_r31));
    M2C_FIELD(temp_r3, f32 *, 0x130) = (f32) (lbl_17_rodata_184 + M2C_FIELD(var_r30, f32 *, 4));
    M2C_FIELD(temp_r3, f32 *, 0x134) = farg0;
    M2C_FIELD(temp_r3, f32 *, 0x138) = (f32) lbl_17_rodata_C0;
    /* add `extern f32 fn_8003C8FC(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r27 = fn_8003C8FC((s32) &lbl_17_rodata_C0);
    M2C_FIELD(temp_r3, s32 *, 0x14C) = (s32) (fn_8003C9A4(0x100, 0x280) * temp_r27);
block_11:
    return;
}
