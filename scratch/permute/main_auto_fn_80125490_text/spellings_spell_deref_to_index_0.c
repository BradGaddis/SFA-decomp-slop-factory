#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_8038A894;

u32 fn_80125490(u32 arg0) {
    u8 sp_frame[128] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp7C (*(s32 *)(sp_frame + 0x5C))

    s16 temp_r3_2;
    u16 *temp_r3;
    u32 *temp_r4;
    u32 phi_r3;

    if ((u32) M2C_FIELD[0](arg0, u32 **, 0x100) != (u32) M2C_FIELD(arg0, u32 *, 0x104)) {
        if ((s16) M2C_FIELD(arg0, s16 *, 0x108) == 0x1A) {
            temp_r3 = M2C_FIELD(arg0, u16 **, 0x114);
            *temp_r3 &= 0x7FFF;
        }
        return fn_8003CFD0((u32) &lbl_802B2900, arg0);
    }
    fn_80106FBC(&arg_sp10);
    temp_r3_2 = M2C_FIELD(arg0, s16 *, 0x10A);
    phi_r3 = (u32) temp_r3_2;
    if ((s32) (arg_sp7C - temp_r3_2) > 4) {
        temp_r4 = M2C_FIELD(arg0, u32 **, 0x100);
        if ((temp_r4 != NULL) && ((u32) M2C_FIELD(temp_r4, u32 *, 0) == (u32) M2C_FIELD(arg0, u32 *, 0x104))) {
            M2C_FIELD(temp_r4, f32 *, 0x15C) = (f32) lbl_8038A894;
        }
        phi_r3 = fn_8003CFD0((u32) &lbl_802B2900, arg0);
    }
    return phi_r3;
}
