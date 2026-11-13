#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8020A150;
__declspec(section ".data") extern M2C_UNK lbl_802A2B50;
extern f32 lbl_803871EC;
extern const f32 lbl_803871F0;
extern const f32 lbl_80387200;
extern f32 lbl_80387220;

u32 fn_8002C8E4(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    f32 __m2c_bw1;
    u8 sp_frame[32] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp3C (*(M2C_UNK *)(sp_frame + 0x1C))
#define arg_sp40 (*(s16 *)(sp_frame + 0x20))
#define arg_sp50 (*(f32 *)(sp_frame + 0x30))
#define arg_sp54 (*(f32 *)(sp_frame + 0x34))
#define arg_sp58 (*(f32 *)(sp_frame + 0x38))

    M2C_UNK *var_r28;
    M2C_UNK *var_r31;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f4;
    f32 var_f29;
    s32 var_r22;
    s32 var_r22_2;
    u32 var_r21;
    u32 var_r23;
    u32 var_r24;
    u32 var_r25;
    u32 var_r26;
    u32 var_r27;
    u32 var_r27_2;

    fn_8015D214(arg0 + 0x40);
    var_r27 = arg0;
    var_r31 = &lbl_8020A150;
    var_r22 = 0;
    var_r28 = &lbl_8020A150;
loop_1:
    fn_8015EA1C(var_r27 + 0x23C, var_r28, M2C_ERROR(/* Unable to find stack arg 0x0 in block */), M2C_ERROR(/* Unable to find stack arg 0x4 in block */), M2C_ERROR(/* Unable to find stack arg 0x8 in block */));
    var_r22 += 1;
    var_r27 += 0xC;
    var_r28 += 0xC;
    if (!(var_r22 < 4)) {
        return var_r21;
    }
        goto loop_1;
        }
        temp_f30 = lbl_803871EC;
        temp_f31 = lbl_80387220;
        var_r27_2 = arg0;
        M2C_FIELD(arg2, f32 *, 0) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
        var_r26 = arg0;
        var_r25 = arg3;
        var_r24 = arg3;
        var_r23 = arg0;
        var_r21 = 0;
        var_r22_2 = 0;
        M2C_FIELD(arg2, f32 *, 4) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
        M2C_FIELD(arg2, f32 *, 8) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
        loop_3:
        arg_sp30 = M2C_FIELD(var_r27_2, f32 *, 0x23C);
        temp_f1 = M2C_FIELD(arg0, f32 *, 0x84);
        temp_f2 = M2C_FIELD(var_r27_2, f32 *, 0x240);
        if (!(temp_f1 > temp_f2)) {
        goto block_5;
        }
        arg_sp34 = lbl_80387200 + temp_f1;
        goto block_6;
        block_5:
        arg_sp34 = lbl_80387200 + temp_f2;
        block_6:
        arg_sp38 = M2C_FIELD(var_r27_2, f32 *, 0x244);
        temp_f0 = M2C_FIELD(arg0, f32 *, 0x2B4);
        if (!(temp_f0 < temp_f30)) {
        goto block_10;
        }
        if (var_r22_2 == 0) {
        goto block_9;
        }
        if (var_r22_2 != 3) {
        goto block_14;
        }
        block_9:
        goto block_14;
        block_10:
        if (!(temp_f0 > temp_f30)) {
        goto block_14;
        }
        if (var_r22_2 == 1) {
        goto block_13;
        }
        if (var_r22_2 != 2) {
        goto block_14;
        }
        block_13:
        block_14:
        temp_f1_2 = fn_800317AC(0x2FD);
        M2C_FIELD(var_r26, f32 *, 0x28C) = temp_f1_2;
        __m2c_bw1 = (fn_80066520((u32) &arg_sp30, (u32) &arg_sp3C, arg0, 8U, temp_f1_2));
        temp_f1_3 = (*( f32 *)(void *)&__m2c_bw1) + M2C_FIELD(var_r26, f32 *, 0x28C);
        M2C_FIELD(var_r25, f32 *, 0) = arg_sp50;
        M2C_FIELD(var_r25, f32 *, 4) = arg_sp54;
        M2C_FIELD(var_r25, f32 *, 8) = arg_sp58;
        M2C_FIELD(var_r24, s16 *, 0x40) = arg_sp40;
        var_f29 = M2C_FIELD(var_r27_2, f32 *, 0x240) - temp_f1_3;
        if (!(var_f29 < temp_f30)) {
        goto block_16;
        }
        var_f29 = temp_f30;
        block_16:
        if (!(var_f29 > temp_f31)) {
        goto block_18;
        }
        var_f29 = temp_f31;
        block_18:
        temp_f1_4 = var_f29;
        if (temp_f31 != var_f29) {
        goto block_21;
        }
        temp_f0_2 = M2C_FIELD(var_r23, f32 *, 0x390);
        if (temp_f31 == temp_f0_2) {
        goto block_25;
        }
        var_f29 = temp_f0_2;
        goto block_25;
        block_21:
        if (lbl_803871EC != var_f29) {
        goto block_25;
        }
        if (temp_f31 != M2C_FIELD(var_r23, f32 *, 0x390)) {
        goto block_25;
        }
        if (temp_f31 != M2C_FIELD(var_r23, f32 *, 0x394)) {
        goto block_25;
        }
        var_f29 = temp_f31;
        block_25:
        M2C_FIELD(var_r23, f32 *, 0x394) = (f32) M2C_FIELD(var_r23, f32 *, 0x390);
        M2C_FIELD(var_r23, f32 *, 0x390) = temp_f1_4;
        if (!(var_f29 < temp_f31)) {
        goto block_27;
        }
        fn_8015E8DC(&arg_sp20, arg0 + 0x1F4);
        var_r21 += 1;
        temp_f4 = (lbl_80387220 - var_f29) / lbl_80387220;
        M2C_FIELD(var_r27_2, f32 *, 0x23C) = (f32) (M2C_FIELD(var_r27_2, f32 *, 0x23C) + arg_sp20);
        M2C_FIELD(var_r27_2, f32 *, 0x240) = (f32) (M2C_FIELD(var_r27_2, f32 *, 0x240) + arg_sp24);
        M2C_FIELD(var_r27_2, f32 *, 0x244) = (f32) (M2C_FIELD(var_r27_2, f32 *, 0x244) + arg_sp28);
        M2C_FIELD(var_r26, f32 *, 0x27C) = var_f29;
        M2C_FIELD(arg2, f32 *, 4) = (f32) ((lbl_803871F0 * (temp_f4 * temp_f4)) + M2C_FIELD(arg2, f32 *, 4));
        M2C_FIELD(var_r26, f32 *, 0x26C) = (f32) lbl_80387220;
        M2C_FIELD(var_r24, s16 *, 0x48) = 1;
        goto block_28;
        block_27:
        fn_8015E8DC(&arg_sp10, arg0 + 0x1F4);
        M2C_FIELD(var_r27_2, f32 *, 0x23C) = (f32) (M2C_FIELD(var_r27_2, f32 *, 0x23C) + arg_sp10);
        M2C_FIELD(var_r27_2, f32 *, 0x240) = (f32) (M2C_FIELD(var_r27_2, f32 *, 0x240) + arg_sp14);
        M2C_FIELD(var_r27_2, f32 *, 0x244) = (f32) (M2C_FIELD(var_r27_2, f32 *, 0x244) + arg_sp18);
        M2C_FIELD(var_r26, f32 *, 0x27C) = (f32) lbl_80387220;
        M2C_FIELD(arg2, f32 *, 0) = (f32) ((M2C_FIELD(var_r31, f32 *, 0) * lbl_80387220) + M2C_FIELD(arg2, f32 *, 0));
        M2C_FIELD(arg2, f32 *, 8) = (f32) ((M2C_FIELD(var_r31, f32 *, 8) * lbl_80387220) + M2C_FIELD(arg2, f32 *, 8));
        M2C_FIELD(var_r24, s16 *, 0x48) = 0;
        block_28:
        var_r22_2 += 1;
        var_r26 += 4;
        var_r25 += 0xC;
        var_r24 += 2;
        var_r23 += 8;
        var_r31 += 0xC;
        var_r27_2 += 0xC;
        if (var_r22_2 < 4) {
        goto loop_3;
}
