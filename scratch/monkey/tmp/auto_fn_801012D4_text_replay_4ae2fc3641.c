#include "types.h"

extern s32 fn_800FAF2C();            /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8025B960;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2E54;
__declspec(section ".data") extern M2C_UNK lbl_802D7DF8;
__declspec(section ".data") extern M2C_UNK lbl_802D80D0;
__declspec(section ".data") extern M2C_UNK lbl_802D94D0;
extern s32 lbl_80385B14;
extern f32 lbl_803862F8;
extern f32 lbl_803862FC;
extern f32 lbl_80386308;
extern f32 lbl_8038630C;
extern s16 lbl_80386318;
extern u8 lbl_8038631C[];
extern f32 lbl_80386320;
extern f32 lbl_80386324;
extern const f32 lbl_80389D50;
extern const f32 lbl_80389D54;
extern const f32 lbl_80389D5C;
extern const f32 lbl_80389D60;
extern const f32 lbl_80389D64;
extern const f32 lbl_80389D70;
extern const f32 lbl_80389D74;
extern const f32 lbl_80389D78;

u32 fn_801012D4(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    u8 sp_frame[128] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))

    M2C_UNK *var_r26;
    M2C_UNK *var_r3;
    f32 temp_f31;
    f32 var_f1;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r18;
    s32 temp_r24;
    s32 temp_r25;
    s32 temp_r27;
    s32 temp_r3;
    s32 temp_ret_2;
    s32 var_r22;
    u32 temp_r4;
    u32 temp_ret;
    u8 *temp_r23;

    temp_r24 = lbl_80385B14;
    temp_r23 = (u8 *)&lbl_802D94D0 + (temp_r24 * 0x38);
    temp_r25 = temp_r24 * 0x48;
    var_r3 = (int *) ((u8 *)&lbl_802D80D0 + (M2C_FIELD(temp_r23, s16 *, 0x34) * 0x28));
    if ((s32) arg2 != (s32) M2C_FIELD(var_r3, s32 *, 0x18)) {
        if (((s32) arg2 == 1) && ((u16) M2C_FIELD(temp_r23, u16 *, 0x18) == 3) && ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0x14)) {
            fn_80177900(0x80000002U);
            temp_ret = fn_80176098(lbl_80389D50, lbl_80389D50, lbl_80389D50, lbl_80389D50);
            fn_80176218(1U, (u32) (u64) temp_ret, (*( f32 *)(void *)&(temp_ret)));
            fn_800FADE0(lbl_803862F8, lbl_803862FC, lbl_80389D70, lbl_80386308, lbl_8038630C);
            M2C_FIELD(arg0, s32 *, 0x40) = 0x01020010;
            M2C_FIELD(arg0, f32 *, 0x20) = (f32) (M2C_FIELD(arg0, f32 *, 0x20) * lbl_80386320);
            M2C_FIELD(arg0, f32 *, 0x24) = (f32) (M2C_FIELD(arg0, f32 *, 0x24) * lbl_80386320);
            fn_8016F89C(arg0);
            fn_80177900(0x80000002U);
        }
        var_r26 = &lbl_802D80D0;
        var_r3 = &lbl_8025B960;
        temp_r27 = temp_r24 * 4;
        temp_f31 = lbl_80389D50;
        var_r22 = 0;
