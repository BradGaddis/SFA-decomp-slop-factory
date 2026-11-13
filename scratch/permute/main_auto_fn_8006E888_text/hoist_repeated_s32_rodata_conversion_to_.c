#include "types.h"

extern void *lbl_80385DD0;
extern s32 lbl_80385DE4;
extern const f32 lbl_80387DE8;
extern const f32 lbl_80387DEC;
extern const f32 lbl_80387E14;

void fn_8006E888(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    u8 sp_frame[192] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s16 *)(sp_frame - 0x10))
#define arg_sp14 (*(u16 *)(sp_frame - 0xC))
#define arg_sp20 (*(M2C_UNK *)(sp_frame + 0x0))
#define arg_sp2C (*(f32 *)(sp_frame + 0xC))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x10))
#define arg_sp3C (*(f32 *)(sp_frame + 0x1C))
#define arg_sp40 (*(M2C_UNK *)(sp_frame + 0x20))
#define arg_sp4C (*(M2C_UNK *)(sp_frame + 0x2C))
#define arg_sp7C (*(M2C_UNK *)(sp_frame + 0x5C))

    f32 temp_f30;
    f32 temp_f31;
    s16 temp_r0;
    s16 temp_r20;
    s16 var_r25;
    s32 var_r21;
    s32 var_r26;
    s32 var_r30;
    s32 var_r31;
    u32 temp_r0_2;
    u32 temp_r3;
    u32 var_r27;
    u32 var_r28;
    u8 *temp_r29;

    __typeof__(fn_800134B4(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0))) __m2c_bw1;
    if ((void *) !lbl_80385DD0) {
        goto block_31;
    }
    temp_r29 = (unsigned char *) (M2C_FIELD(lbl_80385DD0, s32 *, 8) + (arg0 * 0x30));
    var_r27 = M2C_FIELD(temp_r29, u32 *, 0x14);
    var_r28 = M2C_FIELD(temp_r29, u32 *, 0x18);
    if (var_r27 == 0U) {
        goto block_31;
    }
    if (var_r28 != 0U) {
        goto block_4;
    }
    return;
block_4:
    fn_8016106C((s32) arg2, 3);
    if (fn_80160E14(arg2, -1U, (u32) &arg_sp20) == 0) {
        goto block_31;
    }
    if (fn_80160E14(arg1, -1U, (u32) &arg_sp30) == 0) {
        goto block_31;
    }
    var_r31 = 0;
    var_r26 = 0;
    arg_sp10 = 0;
    var_r21 = 0;
    arg_sp10 = 0;
    arg_sp14 = 0;
    goto loop_30;
block_7:
    temp_r3 = M2C_FIELD(temp_r29, u32 *, 0x20);
    if (temp_r3 == 0U) {
        goto block_9;
    }
    var_r25 = M2C_FIELD(var_r31 + temp_r3, M2C_UNK *, 0);
    goto block_10;
block_9:
    var_r25 = temp_r0;
block_10:
    temp_r0_2 = M2C_FIELD(temp_r29, u32 *, 0x1C);
    if (temp_r0_2 == 0U) {
        goto block_13;
    }
    if (fn_80068ABC(temp_r0_2 + var_r21, 0, ((s32)0), ((s32)0)) != 0) {
        goto block_13;
    }
    var_r26 += var_r25;
    var_r21 += 0x10;
    var_r31 += 2;
    var_r27 += var_r25 * 0xC;
    var_r28 += var_r25 * 6;
    goto loop_30;
block_13:
    temp_f31 = lbl_80387DEC;
    var_r26 = 0;
    var_r30 = 0;
    goto loop_28;
block_14:
    fn_800139B8((s32) &arg_sp7C, (s32) var_r28, 2, (s32) var_r27);
    temp_r20 = (a = (s32) lbl_80385DE4;   /* once, before the first call that uses it */ >> 1) + var_r30;
    if ((s32) (!arg3)) {
        goto block_16;
    }
    arg_sp10 = temp_r20;
    goto block_17;
block_16:
    arg_sp14 = temp_r20;
block_17:
    fn_800139B8((s32) &arg_sp4C, (s32) &arg_sp10, 0, 0);
    __m2c_bw1 = (fn_800134B4(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
    fn_80070C78(&arg_sp40, (s32) (u32) (u64) fn_80013454((*( f32 *)(void *)&__m2c_bw1), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)), ((s32)0));
    temp_f30 = ((s32)0);
    ((s32)0);
    if (temp_f30 != temp_f31) {
        goto block_27;
    }
    fn_80162610(0);
    if (!(temp_f30 < lbl_80387DEC)) {
        goto block_20;
    }
    goto block_25;
block_20:
    ((s32)0);
    if (temp_f30 >= lbl_80387DE8) {
        goto block_22;
    }
    goto block_25;
block_22:
    ((s32)0);
    if (temp_f30 >= lbl_80387E14) {
        goto block_24;
    }
    goto block_25;
block_24:
block_25:
    fn_80016D70((s32) arg2, (s32) &arg_sp4C, ((s32)0));
    fn_80070C78(&arg_sp40, (s32) (u32) (u64) fn_80013454(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)), ((s32)0));
    ((s32)0);
    if (((s32)0) != lbl_80387DEC) {
        goto block_27;
    }
    fn_80162610(1);
    fn_80160D18(1, ((s32)0), ((s32)0));
    fn_80016D70((s32) arg1, (s32) &arg_sp7C, ((s32)0));
block_27:
    var_r27 += 0xC;
    var_r28 += 6;
    var_r30 += 0x3500;
    var_r26 += 1;
loop_28:
    if ((var_r26 < var_r25) != 0) {
        goto block_14;
    }
    var_r21 += 0x10;
    var_r31 += 2;
loop_30:
    temp_r0 = M2C_FIELD(temp_r29, s16 *, 0x12);
    if (temp_r0 > var_r26) {
        goto block_7;
    }
block_31:
    return;
}
