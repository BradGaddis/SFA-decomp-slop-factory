#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80016D70(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80070B80(M2C_UNK);
extern "C" M2C_UNK fn_80070C78(void *, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80160E14(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8016106C(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80162610(M2C_UNK);

extern "C" M2C_UNK fn_80014854(void *);                     /* extern */
__declspec(section ".data") extern u8 lbl_802CF7C0;
extern "C" s32 lbl_80385AE8;
extern "C" s16 lbl_80385F98;
extern "C" u8 lbl_80385F9A;
extern "C" const f32 lbl_80388758;
extern "C" const f32 lbl_8038875C;
extern "C" f32 lbl_80388760;
extern "C" f32 lbl_80388764;
extern "C" const f32 lbl_80388768;
extern "C" const f32 lbl_8038876C;

extern "C" void fn_80097B80() {
    u8 sp_frame[64] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x90))
#define arg_sp10 (*(f32 *)(sp_frame - 0x80))
#define arg_sp14 (*(f32 *)(sp_frame - 0x7C))
#define arg_sp18 (*(f32 *)(sp_frame - 0x78))
#define arg_sp1C (*(f32 *)(sp_frame - 0x74))
#define arg_sp20 (*(M2C_UNK *)(sp_frame - 0x70))
#define arg_sp44 (*(f32 *)(sp_frame - 0x4C))
#define arg_sp48 (*(f32 *)(sp_frame - 0x48))
#define arg_sp4C (*(f32 *)(sp_frame - 0x44))

    s32 var_r20;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f31;
    s32 var_r18;
    s32 var_r19;
    f32 temp_f1;
    s32 var_r21;
    s32 var_r24;
    s32 var_r25;
    s32 var_r26;
    s32 var_r29;
    u8 *var_r27;
    u8 *var_r28;

    __typeof__(fn_80070B80(M2C_ERROR(/* Read from unset register $f1 */))) __m2c_bw1;
    if ((s8) lbl_80385F9A != 0) {
        goto block_2;
    }
    lbl_80385F98 = 0x1414;
    lbl_80385F9A = 1;
block_2:
    arg_sp10 = lbl_80388758;
    arg_sp14 = lbl_80388758;
    arg_sp18 = lbl_80388758;
    arg_sp1C = lbl_8038875C;
    fn_80160E14((u32) lbl_80385F98, -1U, (u32) &arg_sp10);
    fn_80014854(&arg_sp20);
    fn_80162610(0);
    fn_8016106C((s32) lbl_80385F98, 3);
    temp_f29 = lbl_8038876C;
    arg_sp48 = lbl_80388760;
    var_r21 = -2;
    temp_f31 = lbl_80388758;
    var_r24 = -0x40;
    temp_f27 = lbl_80388764;
    temp_f28 = lbl_80388768;
loop_3:
    var_r18 = -1;
    var_r25 = -0x10;
loop_4:
    var_r27 = &lbl_802CF7C0;
    var_r26 = var_r24;
    var_r20 = 0;
loop_5:
    var_r29 = var_r25;
    var_r28 = var_r27;
    var_r19 = 0;
loop_6:
    arg_sp4C = temp_f28 * (f32) (var_r26 - 0x10);
    arg_sp44 = (temp_f29 * (f32) (var_r29 - 8)) + (temp_f27 * (f32) (var_r20 & 1));
    fn_80070C78(&arg_sp44, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (M2C_ERROR(/* Read from unset register $f1 */) != temp_f31) {
        goto block_13;
    }
    __m2c_bw1 = (fn_80070B80(M2C_ERROR(/* Read from unset register $f1 */)));
    temp_f1 = (*( f32 *)(void *)&__m2c_bw1);
    if ((s8) *var_r28 == 0) {
        goto block_9;
    }
    goto block_10;
block_9:
block_10:
    if (!(lbl_80385AE8 & 1)) {
        goto block_12;
    }
block_12:
    fn_80016D70(a = (s32) lbl_80385F98;   /* once, before the first call that uses it */, (s32) &arg_sp20, M2C_ERROR(/* Read from unset register $r5 */));
block_13:
    var_r19 += 1;
    var_r28 += 1;
    var_r29 += 1;
    if (var_r19 < 0x10) {
        goto loop_6;
    }
    var_r20 += 1;
    var_r26 += 1;
    var_r27 += 0x10;
    if (var_r20 < 0x20) {
        goto loop_5;
    }
    var_r18 += 1;
    var_r25 += 0x10;
    if (var_r18 < 2) {
        goto loop_4;
    }
    var_r21 += 1;
    var_r24 += 0x20;
    if (var_r21 < 3) {
        goto loop_3;
    }
    return;
}
