#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8020A190;
extern const f32 lbl_803871EC;
extern const f32 lbl_80387240;
extern f32 lbl_80387248;

u32 fn_8002CC40(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    f32 __m2c_bw1;
    f32 __m2c_bw2;
    u8 sp_frame[192] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp40 (*(s32 *)(sp_frame + 0x20))
#define arg_sp50 (*(f32 *)(sp_frame + 0x30))
#define arg_sp54 (*(f32 *)(sp_frame + 0x34))
#define arg_sp58 (*(f32 *)(sp_frame + 0x38))
#define arg_sp60 (*(M2C_UNK *)(sp_frame + 0x40))
#define arg_sp68 (*(M2C_UNK *)(sp_frame + 0x48))
#define arg_spA0 (*(M2C_UNK *)(sp_frame + 0x80))
#define arg_spD0 (*(M2C_UNK *)(sp_frame + 0xB0))

    M2C_UNK *var_r27;
    M2C_UNK *var_r26;
    M2C_UNK *var_r28;
    f32 *var_r24;
    f32 *var_r25;
    f32 temp_f1;
    f32 temp_f31;
    f32 temp_f31_2;
    s32 *var_r23;
    s32 *var_r31;
    s32 *var_r5;
    s32 *var_r6;
    s32 temp_r0;
    s32 temp_r10;
    s32 temp_r7;
    s32 temp_r8;
    s32 var_ctr;
    s32 var_r22;
    s32 var_r24_2;
    s32 var_r9;
    u32 temp_ret;
    u32 var_r30;

    var_r30 = 0;
    fn_8015D1C4();
    fn_80020318(arg0 + 0x80);
    temp_ret = fn_8015F1BC(M2C_FIELD(arg0, f32 *, 0x200), M2C_FIELD(arg0, f32 *, 0x208));
    fn_8015D484(temp_ret, (*( f32 *)(void *)&(temp_ret)));
    arg_sp50 = lbl_803871EC;
    arg_sp54 = lbl_80387240;
    arg_sp58 = lbl_803871EC;
    fn_8015EA1C(&arg_sp50, &arg_sp50, M2C_ERROR(/* Unable to find stack arg 0x0 in block */), M2C_ERROR(/* Unable to find stack arg 0x4 in block */), M2C_ERROR(/* Unable to find stack arg 0x8 in block */));
    var_r31 = &arg_sp40;
    temp_f31 = lbl_803871EC;
    var_r28 = &lbl_8020A190;
    var_r23 = var_r31;
    var_r27 = &arg_spA0;
    var_r26 = &arg_spD0;
    var_r25 = &arg_sp30;
    var_r24 = &arg_sp20;
    var_r22 = 0;
loop_1:
    M2C_FIELD(var_r27, f32 *, 0) = (f32) M2C_FIELD(var_r28, f32 *, 0);
    M2C_FIELD(var_r27, f32 *, 4) = temp_f31;
    M2C_FIELD(var_r27, f32 *, 8) = (f32) M2C_FIELD(var_r28, f32 *, 8);
    fn_8015EAE8(var_r27, var_r27);
    __m2c_bw1 = (fn_80020510());
    *var_r25 = (*( f32 *)(void *)&__m2c_bw1);
    temp_f1 = fn_8015ECBC(var_r26, arg0 + 0x224);
    *var_r23 = var_r22;
    var_r22 += 1;
    var_r27 += 0xC;
    *var_r24 = temp_f1;
    var_r26 += 0xC;
    var_r25 += 4;
    var_r24 += 4;
    var_r23 += 4;
    var_r28 += 0xC;
    if (!(var_r22 < 4)) {
        return var_r30;
    }
        goto loop_1;
        }
        var_r6 = var_r31;
        var_r9 = 0;
        loop_3:
        temp_r10 = var_r9 + 1;
        var_r5 = &(&arg_sp40)[temp_r10];
        var_ctr = 4 - temp_r10;
        if (temp_r10 >= 4) {
        goto block_7;
        }
        loop_4:
        temp_r7 = *var_r6;
        temp_r8 = *var_r5;
        if (!((&arg_sp20)[temp_r7] < (&arg_sp20)[temp_r8])) {
        goto block_6;
        }
        *var_r6 = temp_r8;
        *var_r5 = temp_r7;
        block_6:
        var_r5 += 4;
        var_ctr -= 1;
        if (var_ctr != 0) {
        goto loop_4;
        }
        block_7:
        var_r9 += 1;
        var_r6 += 4;
        if (var_r9 < 3) {
        goto loop_3;
        }
        temp_f31_2 = lbl_803871EC;
        var_r24_2 = 0;
        loop_9:
        temp_r0 = *var_r31;
        __m2c_bw2 = (fn_80061F84((u32) &arg_sp50, (u32) (&arg_spD0 + (temp_r0 * 0xC)), (u32) &arg_sp60, arg0, 0x40CU, lbl_80387248, (&arg_sp30)[temp_r0]));
        if (!((*( f32 *)(void *)&__m2c_bw2) > temp_f31_2)) {
        goto block_11;
        }
        var_r30 += 1;
        fn_8015E8DC(&arg_sp10, &arg_spD0 + (*var_r31 * 0xC));
        M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + arg_sp10);
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg_sp14);
        M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + arg_sp18);
        arg_sp50 += arg_sp10;
        arg_sp54 += arg_sp14;
        arg_sp58 += arg_sp18;
        fn_8015ECBC(&arg_sp68, &arg_spA0 + (*var_r31 * 0xC));
        fn_8015E8DC(&arg_sp10, &arg_sp68);
        M2C_FIELD(arg0, f32 *, 0x20C) = (f32) (M2C_FIELD(arg0, f32 *, 0x20C) + arg_sp10);
        M2C_FIELD(arg0, f32 *, 0x210) = (f32) (M2C_FIELD(arg0, f32 *, 0x210) + arg_sp14);
        M2C_FIELD(arg0, f32 *, 0x214) = (f32) (M2C_FIELD(arg0, f32 *, 0x214) + arg_sp18);
        block_11:
        var_r24_2 += 1;
        var_r31 += 4;
        if (var_r24_2 < 4) {
        goto loop_9;
}
