#include "types.h"

extern M2C_UNK fn_8001475C();                   /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8020B3D0;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385DE4;
extern s32 lbl_80385F0C;
extern const f32 lbl_80388578;
extern const f32 lbl_8038857C;
extern const f32 lbl_80388580;
extern f32 lbl_80388584;
extern const f32 lbl_80388588;
extern const f32 lbl_8038858C;
extern const f32 lbl_80388590;
extern const f32 lbl_80388594;
extern const f32 lbl_80388598;
extern const f32 lbl_8038859C;
extern f32 lbl_803885A0;
extern f32 lbl_803885A4;
extern const f32 lbl_803885A8;
extern const f32 lbl_803885AC;
extern const f32 lbl_803885B0;
extern const f32 lbl_803885B4;

    extern M2C_UNK fn_8008E480;
    extern M2C_UNK fn_8008E498;
    extern M2C_UNK fn_8008E5B0;
    extern M2C_UNK fn_8008E610;
u32 fn_8008E670(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    u8 sp_frame[80] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp1C (*(f32 *)(sp_frame - 0x4))

    f32 temp_f1;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f7;
    f32 var_f1;
    f32 var_f2;
    f32 var_f31;
    f32 var_f5;
    f32 var_f6;
    u32 temp_r3;
    u32 temp_ret;
    u8 *temp_r30;
    u8 *temp_r31;
    u8 *var_r3;

    var_f1 = farg0;
    var_f2 = farg1;
    var_f5 = farg4;
    var_f6 = farg5;
    if (!(arg0 != 0)) {
        return 0U;
    }
        goto block_2;
        }
        return -1U;
        block_2:
        var_r3 = M2C_FIELD(arg0, void **, 0x30C);
        temp_f4 = M2C_FIELD(arg2, f32 *, 0x24);
        temp_f3 = M2C_FIELD(arg2, f32 *, 0x2C);
        goto loop_7;
        block_3:
        var_f5 = temp_f3 - M2C_FIELD(var_r3, f32 *, 8);
        temp_f1 = M2C_FIELD(var_r3, f32 *, 0xC);
        var_f6 = temp_f4 - M2C_FIELD(var_r3, f32 *, 0);
        var_f1 = temp_f1 * temp_f1;
        var_f2 = (var_f6 * var_f6) + (var_f5 * var_f5);
        ((s32)0);
        if (var_f2 != var_f1) {
        goto block_6;
        }
        var_f1 = temp_f7 * temp_f7;
        ((s32)0);
        if (var_f2 != var_f1) {
        goto block_6;
        }
        var_f31 = M2C_FIELD(var_r3, f32 *, 4);
        goto block_9;
        block_6:
        var_r3 += 0x14;
        loop_7:
        temp_f7 = M2C_FIELD(var_r3, f32 *, 0x10);
        if (temp_f7 > lbl_80388578) {
        goto block_3;
        }
        var_f31 = lbl_8038857C;
        block_9:
        ((s32)0);
        if (var_f31 != lbl_8038857C) {
        goto block_11;
block_11:
    if ((s16) M2C_FIELD(arg0, s16 *, 0x38) >= 0xC) {
        goto block_15;
    }
    temp_f29 = (M2C_FIELD(arg2, f32 *, 0x28) - var_f31) / lbl_80388584;
    temp_f30 = lbl_80388580 * __fres((temp_f29 * temp_f29) + lbl_80388588);
    temp_f28 = (lbl_80388598 * fn_8015F068(((s32) lbl_80385DE4 >> 1) + (s32) ((lbl_8038858C * M2C_FIELD(arg2, f32 *, 0x24)) + (lbl_80388590 * M2C_FIELD(arg2, f32 *, 0x2C))))) + lbl_80388594;
    temp_f27 = (lbl_803885A0 * fn_8015F068(((s32) lbl_80385DE4 >> 1) + (s32) ((lbl_803885A4 * M2C_FIELD(arg2, f32 *, 0x24)) - (lbl_803885A8 * M2C_FIELD(arg2, f32 *, 0x2C))))) + lbl_8038859C;
    temp_f26 = (lbl_80388598 * fn_8015EFD0(((s32) lbl_80385DE4 >> 1) + (s32) ((lbl_803885AC * M2C_FIELD(arg2, f32 *, 0x24)) - (lbl_803885B0 * M2C_FIELD(arg2, f32 *, 0x2C))))) + lbl_80388594;
    if (!(temp_f30 > lbl_803885B4)) {
        goto block_14;
    }
    temp_r30 = (unsigned char *) (arg0 + ((M2C_FIELD(arg0, s16 *, 0x38) * 0x3C) + 0x3C));
    fn_8001475C(temp_r30, arg2);
    M2C_FIELD(temp_r30, f32 *, 0) = (f32) (M2C_FIELD(temp_r30, f32 *, 0) * temp_f28);
    M2C_FIELD(temp_r30, f32 *, 4) = (f32) (M2C_FIELD(temp_r30, f32 *, 4) * temp_f27);
    M2C_FIELD(temp_r30, f32 *, 8) = (f32) (M2C_FIELD(temp_r30, f32 *, 8) * temp_f26);
    M2C_FIELD(temp_r30, f32 *, 0xC) = (f32) (M2C_FIELD(temp_r30, f32 *, 0xC) * temp_f28);
    M2C_FIELD(temp_r30, f32 *, 0x10) = (f32) (M2C_FIELD(temp_r30, f32 *, 0x10) * temp_f27);
    M2C_FIELD(temp_r30, f32 *, 0x14) = (f32) (M2C_FIELD(temp_r30, f32 *, 0x14) * temp_f26);
    M2C_FIELD(temp_r30, f32 *, 0x18) = (f32) (M2C_FIELD(temp_r30, f32 *, 0x18) * temp_f28);
    M2C_FIELD(temp_r30, f32 *, 0x1C) = (f32) (M2C_FIELD(temp_r30, f32 *, 0x1C) * temp_f27);
    M2C_FIELD(temp_r30, f32 *, 0x20) = (f32) (M2C_FIELD(temp_r30, f32 *, 0x20) * temp_f26);
    M2C_FIELD(temp_r30, f32 *, 0x28) = (f32) (var_f31 - temp_f29);
    M2C_FIELD(temp_r30, f32 *, 0x30) = temp_f30;
    M2C_FIELD(temp_r30, s16 *, 0x38) = (s16) arg1;
    arg_sp10 = lbl_80388578;
    arg_sp14 = lbl_80388578;
    arg_sp18 = lbl_80388578;
    arg_sp1C = lbl_80388588;
    fn_80160E14(arg1, -1U, (u32) &arg_sp10);
    M2C_FIELD(temp_r30, f32 *, 0x34) = arg_sp1C;
    M2C_FIELD(arg0, s16 *, 0x38) = (s16) (M2C_FIELD(arg0, s16 *, 0x38) + 1);
block_14:
    return 0U;
block_15:
    if ((u16) M2C_FIELD(arg0, u16 *, 8) == 0) {
        goto block_17;
    }
    lbl_80385F0C += 1;
    return fn_8008E670(M2C_FIELD(arg0, u32 *, 0x18), arg1, arg2, var_f1, var_f2, temp_f3, temp_f4, var_f5, var_f6, temp_f7);
block_17:
    if ((s32) lbl_80385F0C >= 0x10) {
        goto block_21;
    }
    lbl_80385F0C += 1;
    temp_r31 = M2C_FIELD(arg0, void **, 0x30C);
    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x400);
    temp_r3 = temp_ret;
    if (temp_r3 == 0) {
        goto block_20;
    }
    M2C_FIELD(temp_r3, s16 *, 0xE) = 0x310;
    M2C_FIELD(temp_r3, M2C_UNK **, 0x1C) = &lbl_8020B3D0;
    M2C_FIELD(temp_r3, void (**)(void *), 0x20) = (void (*)(void *)) (fn_8008E610);
    M2C_FIELD(temp_r3, void (**)(void *), 0x24) = (void (*)(void *)) (fn_8008E5B0);
    M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
    M2C_FIELD(temp_r3, u32 (**)(u32), 0x2C) = (unsigned int (*)(unsigned int)) (fn_8008E498);
    M2C_FIELD(temp_r3, void (**)(s32), 0x28) = (void (*)(int)) (fn_8008E480);
    M2C_FIELD(temp_r3, s16 *, 0x38) = 0;
    M2C_FIELD(temp_r3, void **, 0x30C) = temp_r31;
block_20:
    return fn_8008E670(temp_r3, arg1, arg2, (*( f32 *)(void *)&(temp_ret)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
block_21:
    return -1U;
}
