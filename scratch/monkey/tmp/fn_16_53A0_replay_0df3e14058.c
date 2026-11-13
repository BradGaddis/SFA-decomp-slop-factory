#include "types.h"

__declspec(section ".data") extern f32 lbl_16_rodata_340;
__declspec(section ".data") extern f32 lbl_16_rodata_350;

void fn_16_53A0(u8 *arg0, s32 arg1, s32 arg2, u32 arg3) {
    u8 sp_frame[128] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s32 *)(sp_frame - 0x10))
#define arg_sp14 (*(M2C_UNK *)(sp_frame - 0xC))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp50 (*(M2C_UNK *)(sp_frame + 0x30))
#define arg_sp54 (*(s16 *)(sp_frame + 0x34))

    f32 temp_f1;
    f32 temp_f30;
    f32 temp_f31;
    s32 temp_r29;
    s32 temp_r5;
    s32 phi_r31;
    u8 *phi_r30;
    s32 phi_r29;

    M2C_FIELD(arg0, s32 *, 0) = arg2;
    M2C_FIELD(arg0, s32 *, 4) = arg1;
    fn_8015D214(M2C_FIELD(arg0, s32 *, 0));
    temp_f31 = lbl_16_rodata_340;
    temp_f30 = lbl_16_rodata_350;
    phi_r31 = 0;
    phi_r30 = arg0;
    phi_r29 = 0;
    __typeof__(fn_80066520((u32) &arg_sp20, (u32) &arg_sp50, M2C_FIELD(phi_r30, u32 *, 0x10), 0x20U, arg_sp34)) __m2c_bw1;
    __typeof__(fn_8015ECE4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))) __m2c_bw2;
    do {
        temp_r5 = M2C_FIELD(arg0, s32 *, 4);
        M2C_FIELD(phi_r30, f32 *, 0x3C) = (f32) *(temp_r5 + (phi_r31 + 0x1C));
        M2C_FIELD(phi_r30, f32 *, 0x40) = (f32) *(M2C_FIELD(arg0, s32 *, 4) + (phi_r31 + 0x20));
        fn_8015EA1C(&arg_sp40, M2C_FIELD(arg0, s32 *, 4) + phi_r31, temp_r5, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */), M2C_ERROR(/* Unable to find stack arg 0x0 in block */), M2C_ERROR(/* Unable to find stack arg 0x4 in block */), M2C_ERROR(/* Unable to find stack arg 0x8 in block */));
        fn_8015EA1C(&arg_sp30, M2C_FIELD(arg0, s32 *, 4) + (phi_r31 + 0x10), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */), M2C_ERROR(/* Unable to find stack arg 0x0 in block */), M2C_ERROR(/* Unable to find stack arg 0x4 in block */), M2C_ERROR(/* Unable to find stack arg 0x8 in block */));
        M2C_FIELD(phi_r30, u32 *, 0x10) = arg3;
        M2C_FIELD(phi_r30, f32 *, 0x44) = temp_f31;
        M2C_FIELD(phi_r30, f32 *, 0x20) = arg_sp40;
        M2C_FIELD(phi_r30, f32 *, 0x24) = arg_sp44;
        M2C_FIELD(phi_r30, f32 *, 0x28) = arg_sp48;
        M2C_FIELD(phi_r30, f32 *, 0x30) = arg_sp30;
        M2C_FIELD(phi_r30, f32 *, 0x34) = arg_sp34;
        M2C_FIELD(phi_r30, f32 *, 0x38) = arg_sp38;
        arg_sp20 = arg_sp30;
        arg_sp24 = arg_sp34;
        arg_sp28 = arg_sp38;
        __m2c_bw1 = (fn_80066520((u32) &arg_sp20, (u32) &arg_sp50, M2C_FIELD(phi_r30, u32 *, 0x10), 0x20U, arg_sp34));
        arg_sp24 = temp_f30 + (*( f32 *)(void *)&__m2c_bw1);
        M2C_FIELD(phi_r30, f32 *, 0x60) = arg_sp20;
        M2C_FIELD(phi_r30, f32 *, 0x64) = arg_sp24;
        M2C_FIELD(phi_r30, f32 *, 0x68) = arg_sp28;
        M2C_FIELD(phi_r30, f32 *, 0x50) = arg_sp20;
        M2C_FIELD(phi_r30, f32 *, 0x54) = arg_sp24;
        M2C_FIELD(phi_r30, f32 *, 0x58) = arg_sp28;
        M2C_FIELD(phi_r30, f32 *, 0x30) = arg_sp20;
        M2C_FIELD(phi_r30, f32 *, 0x34) = arg_sp24;
        M2C_FIELD(phi_r30, f32 *, 0x38) = arg_sp28;
        M2C_FIELD(phi_r30, s32 *, 0x7C) = (s32) arg_sp54;
        fn_8015E8A8(&arg_sp14, phi_r30 + 0x30, phi_r30 + 0x20);
        __m2c_bw2 = (fn_8015ECE4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
        temp_f1 = (*( f32 *)(void *)&__m2c_bw2);
        fn_800319F0((u32) &arg_sp10, (u32) (phi_r30 + 0x74), (u32) &arg_sp14, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
        fn_80031490((u32) (phi_r30 + 0x6C), (u32) (phi_r30 + 0x70), M2C_FIELD(phi_r30, f32 *, 0x3C), M2C_FIELD(phi_r30, f32 *, 0x40), temp_f1);
        temp_r29 = phi_r29 + 1;
        M2C_FIELD(phi_r30, s32 *, 0x6C) = (s32) (u16) (arg_sp10 - M2C_FIELD(phi_r30, s32 *, 0x6C));
        M2C_FIELD(phi_r30, s32 *, 0x70) = (s32) -M2C_FIELD(phi_r30, s32 *, 0x70);
        *(arg0 + (phi_r29 + 0x1E0)) = 1;
        phi_r31 += 0x30;
        phi_r30 += 0x70;
        phi_r29 = temp_r29;
    } while (temp_r29 < 4);
}