#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A65A0;
extern const f32 lbl_8038709C;

u32 fn_80024FD4(u32 arg0, u32 arg1, f32 farg0) {
    u8 sp_frame[48] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp20 (*(M2C_UNK *)(sp_frame + 0x0))

    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f31;
    f32 var_f28;
    s16 temp_r29;
    s32 var_r30;
    u8 *temp_r4;
    u8 *var_r28;
    u8 *var_r31;

    f32 __m2c_bw1;
    f32 __m2c_bw2;
    var_r28 = NULL;
    fn_8015E8A8(&arg_sp20, arg0 + 0x10, arg0 + 4);
    __m2c_bw1 = (fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
    temp_f1 = (*( f32 *)(void *)&__m2c_bw1);
    ((s32)0);
    if (temp_f1 != lbl_8038709C) {
        goto block_2;
    }
    return 0U;
block_2:
    var_r31 = M2C_FIELD(&lbl_802A65A0, void **, 0);
    /* add `extern f32 fn_8015EFD0(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_f31 = fn_8015EFD0((s32) arg1);
    var_r30 = 0;
    var_f28 = temp_f1;
    temp_r29 = M2C_FIELD(&lbl_802A65A0, s16 *, 8);
    goto loop_11;
block_3:
    temp_r4 = M2C_FIELD(var_r31, void **, 0);
    if (temp_r4 == NULL) {
        goto block_10;
    }
    if ((u32) M2C_FIELD(temp_r4, u32 *, 0) != (u32) M2C_FIELD(var_r31, u32 *, 4)) {
        goto block_10;
    }
    if ((u32) M2C_FIELD(arg0, u32 *, 0) == (u32) temp_r4) {
        goto block_10;
    }
    if (!(M2C_FIELD(arg0, s32 *, 0x24) & M2C_FIELD(temp_r4, u16 *, 0xC8))) {
        goto block_10;
    }
    arg_sp10 = M2C_FIELD(var_r31, f32 *, 0x40);
    arg_sp14 = M2C_FIELD(var_r31, f32 *, 0x44);
    arg_sp18 = M2C_FIELD(var_r31, f32 *, 0x48);
    fn_8015E8A8(&arg_sp10, &arg_sp10, arg0 + 4);
    __m2c_bw2 = (fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
    temp_f1_2 = (*( f32 *)(void *)&__m2c_bw2);
    if (!(temp_f1_2 < var_f28)) {
        goto block_10;
    }
    ((s32)0);
    if ((fn_8015ECBC(&arg_sp20, &arg_sp10) / (temp_f1 * temp_f1_2)) != temp_f31) {
        goto block_10;
    }
    var_f28 = temp_f1_2;
    var_r28 = M2C_FIELD(var_r31, void **, 0);
block_10:
    var_r30 += 1;
    var_r31 += 0xA0;
loop_11:
    if (var_r30 < temp_r29) {
        goto block_3;
    }
    if (!(var_f28 < temp_f1)) {
        goto block_14;
    }
    return (u32) var_r28;
block_14:
    return 0U;
}