loop_47:
        if (var_r22 < (s16) lbl_80386318) {
            if ((temp_f31 == M2C_FIELD(var_r26, f32 *, 0xC)) && (temp_f31 == M2C_FIELD(var_r26, f32 *, 0x10)) && ((s32) arg2 == (s32) M2C_FIELD(var_r26, s32 *, 0x18)) && ((s8) M2C_FIELD(var_r26, u8 *, 0x1C) == 0)) {
                fn_8015D214((s32) arg1);
                arg_sp20 = M2C_FIELD(var_r26, f32 *, 0);
                arg_sp24 = M2C_FIELD(var_r26, f32 *, 8);
                arg_sp28 = lbl_80389D5C;
                fn_8015EA1C(&arg_sp20, &arg_sp20, ((s32)0), ((s32)0), ((s32)0));
                M2C_FIELD(arg0, f32 *, 0) = (f32) (arg_sp20 + lbl_803862F8);
                M2C_FIELD(arg0, f32 *, 4) = (f32) ((arg_sp24 * *((u8 *)&lbl_802D7DF8 + temp_r27)) + lbl_803862FC);
                fn_800FADE0(arg_sp20 + lbl_803862F8, (arg_sp24 * *((u8 *)&lbl_802D7DF8 + temp_r27)) + lbl_803862FC, lbl_80389D70, lbl_80389D54, lbl_80389D54);
                M2C_FIELD(arg0, f32 *, 0x20) = farg0;
                M2C_FIELD(arg0, f32 *, 0x24) = farg1;
                if ((u16) M2C_FIELD(temp_r23, u16 *, 0x18) == 1) {
                    M2C_FIELD(arg0, s32 *, 0x28) = (s32) (M2C_FIELD(temp_r23, s32 *, 0x14) + 0x10000 + (0x8000 - M2C_FIELD(var_r26, s32 *, 0x14)));
                } else {
                    M2C_FIELD(arg0, s32 *, 0x28) = (s32) ((M2C_FIELD(temp_r23, s32 *, 0x14) + 0x10000 + (0x8000 - M2C_FIELD(var_r26, s32 *, 0x14))) - 0x8000);
                }
                M2C_FIELD(arg0, f32 *, 0x30) = farg2;
                M2C_FIELD(arg0, f32 *, 0x34) = farg3;
                M2C_FIELD(arg0, f32 *, 0x38) = farg4;
                M2C_FIELD(arg0, f32 *, 0x3C) = farg5;
                temp_r0 = M2C_FIELD(var_r26, s32 *, 0x18);
                if ((temp_r0 == 6) || (temp_r0 == 4) || (temp_r0 == 5)) {
                    M2C_FIELD(arg0, f32 *, 0x3C) = (f32) ((lbl_80389D64 * (lbl_80389D5C + fn_8015F068(M2C_FIELD(var_r26, s32 *, 0x24)))) + lbl_80389D60);
                }
                arg_sp10 = lbl_80389D5C;
                arg_sp14 = lbl_80389D5C;
                temp_ret_2 = fn_800FAF2C(arg0, arg0 + 4, &arg_sp14, &arg_sp10);
                temp_r3 = temp_ret_2;
                temp_r4 = (u32) (u64) temp_ret_2;
                M2C_FIELD(arg0, f32 *, 0x20) = (f32) (M2C_FIELD(arg0, f32 *, 0x20) * arg_sp14);
                M2C_FIELD(arg0, f32 *, 0x24) = (f32) (M2C_FIELD(arg0, f32 *, 0x24) * arg_sp10);
                M2C_FIELD(arg0, f32 *, 0x20) = (f32) (M2C_FIELD(arg0, f32 *, 0x20) * lbl_80386324);
                M2C_FIELD(arg0, f32 *, 0x24) = (f32) (M2C_FIELD(arg0, f32 *, 0x24) * lbl_80386324);
                temp_r18 = (s8) M2C_FIELD(((u8 *)&lbl_802A2B60 + temp_r25), u8 *, 0x13) == 1;
                var_f1 = fn_800FB900(temp_r3, (s32) temp_r4);
                if (var_f1 >= M2C_FIELD(lbl_8038631C + ((temp_r18 * 4) + 0x4C), M2C_UNK *, 0)) {
                    temp_r0_2 = M2C_FIELD(var_r26, s32 *, 0x18);
                    if (temp_r0_2 < 0x15) {
                        if (temp_r0_2 != 1) {
                            goto block_25;
                        }
                        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) != 0x14) {
                            var_f1 = lbl_80389D74;
                            M2C_FIELD(arg0, f32 *, 0x20) = (f32) (M2C_FIELD(arg0, f32 *, 0x20) * var_f1);
                            M2C_FIELD(arg0, f32 *, 0x24) = (f32) (M2C_FIELD(arg0, f32 *, 0x24) * var_f1);
                        }
                    } else if (temp_r0_2 < 0x19) {

                    } else {
block_25:
                        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
                            var_f1 = lbl_80389D78;
                            M2C_FIELD(arg0, f32 *, 0x20) = (f32) (M2C_FIELD(arg0, f32 *, 0x20) * var_f1);
                            M2C_FIELD(arg0, f32 *, 0x24) = (f32) (M2C_FIELD(arg0, f32 *, 0x24) * var_f1);
                        } else {
                            var_f1 = lbl_80389D74;
                            M2C_FIELD(arg0, f32 *, 0x20) = (f32) (M2C_FIELD(arg0, f32 *, 0x20) * var_f1);
                            M2C_FIELD(arg0, f32 *, 0x24) = (f32) (M2C_FIELD(arg0, f32 *, 0x24) * var_f1);
                        }
                    }
                }
                if ((u8) M2C_FIELD(&lbl_802A2E54, u8 *, 5) == 7) {
                    if (((s32) arg2 == 7) && ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 8) == 0)) {
                        M2C_FIELD(arg0, s32 *, 0x44) = (s32) M2C_FIELD(&lbl_8025B960, s32 *, 0x68);
                    } else if (((s32) arg2 == 8) && ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 8) == 1)) {
                        M2C_FIELD(arg0, s32 *, 0x44) = (s32) M2C_FIELD(&lbl_8025B960, s32 *, 0x6C);
                    } else if (((s32) arg2 == 9) && ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 8) == 2)) {
                        M2C_FIELD(arg0, s32 *, 0x44) = (s32) M2C_FIELD(&lbl_8025B960, s32 *, 0x70);
                    } else if (((s32) arg2 == 0xA) && ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 8) == 3)) {
                        M2C_FIELD(arg0, s32 *, 0x44) = (s32) M2C_FIELD(&lbl_8025B960, s32 *, 0x74);
                    }
                }
                if ((s32) M2C_FIELD(var_r26, s32 *, 0x18) == 1) {
                    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0x14) {
                        var_r3 = (int *) (fn_800FED24(arg0, (u32) var_r22, var_f1));
                    } else {
                        var_r3 = (int *) (fn_8016F89C(arg0));
                    }
                } else {
                    var_r3 = (int *) (fn_8016F89C(arg0));
                }
            }
            var_r26 += 0x28;
            var_r22 += 1;
            goto loop_47;
        }
    }
    return (u32) var_r3;
}
