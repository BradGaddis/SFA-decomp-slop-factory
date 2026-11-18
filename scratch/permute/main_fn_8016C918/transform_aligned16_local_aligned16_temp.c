#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FA0B0;
__declspec(section ".data") extern M2C_UNK lbl_802FA2B0;
extern const f32 lbl_8038ACDC;
extern const f32 lbl_8038ACE4;
extern const f32 lbl_8038ACE8;

    extern M2C_UNK fn_8016AE58;
void fn_8016C918(u32 arg0, f32 farg0, f32 farg1) {
    f32 __m2c_bw1;
    f32 __m2c_bw2;
    u8 sp_frame[176] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp1C (*(f32 *)(sp_frame - 0x4))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(M2C_UNK *)(sp_frame + 0x14))
#define arg_sp40 (*(M2C_UNK *)(sp_frame + 0x20))
#define arg_sp4C (*(M2C_UNK *)(sp_frame + 0x2C))
#define arg_sp60 (*(M2C_UNK *)(sp_frame + 0x40))
#define arg_sp90 (*(M2C_UNK *)(sp_frame + 0x70))
#define arg_spA0 (*(M2C_UNK *)(sp_frame + 0x80))

    f32 __attribute__((aligned(16))) temp_f31;
    f32 temp_f31_2;
    u8 *temp_r25;
    u8 *temp_r26;
    u8 *temp_r30;
    u8 *temp_r31;
    u8 *temp_r3;
    s32 phi_r28;
    u8 *phi_r25;
    u8 *phi_r26;
    s32 phi_r31;
    u8 *phi_r25_2;
    u8 *phi_r28_2;
    u8 *phi_r26_2;

    temp_r31 = M2C_FIELD(arg0, void **, 0x8C);
    temp_r30 = (unsigned char *)(M2C_FIELD(temp_r31, s32 *, 0x1C) + (M2C_FIELD(M2C_FIELD(arg0, void **, 0x88), u8 *, 0x19) * 8));
    fn_8015D25C(&arg_spA0);
    if ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) * (M2C_FIELD(&lbl_802FA0B0, f32 *, 0) * M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14))) < lbl_8038ACE8) {
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) = (f32) lbl_8038ACE4;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14) = (f32) lbl_8038ACE4;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0) = (f32) lbl_8038ACE4;
    }
    fn_8015D214((s32) &lbl_802FA2B0);
    fn_8015DE64();
    fn_8015D25C(&arg_sp60);
    fn_8015D214((s32) &arg_spA0);
    temp_r3 = M2C_FIELD(temp_r31, void **, 0x24);
    temp_r26 = M2C_FIELD(temp_r30, void **, 0);
    phi_r26 = temp_r26;
    phi_r26_2 = temp_r26;
    if ((temp_r3 != NULL) && ((s8) M2C_FIELD(temp_r3, u8 *, 0xA) != 0)) {
        ((s32)0);
        temp_r25 = M2C_FIELD(temp_r31, void **, 0x60);
        fn_8015CDF8();
        temp_f31 = lbl_8038ACDC;
        phi_r28 = 0;
        phi_r25 = temp_r25;
loop_6:
        if (phi_r28 < (s32) M2C_FIELD(temp_r31, u16 *, 0x64)) {
            arg_sp1C = (f32) M2C_FIELD(phi_r25, f64 *, 0);
            arg_sp20 = (f32) M2C_FIELD(phi_r25, f64 *, 2);
            arg_sp24 = (f32) M2C_FIELD(phi_r25, f64 *, 4);
            arg_sp10 = (f32) M2C_FIELD(phi_r25, f64 *, 6);
            arg_sp14 = (f32) M2C_FIELD(phi_r25, f64 *, 8);
            arg_sp18 = (f32) M2C_FIELD(phi_r25, f64 *, 0xA);
            fn_8015EA1C(&arg_sp4C, &arg_sp1C);
            fn_8015EAE8(&arg_sp40, &arg_sp10);
            __m2c_bw1 = (PSVECSubtract(&arg_sp4C, &arg_sp90, &arg_sp34));
            fn_8013B38C((u32) &arg_sp34, (u32) &arg_sp40, (u32) &arg_sp28, (*( f32 *)(void *)&__m2c_bw1));
            M2C_FIELD(phi_r26, f32 *, 4) = (f32) ((temp_f31 * arg_sp30) + temp_f31);
            M2C_FIELD(phi_r26, f32 *, 0) = (f32) ((temp_f31 * arg_sp28) + temp_f31);
            phi_r28 += 1;
            phi_r25 += 0xC;
            phi_r26 += 8;
            goto loop_6;
        }
        ((s32)0);
    } else {
        temp_f31_2 = lbl_8038ACDC;
        phi_r31 = (s32) M2C_FIELD(temp_r31, u16 *, 0x64);
        phi_r25_2 = M2C_FIELD(temp_r31, void **, 0x60);
        phi_r28_2 = M2C_FIELD(temp_r31, void **, 0x68);
loop_10:
        if (phi_r31 != 0) {
            fn_8015EA1C(&arg_sp4C, phi_r25_2);
            fn_8015EAE8(&arg_sp40, phi_r28_2);
            __m2c_bw2 = (PSVECSubtract(&arg_sp4C, &arg_sp90, &arg_sp34));
            fn_8013B38C((u32) &arg_sp34, (u32) &arg_sp40, (u32) &arg_sp28, (*( f32 *)(void *)&__m2c_bw2));
            M2C_FIELD(phi_r26_2, f32 *, 4) = (f32) ((temp_f31_2 * arg_sp30) + temp_f31_2);
            M2C_FIELD(phi_r26_2, f32 *, 0) = (f32) ((temp_f31_2 * arg_sp28) + temp_f31_2);
            phi_r31 -= 1;
            phi_r25_2 += 0xC;
            phi_r28_2 += 0xC;
            phi_r26_2 += 8;
            goto loop_10;
        }
    }
    DCFlushRange(M2C_FIELD(temp_r30, void **, 0), M2C_FIELD(temp_r30, u16 *, 4) * 8);
    fn_80189934();
    if ((s32) *(M2C_FIELD(arg0, u8 ***, 0x80) + (M2C_FIELD(arg0, s32 *, 0) * 4)) != 0xD) {
        fn_8016B1E8(arg0, (u32) fn_8016AE58);
        return;
    }
    fn_8016B5B0((s32) arg0, fn_8016AE58);
}
