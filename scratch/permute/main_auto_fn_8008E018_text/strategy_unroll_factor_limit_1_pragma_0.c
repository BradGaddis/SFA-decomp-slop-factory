#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern M2C_UNK fn_80014854();
extern void fn_8008C92C(void *, void *, void *, void *, s32, s32, s32);
extern void fn_80160E14(u32, s32, void *);
extern void fn_800139B8(void *, void *, s32, s32);                        /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8020B3C0;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385F04;
extern const f32 lbl_80388550;
extern const f32 lbl_80388554;
extern const f32 lbl_80388558;
extern const f32 lbl_8038855C;
extern f32 lbl_80388564;
extern const f32 lbl_80388568;
extern const f32 lbl_8038856C;
extern const f32 lbl_80388570;

    extern void fn_8008DD70(void *);
    extern void fn_8008DD88(void *);
    extern void fn_8008DF40(void *);
    extern void fn_8008DFA0(void *);
u32 fn_8008E018(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, f32 farg0) {
    u8 sp_frame[144] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x10))
#define arg_sp10 (*(s16 *)(sp_frame + 0x00))
#define arg_sp14 (*(u16 *)(sp_frame + 0x04))
#define arg_sp18 (*(M2C_UNK *)(sp_frame + 0x08))
#define arg_sp30 (*(f32 *)(sp_frame + 0x20))
#define arg_sp34 (*(f32 *)(sp_frame + 0x24))
#define arg_sp38 (*(f32 *)(sp_frame + 0x28))
#define arg_sp40 (*(f32 *)(sp_frame + 0x30))
#define arg_sp44 (*(f32 *)(sp_frame + 0x34))
#define arg_sp48 (*(f32 *)(sp_frame + 0x38))
#define arg_sp4C (*(f32 *)(sp_frame + 0x3C))
#define arg_sp50 (*(f32 *)(sp_frame + 0x40))
#define arg_sp54 (*(f32 *)(sp_frame + 0x44))
#define arg_sp58 (*(f32 *)(sp_frame + 0x48))
#define arg_sp68 (*(M2C_UNK *)(sp_frame + 0x58))

    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f6;
    u32 temp_r3;
    u8 *temp_r25;
    f32 phi_f2;
    f32 phi_f2_2;

    if (!arg0) {
        return -1U;
    }
    if ((s16) M2C_FIELD(arg0, s16 *, 0x38) < 0xC) {
        fn_8008C92C((void *) arg2, (void *) &arg_sp50, (void *) &arg_sp18, (void *) &arg_sp30, 0, 0x40, 0);
        temp_f30 = ((arg_sp58 + (arg_sp50 + arg_sp54)) / lbl_80388568) - ((arg_sp38 + (arg_sp30 + arg_sp34)) / lbl_8038856C);
        if (temp_f30 > lbl_80388570) {
            arg_sp40 = lbl_80388550;
            arg_sp44 = lbl_80388550;
            arg_sp48 = lbl_80388550;
            arg_sp4C = lbl_8038855C;
            fn_80160E14(arg1, -1, (void *) &arg_sp40);
            temp_f1 = M2C_FIELD(arg3, f32 *, 8);
            temp_f2 = M2C_FIELD(arg2, f32 *, 4) - farg0;
            temp_f6 = M2C_FIELD(arg3, f32 *, 0);
            {
                f32 sq6 = temp_f6 * temp_f6;
                f32 sq1 = temp_f1 * temp_f1;
                f32 sq2 = temp_f2 * temp_f2;
                temp_f31 = temp_f30 * __fres((lbl_80388564 * sq2) + lbl_8038855C) * __fres(lbl_8038855C + sq6 + sq1);
            }
            if (temp_f31 > lbl_80388570) {
                temp_f1_2 = M2C_FIELD(arg3, f32 *, 4);
                temp_r25 = (unsigned char *) (arg0 + ((M2C_FIELD(arg0, s16 *, 0x38) * 0x48) + 0x3C));
                if (temp_f1_2 > lbl_80388550) {
                    temp_f3 = -__fres(temp_f1_2);
                    temp_f2_2 = temp_f6 * temp_f3;
                    phi_f2 = temp_f2_2;
                    if (temp_f2_2 > lbl_80388554) {
                        phi_f2 = lbl_80388554;
                    } else if (temp_f2_2 < lbl_80388558) {
                        phi_f2 = lbl_80388558;
                    }
                    M2C_FIELD(temp_r25, f32 *, 0) = (f32) lbl_8038855C;
                    M2C_FIELD(temp_r25, f32 *, 4) = phi_f2;
                    M2C_FIELD(temp_r25, f32 *, 8) = (f32) lbl_80388550;
                    M2C_FIELD(temp_r25, f32 *, 0xC) = (f32) M2C_FIELD(arg3, f32 *, 0);
                    M2C_FIELD(temp_r25, f32 *, 0x10) = (f32) M2C_FIELD(arg3, f32 *, 4);
                    M2C_FIELD(temp_r25, f32 *, 0x14) = (f32) M2C_FIELD(arg3, f32 *, 8);
                    temp_f2_3 = M2C_FIELD(arg3, f32 *, 8) * temp_f3;
                    phi_f2_2 = temp_f2_3;
                    if (temp_f2_3 > lbl_80388554) {
                        phi_f2_2 = lbl_80388554;
                    } else if (temp_f2_3 < lbl_80388558) {
                        phi_f2_2 = lbl_80388558;
                    }
                    M2C_FIELD(temp_r25, f32 *, 0x18) = (f32) lbl_80388550;
                    M2C_FIELD(temp_r25, f32 *, 0x1C) = phi_f2_2;
                    M2C_FIELD(temp_r25, f32 *, 0x20) = (f32) lbl_8038855C;
                } else {
                    fn_80014854(temp_r25);
                }
                switch ((s32) arg5) {
                case 0:
                    arg_sp10 = 0;
                    arg_sp10 = M2C_FIELD(arg4, s16 *, 2);
                    arg_sp14 = 0;
                    fn_800139B8((void *) &arg_sp68, (void *) &arg_sp10, 0, 0);
                    break;
                case 1:
                    fn_800139B8((void *) &arg_sp68, (void *) arg4, 0, 0);
                    break;
                }
                M2C_FIELD(temp_r25, f32 *, 0x24) = (f32) M2C_FIELD(arg2, f32 *, 0);
                M2C_FIELD(temp_r25, f32 *, 0x28) = (f32) M2C_FIELD(arg2, f32 *, 4);
                M2C_FIELD(temp_r25, f32 *, 0x2C) = (f32) M2C_FIELD(arg2, f32 *, 8);
                M2C_FIELD(temp_r25, f32 *, 0x30) = (f32) M2C_FIELD(arg3, f32 *, 0);
                M2C_FIELD(temp_r25, f32 *, 0x34) = (f32) M2C_FIELD(arg3, f32 *, 4);
                M2C_FIELD(temp_r25, f32 *, 0x38) = (f32) M2C_FIELD(arg3, f32 *, 8);
                M2C_FIELD(temp_r25, f32 *, 0x3C) = temp_f31;
                M2C_FIELD(temp_r25, s16 *, 0x44) = (s16) arg1;
                M2C_FIELD(temp_r25, f32 *, 0x40) = arg_sp4C;
                M2C_FIELD(arg0, s16 *, 0x38) = (s16) (M2C_FIELD(arg0, s16 *, 0x38) + 1);
            }
        }
        return 0U;
    }
    if ((u16) M2C_FIELD(arg0, u16 *, 8) != 0) {
        lbl_80385F04 += 1;
        return fn_8008E018(M2C_FIELD(arg0, u32 *, 0x18), arg1, arg2, arg3, arg4, arg5, farg0);
    }
    if ((s32) lbl_80385F04 < 0x10) {
        lbl_80385F04 += 1;
        temp_r3 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x400);
        if (temp_r3 != 0) {
            M2C_FIELD(temp_r3, s16 *, 0xE) = 0x39C;
            M2C_FIELD(temp_r3, void **, 0x1C) = (void *) &lbl_8020B3C0;
            M2C_FIELD(temp_r3, void **, 0x20) = (void *) fn_8008DFA0;
            M2C_FIELD(temp_r3, void **, 0x24) = (void *) fn_8008DF40;
            M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
            M2C_FIELD(temp_r3, void **, 0x2C) = (void *) fn_8008DD88;
            M2C_FIELD(temp_r3, void **, 0x28) = (void *) fn_8008DD70;
            M2C_FIELD(temp_r3, s16 *, 0x38) = 0;
        }
        return fn_8008E018(temp_r3, arg1, arg2, arg3, arg4, arg5, farg0);
    }
    return -1U;
}
