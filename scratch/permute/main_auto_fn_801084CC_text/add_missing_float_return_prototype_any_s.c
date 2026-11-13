#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern M2C_UNK fn_800FAF2C();        /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8025EAC0;
__declspec(section ".data") extern M2C_UNK lbl_802D7DF8;
extern f32 lbl_80385B08;
extern volatile s32 lbl_80385B14;
extern const f32 lbl_80389FE8;
extern f32 lbl_80389FF0;
extern f32 lbl_80389FF4;
extern f32 lbl_80389FF8;
extern f32 lbl_80389FFC;
extern const f32 lbl_8038A000;

u32 fn_801084CC(u32 arg0) {
    u8 sp_frame[32] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(M2C_UNK *)(sp_frame - 0x8))
#define arg_sp1C (*(M2C_UNK *)(sp_frame - 0x4))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp2C (*(f32 *)(sp_frame + 0xC))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))

    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f3;
    f32 temp_f3_2;
    s32 temp_r23;
    s32 temp_r25;
    s32 temp_r29;
    u32 temp_r3;
    u8 *temp_r24;
    s32 phi_r23;
    u8 *phi_r28;
    u8 *phi_r27;
    f32 phi_f2;
    M2C_UNK *phi_r26;
    f32 phi_f31;
    u32 phi_r3;

    *((s32 *) &temp_r25) = lbl_80385B14;
    temp_r3 = temp_r25 * 0xA0;
    temp_r24 = (unsigned char *) (arg0 + (temp_r3 + 0xE0));
    phi_r3 = temp_r3;
    if ((temp_r25 < 4) != 0) {
        fn_80176FD8(&arg_sp2C, &arg_sp28, &arg_sp24, &arg_sp20, &arg_sp1C, &arg_sp18);
        temp_r29 = temp_r25 * 4;
        phi_r23 = 0;
        phi_r28 = temp_r24;
        phi_r27 = temp_r24;
        phi_r26 = &lbl_8025EAC0;
        phi_r3 = (u32) &lbl_802D7DF8;
        do {
            if (phi_r23 != temp_r25) {
                temp_f1 = M2C_FIELD(phi_r28, f32 *, 0x50);
                if (lbl_80389FE8 != temp_f1) {
                    if ((lbl_80389FF0 == temp_f1) && (fn_8015D1C4(), ((s32)0), phi_r3 = fn_8015EB54((u32) &arg_sp30, phi_r27 + 0x10, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)), ((arg_sp2C == arg_sp30) != 0)) && (((s32)0), ((arg_sp30 == (arg_sp2C + arg_sp24)) != 0)) && (((s32)0), ((arg_sp28 == arg_sp34) != 0)) && (((s32)0), ((arg_sp34 == (arg_sp28 + arg_sp20)) != 0)) && ((u8) *(temp_r24 + (phi_r23 + 0x90)) == 0)) {
                        M2C_FIELD(phi_r28, f32 *, 0x50) = (f32) lbl_80389FE8;
                    } else {
                        M2C_FIELD(phi_r28, f32 *, 0x50) = (f32) (M2C_FIELD(phi_r28, f32 *, 0x50) - lbl_80385B08);
                        temp_f0 = M2C_FIELD(phi_r28, f32 *, 0x50);
                        ((s32)0);
                        phi_f2 = lbl_80389FE8;
                        if (temp_f0 == lbl_80389FE8) {

                        } else {
                            phi_f2 = temp_f0;
                        }
                        M2C_FIELD(phi_r28, f32 *, 0x50) = phi_f2;
                        temp_f1_2 = M2C_FIELD(phi_r28, f32 *, 0x50);
                        ((s32)0);
                        if (temp_f1_2 == lbl_80389FF4) {
                            phi_f31 = temp_f1_2 / lbl_80389FF4;
                        } else {
                            phi_f31 = lbl_80389FF0;
                        }
                        M2C_FIELD(arg0, f32 *, 0x40) = (f32) (lbl_80389FF8 + M2C_FIELD(phi_r27, f32 *, 0x60));
                        temp_f3 = M2C_FIELD(phi_r27, f32 *, 0x64);
                        M2C_FIELD(arg0, f32 *, 0x44) = (f32) ((temp_f3 * *((u8 *)&lbl_802D7DF8 + temp_r29)) + lbl_80389FFC);
                        M2C_FIELD(arg0, f32 *, 0x48) = (f32) lbl_8038A000;
                        M2C_FIELD(arg0, s32 *, 0x68) = (s32) (fn_8015F1BC(M2C_FIELD(phi_r27, f32 *, 0x64), M2C_FIELD(phi_r27, f32 *, 0x60), temp_f3) + 0x6000);
                        M2C_FIELD(arg0, f32 *, 0x70) = (f32) M2C_FIELD(phi_r26, f32 *, 0);
                        M2C_FIELD(arg0, f32 *, 0x74) = (f32) M2C_FIELD(phi_r26, f32 *, 4);
                        M2C_FIELD(arg0, f32 *, 0x78) = (f32) M2C_FIELD(phi_r26, f32 *, 8);
                        M2C_FIELD(arg0, f32 *, 0x7C) = (f32) M2C_FIELD(phi_r26, f32 *, 0xC);
                        M2C_FIELD(arg0, f32 *, 0x7C) = (f32) (M2C_FIELD(arg0, f32 *, 0x7C) * phi_f31);
                        M2C_FIELD(arg0, f32 *, 0x90) = (f32) (lbl_80389FF8 + M2C_FIELD(phi_r27, f32 *, 0x60));
                        temp_f3_2 = M2C_FIELD(phi_r27, f32 *, 0x64);
                        M2C_FIELD(arg0, f32 *, 0x94) = (f32) ((temp_f3_2 * *((u8 *)&lbl_802D7DF8 + temp_r29)) + lbl_80389FFC);
                        M2C_FIELD(arg0, f32 *, 0x98) = (f32) lbl_8038A000;
                        M2C_FIELD(arg0, s32 *, 0xB8) = (s32) (fn_8015F1BC(M2C_FIELD(phi_r27, f32 *, 0x64), M2C_FIELD(phi_r27, f32 *, 0x60), temp_f3_2) + 0x6000);
                        M2C_FIELD(arg0, f32 *, 0xCC) = phi_f31;
                        arg_sp10 = lbl_80389FF0;
                        arg_sp14 = lbl_80389FF0;
                        M2C_FIELD(arg0, f32 *, 0x60) = (f32) lbl_80389FF0;
                        M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80389FF0;
                        fn_800FAF2C(arg0 + 0x40, arg0 + 0x44, &arg_sp14, &arg_sp10);
                        fn_800FAF2C(arg0 + 0x90, arg0 + 0x94, &arg_sp14, &arg_sp10);
                        M2C_FIELD(arg0, f32 *, 0x60) = (f32) (M2C_FIELD(arg0, f32 *, 0x60) * arg_sp14);
                        M2C_FIELD(arg0, f32 *, 0x64) = (f32) (M2C_FIELD(arg0, f32 *, 0x64) * arg_sp10);
                        M2C_FIELD(arg0, f32 *, 0xB0) = (f32) M2C_FIELD(arg0, f32 *, 0x60);
                        M2C_FIELD(arg0, f32 *, 0xB4) = (f32) M2C_FIELD(arg0, f32 *, 0x64);
                        fn_8016F89C(arg0 + 0x40);
                        /* add `extern f32 fn_8016F89C(s32);` at file scope if retail shows a bare `bl` with no conversion */
                        phi_r3 = fn_8016F89C(arg0 + 0x90);
                    }
                }
            }
            temp_r23 = phi_r23 + 1;
            phi_r23 = temp_r23;
            phi_r28 += 4;
            phi_r27 += 0xC;
            phi_r26 += 0x10;
        } while (temp_r23 < 4);
    }
    return phi_r3;
}
