#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_80387104;

    extern M2C_UNK fn_80029178;
u32 fn_800293D0(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    u32 temp_r26;
    u32 temp_r3;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 phi_r4;
    s32 *phi_r26;
    u32 b0;

    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, M2C_FIELD(&lbl_802A2B60, s32 *, 0x190), -1, 0x400);
    *((s32 *) &temp_r3) = temp_ret;
    phi_r26 = (s32 *) arg3;
    if (temp_r3 != 0) {
        fn_8002010C(temp_r3, 4U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
        M2C_FIELD(temp_r3, s16 *, 0xE4) = 0;
        M2C_FIELD(temp_r3, s8 *, 0xAC) = 2;
        M2C_FIELD(temp_r3, u32 (**)(u32), 0x20) = (unsigned int (*)(unsigned int)) (fn_80029178);
        phi_r4 = 2U;
        if ((s32) arg4 == 0x7B) {
            M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0x4000);
        } else {
            M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0xC000);
        }
        if (arg3 == 0) {
            temp_ret_2 = fn_8001DB04(0U);
            phi_r26 = (int *) (temp_ret_2);
            phi_r4 = (u32) (u64) temp_ret_2;
        }
        M2C_FIELD(temp_r3, s32 **, 0x100) = phi_r26;
        if (phi_r26 != NULL) {
            M2C_FIELD(temp_r3, s32 *, 0x104) = (s32) *phi_r26;
        }
        temp_r26 = fn_8001F194((u32) (u16) arg4, phi_r4);
        fn_80027AD4(temp_r3 + 0x130, arg0, 5U, arg1, arg2, arg4);
        M2C_FIELD(temp_r3, f32 *, 0x120) = (f32) M2C_FIELD(temp_r26, f32 *, 8);
        M2C_FIELD(temp_r3, f32 *, 0x124) = (f32) ((f32) M2C_FIELD(temp_r26, s16 *, 4) / M2C_FIELD(temp_r3, f32 *, 0x14C));
        fn_800D12C0((s32) temp_r3, (s32) arg4, temp_r3 + 0x40, 0, 1);
    }
    return (*( u32 *)(void *)&(lbl_80387104));
}
