#pragma ppc_unroll_factor_limit 1
#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80016D70(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80068ABC(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80070C78(void *, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015EFD0(M2C_UNK);
extern "C" M2C_UNK fn_8015F068(M2C_UNK);
extern "C" M2C_UNK fn_80160E14(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8016106C(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80162610(M2C_UNK);

extern "C" M2C_UNK fn_80014854(void *);                     /* extern */
extern "C" void *lbl_80385DD0;
extern "C" s32 lbl_80385DE4;
extern "C" M2C_UNK lbl_80385DEC;
extern "C" const f32 lbl_80387DE8;
extern "C" f32 lbl_80387DEC;
extern "C" const f32 lbl_80387DF0;
extern "C" const f32 lbl_80387E14;
extern "C" const f32 lbl_80387F58;
extern "C" f32 lbl_80387F6C;

extern "C" void fn_8006E57C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, f32 farg0) {
    u8 sp_frame[164] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp1C (*(f32 *)(sp_frame - 0x4))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp2C (*(M2C_UNK *)(sp_frame + 0xC))
#define arg_sp50 (*(f32 *)(sp_frame + 0x30))
#define arg_sp54 (*(f32 *)(sp_frame + 0x34))
#define arg_sp58 (*(f32 *)(sp_frame + 0x38))

    f32 temp_f1;
    f32 temp_f26;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_ret;
    s16 temp_r0;
    s16 var_r24;
    s32 temp_r23;
    s32 var_r25;
    s32 var_r26;
    s32 var_r28;
    s32 var_r29;
    u32 temp_r0_2;
    u32 temp_r3;
    u32 var_r27;
    u32 var_r5;
    u8 *temp_r31;
    u8 *var_r30;

    var_r5 = arg2;
    if ((void *) lbl_80385DD0 == NULL) {
        goto block_31;
    }
    temp_r31 = (unsigned char *) (M2C_FIELD(lbl_80385DD0, s32 *, 8) + (arg0 * 0x30));
    var_r30 = (unsigned char *) (M2C_FIELD(temp_r31, void **, 0x14));
    if (var_r30 == NULL) {
        goto block_31;
    }
    if ((s32) var_r5 < 0) {
        goto block_7;
    }
    if (!(*((u8 *)&lbl_80385DEC + (arg1 * 4)) > lbl_80387DEC)) {
        goto block_5;
    }
    goto block_6;
block_5:
    var_r5 = arg3;
block_6:
    var_r27 = var_r5;
    goto block_8;
block_7:
    var_r27 = (u32) M2C_FIELD(temp_r31, s16 *, 0);
block_8:
    if (fn_80160E14(var_r27, -1U, (u32) &arg_sp10) == 0) {
        goto block_31;
    }
    if ((s32) arg5 == 0) {
        goto block_11;
    }
    fn_8016106C((s32) var_r27, 3);
block_11:
    fn_80162610((s32) arg4);
    fn_80014854((void *)(&arg_sp2C));
    var_r26 = 0;
    var_r29 = 0;
    var_r28 = 0;
    goto loop_30;
block_12:
    temp_r3 = M2C_FIELD(temp_r31, u32 *, 0x20);
    if (temp_r3 == 0U) {
        goto block_14;
    }
    var_r24 = M2C_FIELD(temp_r3 + var_r28, M2C_UNK *, 0);
    goto block_15;
block_14:
    var_r24 = temp_r0;
block_15:
    temp_r0_2 = M2C_FIELD(temp_r31, u32 *, 0x1C);
    if (temp_r0_2 == 0U) {
        goto block_18;
    }
    if (fn_80068ABC(temp_r0_2 + var_r29, 0, ((s32)0), ((s32)0)) != 0) {
        goto block_18;
    }
    var_r26 += var_r24;
    var_r29 += 0x10;
    var_r28 += 2;
    var_r30 += var_r24 * 0xC;
    goto loop_30;
block_18:
    temp_f29 = lbl_80387F58;
    var_r25 = 0;
    temp_f30 = lbl_80387F6C;
    temp_f31 = lbl_80387DF0;
    temp_f26 = lbl_80387DEC;
    goto loop_28;
block_19:
    temp_f2 = M2C_FIELD(var_r30, f32 *, 0);
    arg_sp50 = temp_f2;
    arg_sp54 = M2C_FIELD(var_r30, f32 *, 4);
    temp_f1 = M2C_FIELD(var_r30, f32 *, 8);
    arg_sp58 = temp_f1;
    temp_r23 = (s32) ((temp_f29 * temp_f2) - (temp_f30 * temp_f1));
    arg_sp50 += farg0 * fn_8015F068(temp_r23 + ((s32) lbl_80385DE4 >> 3));
    arg_sp54 += farg0 * (temp_f31 * fn_8015F068(temp_r23 + ((s32) lbl_80385DE4 >> 1)));
    /* add `extern f32 fn_8015EFD0(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_8015EFD0(temp_r23 + ((s32) lbl_80385DE4 >> 4));
    arg_sp58 += farg0 * temp_ret;
    arg_sp20 = arg_sp10 + M2C_FIELD(var_r30, f32 *, 0);
    arg_sp24 = arg_sp14 + M2C_FIELD(var_r30, f32 *, 4);
    arg_sp28 = arg_sp18 + M2C_FIELD(var_r30, f32 *, 8);
    fn_80070C78((void *)(&arg_sp20),(M2C_UNK)((s32) (u32) (*( u64 *)(void *)&(temp_ret))),((s32)0));
    ((s32)0);
    if (((s32)0) != temp_f26) {
        goto block_27;
    }
    if (!(((s32)0) < temp_f26)) {
        goto block_22;
    }
    goto block_26;
block_22:
    ((s32)0);
    if (((s32)0) != lbl_80387DE8) {
        goto block_24;
    }
    goto block_26;
block_24:
    ((s32)0);
    if (((s32)0) != lbl_80387E14) {
        goto block_26;
    }
block_26:
    fn_80016D70((s32) var_r27, (s32) &arg_sp2C, ((s32)0));
block_27:
    var_r30 += 0xC;
    var_r26 += 1;
    var_r25 += 1;
loop_28:
    if (var_r25 < var_r24) {
        goto block_19;
    }
    var_r29 += 0x10;
    var_r28 += 2;
loop_30:
    temp_r0 = M2C_FIELD(temp_r31, s16 *, 0x12);
    if (var_r26 < temp_r0) {
        goto block_12;
    }
block_31:
    return;
}
