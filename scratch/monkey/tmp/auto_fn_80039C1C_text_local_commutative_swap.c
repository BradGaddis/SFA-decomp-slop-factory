#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80225DF0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern u32 lbl_80385B14;
extern f32 lbl_80385CE8;
extern f32 lbl_80385CEC;
extern const f32 lbl_80387370;
extern const f32 lbl_80387380;
extern const f32 lbl_803873A8;
extern f32 lbl_803873C8;
extern f32 lbl_8038741C;

u32 fn_80039C1C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    u8 sp_frame[144] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s32 *)(sp_frame - 0x10))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp3C (*(f32 *)(sp_frame + 0x1C))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(s32 *)(sp_frame + 0x28))
#define arg_sp4C (*(s32 *)(sp_frame + 0x2C))
#define arg_sp50 (*(f32 *)(sp_frame + 0x30))
#define arg_sp54 (*(f32 *)(sp_frame + 0x34))
#define arg_sp58 (*(f32 *)(sp_frame + 0x38))
#define arg_sp5C (*(f32 *)(sp_frame + 0x3C))
#define arg_sp60 (*(s32 *)(sp_frame + 0x40))
#define arg_sp64 (*(s32 *)(sp_frame + 0x44))

    f32 var_f1;
    f32 var_f1_2;
    f32 var_f3;
    s16 temp_r27;
    s16 temp_r28;
    s16 temp_r31;
    s16 var_r26;
    s32 temp_r29;
    s32 var_r27;
    u32 var_r3;
    u32 var_r3_2;
    temp_r4 * u8;
    u8 *temp_r4_2;
    u8 *temp_r5;

    var_r3 = arg0;
    if ((u32) lbl_80385B14 < 4U) {
        switch (arg2) {
        case 4:
        case 8:
        case 9:
        case 11:
        case 15:
            arg_sp10 = 0;
block_8:
            temp_r28 = M2C_FIELD(arg1, s16 *, 0x1C);
            temp_r5 = (u8 *)&lbl_80225DF0 + 4;
            temp_r27 = M2C_FIELD(arg1, s16 *, 0x1E);
            arg_sp20 = (f32) temp_r28;
            arg_sp24 = (f32) temp_r27;
            arg_sp28 = lbl_803873A8;
            arg_sp30 = lbl_80387370;
            arg_sp34 = lbl_80387370;
            arg_sp38 = (f32) *(temp_r5 + (arg_sp10 << 5));
            arg_sp3C = (f32) M2C_FIELD(((u8 *)&lbl_80225DF0 + (arg_sp10 << 5)), s16 *, 6);
            if ((s32) arg3 == 0) {
                temp_r4 = (u8 *)&lbl_80225DF0 + 8;
                arg_sp40 = *(temp_r4 + (arg_sp10 << 5)) * lbl_80385CE8;
                arg_sp44 = *(temp_r4 + (arg_sp10 << 5)) * lbl_80385CEC;
            } else {
                temp_r4_2 = (u8 *)&8 + lbl_80225DF0;
                arg_sp40 = *(temp_r4_2 + (arg_sp10 << 5));
                arg_sp44 = *(temp_r4_2 + (arg_sp10 << 5));
            }
            arg_sp48 = 0;
            temp_r31 = *(temp_r5 + (arg_sp10 << 5));
            arg_sp4C = 0;
            arg_sp50 = M2C_FIELD(((u8 *)&lbl_80225DF0 + (arg_sp10 << 5)), f32 *, 0x10);
            arg_sp54 = M2C_FIELD(((u8 *)&lbl_80225DF0 + (arg_sp10 << 5)), f32 *, 0x14);
            arg_sp58 = M2C_FIELD(((u8 *)&lbl_80225DF0 + (arg_sp10 << 5)), f32 *, 0x18);
            arg_sp5C = M2C_FIELD(((u8 *)&lbl_80225DF0 + (arg_sp10 << 5)), f32 *, 0x1C);
            arg_sp60 = 0x01020004;
            arg_sp64 = *((u8 *)&lbl_80225DF0 + (arg_sp10 << 5));
            arg_sp28 -= lbl_8038741C;
            fn_8016F89C((u32) &arg_sp20);
            var_r26 = M2C_FIELD(((u8 *)&lbl_802A2B60 + (lbl_80385B14 * 0x48)), s16 *, 8);
            temp_r29 = (var_r26 >= 0x64) + 2;
            if ((s32) arg3 != 0) {
                var_f3 = lbl_80387380;
            } else {
                var_f3 = lbl_80385CE8;
            }
            if ((s32) arg3 != 0) {
                var_f1 = lbl_80387380;
            } else {
                var_f1 = lbl_80385CEC;
            }
            arg_sp20 = (f32) (s16) (((f32) (temp_r31 - M2C_FIELD(&lbl_80225DF0, s16 *, 0x44)) * var_f3) + (f32) temp_r28);
            arg_sp24 = (f32) (s16) -((lbl_803873C8 * var_f1) - (f32) temp_r27);
            arg_sp28 = lbl_803873A8;
            arg_sp30 = lbl_80387370;
            arg_sp34 = lbl_80387370;
            arg_sp38 = (f32) M2C_FIELD(&lbl_80225DF0, s16 *, 0x44);
            arg_sp3C = (f32) M2C_FIELD(&lbl_80225DF0, s16 *, 0x46);
            if ((s32) arg3 == 0) {
                arg_sp40 = M2C_FIELD(&lbl_80225DF0, f32 *, 0x48) * lbl_80385CE8;
                arg_sp44 = M2C_FIELD(&lbl_80225DF0, f32 *, 0x48) * lbl_80385CEC;
            } else {
                arg_sp40 = M2C_FIELD(&lbl_80225DF0, f32 *, 0x48);
                arg_sp44 = M2C_FIELD(&lbl_80225DF0, f32 *, 0x48);
            }
            arg_sp48 = 0;
            arg_sp4C = 0;
            arg_sp50 = M2C_FIELD(&lbl_80225DF0, f32 *, 0x50);
            arg_sp54 = M2C_FIELD(&lbl_80225DF0, f32 *, 0x54);
            arg_sp58 = M2C_FIELD(&lbl_80225DF0, f32 *, 0x58);
            arg_sp5C = M2C_FIELD(&lbl_80225DF0, f32 *, 0x5C);
            arg_sp60 = 0x01020004;
            arg_sp64 = M2C_FIELD(&lbl_80225DF0, s32 *, 0x40);
            arg_sp28 -= lbl_8038741C;
            if (var_r26 >= 0) {
                var_r3_2 = 0x66660000;
                var_r27 = 0;
loop_26:
                if (var_r27 < temp_r29) {
                    arg_sp30 = (f32) (M2C_FIELD(&lbl_80225DF0, s16 *, 0x44) * (var_r26 % 10));
                    fn_8016F89C((u32) &arg_sp20);
                    if ((s32) arg3 != 0) {
                        var_f1_2 = lbl_80387380;
                    } else {
                        var_f1_2 = lbl_80385CE8;
                    }
                    var_r27 += 1;
                    arg_sp20 = -(((f32) M2C_FIELD(&lbl_80225DF0, s16 *, 0x44) * var_f1_2) - arg_sp20);
                    var_r3_2 = (u32) (var_r26 / 10) >> 0x1FU;
                    var_r26 = (s16) (var_r26 / 10);
                    goto loop_26;
                }
                return var_r3_2;
            }
            arg_sp20 -= (f32) M2C_FIELD(&lbl_80225DF0, s16 *, 0x44);
            arg_sp30 = (f32) (M2C_FIELD(&lbl_80225DF0, s16 *, 0x44) * 0xA);
            arg_sp38 = (f32) (M2C_FIELD(&lbl_80225DF0, s16 *, 0x44) * 2);
            var_r3 = fn_8016F89C((u32) &arg_sp20);
            /* Duplicate return node #29. Try simplifying control flow for better match */
            return var_r3;
        case 7:
        case 10:
        case 12:
        case 14:
            arg_sp10 = 1;
            goto block_8;
        case 5:
        case 6:
            var_r3 = (u32) ((u8 *)&lbl_802A2B60 + (var_r3 * 0x48));
            if ((s8) M2C_FIELD(var_r3, u8 *, 0x11) == 0) {
                arg_sp10 = 1;
                goto block_8;
            }
            /* Duplicate return node #29. Try simplifying control flow for better match */
            return var_r3;
        case 13:
            return var_r3;
        }
    } else {
    default:
        return var_r3;
    }
}
