#include "types.h"

__declspec(section ".data") extern f32 lbl_11_rodata_14A0;
__declspec(section ".data") extern f32 lbl_11_rodata_14A4;
__declspec(section ".data") extern f32 lbl_11_rodata_14A8;
__declspec(section ".data") extern f32 lbl_11_rodata_14AC;

    extern M2C_UNK __m2c_bw1;
f32 fn_11_35898(s32 arg0, void *arg1, f32 farg0, f32 farg1) {
    f32 __m2c_bw1;
    u8 sp_frame[128] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp2C (*(f32 *)(sp_frame + 0xC))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp4C (*(f32 *)(sp_frame + 0x2C))
#define arg_sp50 (*(f32 *)(sp_frame + 0x30))
#define arg_sp54 (*(f32 *)(sp_frame + 0x34))
#define arg_sp58 (*(f32 *)(sp_frame + 0x38))
#define arg_sp5C (*(f32 *)(sp_frame + 0x3C))
#define arg_sp60 (*(f32 *)(sp_frame + 0x40))
#define arg_sp64 (*(f32 *)(sp_frame + 0x44))
#define arg_sp68 (*(f32 *)(sp_frame + 0x48))
#define arg_sp6C (*(f32 *)(sp_frame + 0x4C))

    f32 temp_f1;
    f32 temp_f26;
    f32 temp_f26_2;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    s32 temp_r30;
    s32 phi_r29;
    s32 phi_r4;
    u32 phi_r31;
    s32 phi_r30;
    f32 phi_f28;
    f32 phi_f29;

    phi_r29 = arg0;
    phi_r31 = (u32) &arg_sp40;
    phi_r30 = 0;
    phi_f29 = farg0;
    do {
        phi_r4 = phi_r29;
        if (phi_r29 < 0) {
            phi_r4 = -phi_r29;
        }
        if ((phi_r4 < 0x2710) != 0) {
            if (fn_80127440(phi_r31, (u32) phi_r4) == 0) {
                M2C_FIELD(phi_r31, f32 *, 0) = (f32) lbl_11_rodata_14A0;
                M2C_FIELD(phi_r31, f32 *, 4) = (f32) lbl_11_rodata_14A0;
                M2C_FIELD(phi_r31, f32 *, 8) = (f32) lbl_11_rodata_14A0;
            }
        } else {
            fn_801267D8(phi_r31, 0U, 0U, (u32) phi_r4);
        }
        temp_r30 = phi_r30 + 1;
        phi_r29 += 1;
        phi_r31 += 0xC;
        phi_r30 = temp_r30;
    } while (temp_r30 < 4);
    *((s32 *) &temp_f30) = lbl_11_rodata_14A4;
    temp_f2 = temp_f30 - farg0;
    temp_f3 = farg0 * farg0;
    temp_f26 = temp_f2 * temp_f2;
    *((s32 *) &temp_f31) = lbl_11_rodata_14A8;
    arg_sp20 = (temp_f3 * (arg_sp64 * farg0)) + ((temp_f3 * (arg_sp58 * temp_f2)) + ((temp_f2 * (arg_sp40 * temp_f26)) + (farg0 * (arg_sp4C * temp_f26))));
    arg_sp24 = (temp_f3 * (arg_sp68 * farg0)) + ((temp_f3 * (arg_sp5C * temp_f2)) + ((temp_f2 * (arg_sp44 * temp_f26)) + (farg0 * (arg_sp50 * temp_f26))));
    arg_sp28 = (temp_f3 * (arg_sp6C * farg0)) + ((temp_f3 * (arg_sp60 * temp_f2)) + ((temp_f2 * (arg_sp48 * temp_f26)) + (farg0 * (arg_sp54 * temp_f26))));
    phi_f28 = lbl_11_rodata_14A0;
loop_10:
    if (phi_f28 < farg1) {
block_9:
        temp_f29 = phi_f29 + temp_f31;
        temp_f1 = temp_f30 - temp_f29;
        temp_f2_2 = temp_f29 * temp_f29;
        temp_f26_2 = temp_f1 * temp_f1;
        arg_sp2C = (temp_f2_2 * (arg_sp64 * temp_f29)) + ((temp_f2_2 * (arg_sp58 * temp_f1)) + ((temp_f1 * (arg_sp40 * temp_f26_2)) + (temp_f29 * (arg_sp4C * temp_f26_2))));
        arg_sp30 = (temp_f2_2 * (arg_sp68 * temp_f29)) + ((temp_f2_2 * (arg_sp5C * temp_f1)) + ((temp_f1 * (arg_sp44 * temp_f26_2)) + (temp_f29 * (arg_sp50 * temp_f26_2))));
        arg_sp34 = (temp_f2_2 * (arg_sp6C * temp_f29)) + ((temp_f2_2 * (arg_sp60 * temp_f1)) + ((temp_f1 * (arg_sp48 * temp_f26_2)) + (temp_f29 * (arg_sp54 * temp_f26_2))));
        fn_8015E8A8(&arg_sp10, &arg_sp2C, &arg_sp20);
        __m2c_bw1 = (fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
        temp_f28 = phi_f28 + (*( f32 *)(void *)&__m2c_bw1);
        arg_sp20 = arg_sp2C;
        arg_sp24 = arg_sp30;
        arg_sp28 = arg_sp34;
        phi_f28 = temp_f28;
        phi_f29 = temp_f29;
        goto loop_10;
    }
    ((s32)0);
    if (phi_f29 == lbl_11_rodata_14AC) {
        goto block_9;
    }
    M2C_FIELD(arg1, f32 *, 0) = arg_sp20;
    M2C_FIELD(arg1, f32 *, 4) = arg_sp24;
    M2C_FIELD(arg1, f32 *, 8) = arg_sp28;
    return phi_f29;
}
