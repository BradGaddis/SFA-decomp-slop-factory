#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8001DB04(M2C_UNK);
extern "C" M2C_UNK fn_8016F89C(M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_80225D50;
__declspec(section ".data") extern M2C_UNK lbl_802B2530;
extern "C" M2C_UNK lbl_803851D8;
extern "C" s32 lbl_80385AFC;
extern "C" f32 lbl_80385B00;
extern "C" f32 lbl_80385CE8;
extern "C" f32 lbl_80385CEC;
extern "C" s32 lbl_80385D00;
extern "C" const f32 lbl_80387370;
extern "C" const f32 lbl_80387380;
extern "C" const f32 lbl_803873A8;
extern "C" f32 lbl_803873AC;
extern "C" f32 lbl_803873D0;
extern "C" const f32 lbl_80387418;
extern "C" const f32 lbl_8038741C;
extern "C" const f32 lbl_8038742C;
extern "C" const f32 lbl_80387430;
extern "C" f32 lbl_80387434;

extern "C" void fn_80039250(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0, f32 farg1, f32 farg2) {
    u8 sp_frame[192] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp2C (*(f32 *)(sp_frame + 0xC))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(s32 *)(sp_frame + 0x18))
#define arg_sp3C (*(s32 *)(sp_frame + 0x1C))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp4C (*(f32 *)(sp_frame + 0x2C))
#define arg_sp50 (*(s32 *)(sp_frame + 0x30))
#define arg_sp54 (*(s32 *)(sp_frame + 0x34))
#define arg_sp68 (*(s32 *)(sp_frame + 0x48))
#define arg_sp6C (*(s32 *)(sp_frame + 0x4C))

    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 var_f2;
    s16 temp_r3_4;
    s16 temp_r5_3;
    s16 temp_r5_4;
    s16 temp_r7;
    s16 var_r5;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r30;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 var_r17;
    s32 var_r24;
    u8 *temp_r18;
    s32 var_r3;
    u16 temp_r5;
    u16 temp_r6;
    u16 temp_r6_2;
    u16 var_r25;
    u16 var_r26;
    u32 temp_r3;
    u8 *temp_r4_3;
    u8 *temp_r27;
    u8 *temp_r28;
    u8 *temp_r29;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    s32 var_r27;
    u8 *temp_r4_4;
    u8 *temp_r5_2;
    u8 *temp_r8;

    if ((s32) arg0 >= 0) {
        if ((s32) arg0 >= 4) {
            return;
        }
        temp_r30 = arg0 << 5;
        temp_r18 = (u8 *)&lbl_802B2530 + temp_r30;
        M2C_FIELD(temp_r18, u16 *, 0xA) = 0U;
        /* add `extern f32 fn_8001DB04(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_r3 = fn_8001DB04(arg0);
        if ((temp_r3 != 0) && ((u8) M2C_FIELD(temp_r3, u8 *, 4) == 5)) {
            M2C_FIELD(temp_r18, u16 *, 0xA) = (u16) M2C_FIELD(temp_r3, u16 *, 0x24E);
            temp_r29 = (u8 *)&lbl_802B2530 + temp_r30;
            M2C_FIELD(temp_r29, u8 *, 0x1E) = 0U;
            if ((s32) arg4 != 2) {
                if ((s32) arg4 < 2) {
                    if ((s32) arg4) {
                        if ((s32) arg4 < 0) {
                            return;
                        }
                        temp_r6 = M2C_FIELD(temp_r3, u16 *, 0x24E);
                        var_r25 = 0xC80;
                        temp_r4 = 0x3200 - temp_r6;
                        M2C_FIELD(((u8 *)&temp_r30 + lbl_802B2530), s16 *, 0x10) = 0;
                        var_r24 = 2;
                        var_r26 = (temp_r6 - 0x3200) & ((temp_r4 - temp_r4) - !M2C_CARRY);
                        var_r27 = 3;
                        goto block_17;
                    }
                    temp_r6_2 = M2C_FIELD(temp_r3, u16 *, 0x24E);
                    temp_r3_2 = (u8 *)&lbl_802B2530 + temp_r30;
                    var_r25 = 0x640;
                    M2C_FIELD(temp_r3_2, s16 *, 0x10) = 0;
                    temp_r0 = 0x1900 - temp_r6_2;
                    M2C_FIELD(temp_r3_2, s32 *, 0xC) = 0;
                    var_r26 = (temp_r6_2 - 0x1900) & ((temp_r0 - temp_r0) - !M2C_CARRY);
                    var_r24 = -1;
                    var_r27 = 2;
                    goto block_17;
                }
                if ((s32) arg4 < 4) {
                    M2C_FIELD(temp_r29, u8 *, 0x1E) = 2U;
                    var_r26 = 0xFFFF;
                    var_r25 = 1;
                    var_r24 = 4;
                    var_r27 = 4;
                    goto block_17;
                }
            } else {
                temp_r5 = M2C_FIELD(temp_r3, u16 *, 0x24E);
                var_r25 = 0xC80;
                temp_r4_2 = 0x6400 - temp_r5;
                M2C_FIELD(temp_r29, u8 *, 0x1E) = 1U;
                var_r24 = 3;
                var_r26 = (temp_r5 - 0x6400) & ((temp_r4_2 - temp_r4_2) - !M2C_CARRY);
                var_r27 = 4;
block_17:
                temp_r5_2 = (unsigned char *) (*((u8 *)&lbl_803851D8 + (lbl_80385D00 * 4)));
                arg_sp10 = (f32) (s16) arg1;
                arg_sp18 = lbl_803873A8;
                arg_sp14 = (f32) (s16) arg2;
                arg_sp20 = lbl_80387370;
                arg_sp24 = lbl_80387370;
                arg_sp28 = (f32) M2C_FIELD(temp_r5_2, s16 *, 0x264);
                arg_sp2C = (f32) M2C_FIELD(temp_r5_2, s16 *, 0x266);
                temp_f0 = M2C_FIELD(temp_r5_2, f32 *, 0x268);
                arg_sp30 = temp_f0;
                arg_sp34 = temp_f0;
                arg_sp38 = 0;
                arg_sp3C = 0;
                arg_sp40 = M2C_FIELD(temp_r5_2, f32 *, 0x270);
                arg_sp44 = M2C_FIELD(temp_r5_2, f32 *, 0x274);
                arg_sp48 = M2C_FIELD(temp_r5_2, f32 *, 0x278);
                arg_sp4C = M2C_FIELD(temp_r5_2, f32 *, 0x27C);
                arg_sp50 = 0x01020004;
                arg_sp54 = M2C_FIELD(temp_r5_2, s32 *, 0x260);
                if (var_r24 >= 0) {
                    temp_r0_2 = var_r24 * 0x10;
                    arg_sp4C = lbl_80387380;
                    temp_r3_3 = (u8 *)&lbl_80225D50 + temp_r0_2;
                    arg_sp40 = *((u8 *)&lbl_80225D50 + temp_r0_2);
                    arg_sp44 = M2C_FIELD(temp_r3_3, f32 *, 4);
                    arg_sp48 = M2C_FIELD(temp_r3_3, f32 *, 8);
                }
                arg_sp6C = (s16) arg1 ^ 0x80000000;
                arg_sp68 = 0x43300000;
                arg_sp18 -= lbl_8038741C;
                arg_sp10 = -((lbl_80385CE8 * ((lbl_803873AC * (f32) M2C_FIELD(temp_r5_2, s16 *, 0x226)) + (f32) (s16) arg3)) - (f32) (s16) arg1);
                fn_8016F89C((u32) &arg_sp10);
                temp_r8 = (unsigned char *) (*((u8 *)&lbl_803851D8 + (lbl_80385D00 * 4)));
                temp_f0_2 = arg_sp10;
                temp_r5_3 = M2C_FIELD(temp_r8, s16 *, 0x244);
                temp_f0_3 = arg_sp14;
                arg_sp10 = (f32) (s16) arg1;
                arg_sp14 = (f32) (s16) arg2;
                arg_sp18 = lbl_803873A8;
                arg_sp20 = lbl_80387370;
                arg_sp24 = lbl_80387370;
                arg_sp28 = (f32) temp_r5_3;
                temp_r7 = M2C_FIELD(temp_r8, s16 *, 0x246);
                arg_sp2C = (f32) temp_r7;
                temp_f0_4 = M2C_FIELD(temp_r8, f32 *, 0x248);
                arg_sp30 = temp_f0_4;
                arg_sp34 = temp_f0_4;
                arg_sp38 = 0;
                arg_sp3C = 0;
                arg_sp40 = M2C_FIELD(temp_r8, f32 *, 0x250);
                temp_r3_4 = (s16) (lbl_80385CE8 * (f32) temp_r5_3);
                arg_sp44 = M2C_FIELD(temp_r8, f32 *, 0x254);
                arg_sp48 = M2C_FIELD(temp_r8, f32 *, 0x258);
                arg_sp4C = M2C_FIELD(temp_r8, f32 *, 0x25C);
                arg_sp50 = 0x01020004;
                arg_sp54 = M2C_FIELD(temp_r8, s32 *, 0x240);
                arg_sp10 = (f32) ((s16) temp_f0_2 - (temp_r3_4 * 4));
                temp_r28 = (u8 *)&lbl_80225D50 + (var_r27 * 0x10);
                temp_r27 = (u8 *)&lbl_80225D50 + (var_r24 * 0x10);
                arg_sp18 = lbl_803873A8 - lbl_8038741C;
                var_r17 = 0;
                arg_sp14 = (lbl_80385CEC * (f32) (M2C_FIELD(temp_r8, s16 *, 0x266) - temp_r7)) + (f32) (s16) temp_f0_3;
                do {
                    if ((var_r26 != 0) && ((s32) ((s32) var_r26 / (s32) var_r25) >= var_r17)) {
                        arg_sp40 = M2C_FIELD(temp_r28, f32 *, 0);
                        arg_sp44 = M2C_FIELD(temp_r28, f32 *, 4);
                        arg_sp48 = M2C_FIELD(temp_r28, f32 *, 8);
                        arg_sp4C = lbl_80387380;
                    } else if (var_r24 < 0) {
                        arg_sp40 = lbl_8038742C;
                        arg_sp44 = lbl_80387430;
                        arg_sp48 = lbl_80387434;
                        arg_sp4C = lbl_80387380;
                    } else {
                        arg_sp40 = M2C_FIELD(temp_r27, f32 *, 0);
                        arg_sp44 = M2C_FIELD(temp_r27, f32 *, 4);
                        arg_sp48 = M2C_FIELD(temp_r27, f32 *, 8);
                        arg_sp4C = lbl_80387380;
                    }
                    fn_8016F89C((u32) &arg_sp10);
                    var_r17 += 1;
                    arg_sp10 += (f32) temp_r3_4;
                } while (var_r17 < 4);
                if ((s32) arg4 != 0) {
                    temp_r4_3 = (u8 *)&lbl_802B2530 + temp_r30;
                    var_r3 = M2C_FIELD(temp_r4_3, s32 *, 0xC);
                    temp_r0_3 = (M2C_FIELD(temp_r29, u8 *, 0x1E) + 1) << 0xE;
                    if (var_r3 < temp_r0_3) {
                        var_r3 = (s32) ((lbl_803873D0 * lbl_80385B00) + (f32) var_r3);
                    } else if (var_r3 > temp_r0_3) {
                        var_r3 = temp_r0_3;
                    }
                    M2C_FIELD(temp_r4_3, s32 *, 0xC) = var_r3;
                }
                if ((u8) M2C_FIELD(temp_r29, u8 *, 0x1E) != 0) {
                    temp_r4_4 = (u8 *)&lbl_802B2530 + temp_r30;
                    temp_r5_4 = M2C_FIELD(temp_r4_4, s16 *, 0x10);
                    if (temp_r5_4 < 0x1400) {
                        if (0xA > temp_r5_4) {
                            var_f2 = lbl_80387380;
                        } else {
                            var_f2 = lbl_80387418;
                        }
                        var_r5 = (s16) (((f32) lbl_80385AFC * var_f2) + (f32) temp_r5_4);
                    } else {
                        var_r5 = 0;
                    }
                    M2C_FIELD(temp_r4_4, s16 *, 0x10) = var_r5;
                }
            }
        }
    }
}
