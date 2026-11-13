#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802600F0;
extern volatile $f32 $lbl_8038A874;

void fn_80124720(u32 arg0) {
    u8 sp_frame[32] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))

    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_ret;
    s16 temp_r3;
    s16 temp_r3_2;
    s16 temp_r3_3;
    s32 temp_r27_2;
    u32 temp_r27;
    u32 temp_ret_2;
    s32 *phi_r28;
    u32 phi_r27;
    u8 *phi_r29;
    void **phi_r30;
    s32 phi_r27_2;

    M2C_FIELD(arg0, u8 *, 0x295) = 0U;
    temp_f31 = fn_80070990(M2C_FIELD(arg0, void **, 0xA8), arg0 + 0x40, ((s32)0));
    fn_8015D214(arg0 + 0x40);
    fn_80019BE0();
    fn_80019A1C(1, (s32) (u32) (u64) fn_80019A1C(0, ((s32)0), ((s32)0), ((s32)0), ((s32)0)), ((s32)0), ((s32)0), ((s32)0));
    fn_80019C50(arg0 + 0x190);
    fn_80019808(NULL, arg0 + 0x1B8, arg0 + 0x1A0);
    fn_80019898();
    if (temp_f31 > lbl_8038A874) {
        fn_801621B0((s32) M2C_FIELD(arg0, void **, 0xA8), ((s32)0));
        M2C_FIELD(arg0, u8 *, 0x295) = (u8) (M2C_FIELD(arg0, u8 *, 0x295) + 1);
    }
    phi_r28 = (int *) ((u8 *)&lbl_802600F0 + 0x1D0);
    phi_r27 = 0U;
    do {
        fn_8015CD34();
        fn_8015D840(((s32)0), ((s32)0), ((s32)0));
        fn_801621B0(*phi_r28, ((s32)0));
        fn_8015CD98();
        temp_r27 = phi_r27 + 1;
        phi_r28 += 4;
        phi_r27 = temp_r27;
    } while (temp_r27 < 3U);
    if ((s8) M2C_FIELD(arg0, u8 *, 0x294) != 0) {
        fn_801621B0(0x906, ((s32)0));
    }
    temp_f31_2 = lbl_8038A874;
    phi_r29 = (void *) arg0;
    phi_r30 = (void **) ((u8 *)&lbl_802600F0 + 0x200);
    phi_r27_2 = 0;
    do {
        fn_8015CD34();
        fn_8015D840(((s32)0), ((s32)0), ((s32)0));
        temp_r3 = M2C_FIELD(phi_r29, s16 *, 0x260);
        if (temp_r3 != 0) {
            fn_8015D2A4((u32) temp_r3, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        }
        temp_r3_2 = M2C_FIELD(phi_r29, s16 *, 0x25C);
        if (temp_r3_2 != 0) {
            fn_8015D2A4((u32) temp_r3_2, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        }
        temp_r3_3 = M2C_FIELD(phi_r29, s16 *, 0x25E);
        if (temp_r3_3 != 0) {
            fn_8015D484((u32) temp_r3_3, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        }
        fn_8015D25C(&arg_sp10);
        temp_ret = fn_80070990(*phi_r30, (s32) &arg_sp10, ((s32)0));
        if (temp_ret > temp_f31_2) {
            fn_801621B0((s32) *phi_r30, (s32) (u32) (*( u64 *)(void *)&(temp_ret)));
            M2C_FIELD(arg0, u8 *, 0x295) = (u8) (M2C_FIELD(arg0, u8 *, 0x295) + 1);
        }
        fn_8015CD98();
        temp_r27_2 = phi_r27_2 + 1;
        phi_r29 += 6;
        phi_r30 += 4;
        phi_r27_2 = temp_r27_2;
    } while (temp_r27_2 < 9);
    temp_ret_2 = fn_800198B8(((s32)0), ((s32)0), ((s32)0));
    fn_800198B8(temp_ret_2, (s32) (u32) (u64) temp_ret_2, ((s32)0));
    fn_80019B90();
}
