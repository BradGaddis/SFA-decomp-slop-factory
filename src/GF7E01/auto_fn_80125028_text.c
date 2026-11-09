#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_8038A874;

extern u32 fn_80055230(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, f32 farg0);

void fn_80125028(u32 arg0) {
    u32 temp_r3;
    u8 temp_r0;

    temp_r0 = M2C_FIELD(arg0, u8 *, 0xFE);
    if ((s8) temp_r0 == 1) {
        if ((s8) M2C_FIELD(arg0, u8 *, 0x118) == 0) {
            M2C_FIELD(arg0, u32 *, 0x100) = fn_80055230(arg0, (s8) M2C_FIELD(arg0, u8 *, 0x111) != 0, (u32) (s8) M2C_FIELD(arg0, u8 *, 0x110), (u32) M2C_FIELD(arg0, u8 *, 0x10B), arg0 + 0x80, arg0 + 0x90, M2C_FIELD(arg0, u32 *, 0x114), lbl_8038A874);
        } else {
            M2C_FIELD(arg0, u32 *, 0x100) = fn_801243F0((void *) arg0, (void *) M2C_FIELD(arg0, s32 *, 0x114), (s32) (s8) M2C_FIELD(arg0, u8 *, 0x110));
        }
        temp_r3 = M2C_FIELD(arg0, u32 *, 0x100);
        if (temp_r3 == 0) {
            fn_8003CFD0((u32) &lbl_802B2900, arg0);
            return;
        }
        M2C_FIELD(arg0, u8 ***, 0x104) = (unsigned char **) ((u32) M2C_FIELD(temp_r3, M2C_UNK *, 0));
        M2C_FIELD(arg0, u8 *, 0xFE) = 3U;
        return;
    }
    if (((s8) temp_r0 == 3) && ((u32) *M2C_FIELD(arg0, u8 ***, 0x100) != (u32) M2C_FIELD(arg0, u32 *, 0x104))) {
        if ((u16) M2C_FIELD(arg0, u16 *, 8) != 0) {
            fn_8003CE84((u32) &lbl_802B2900, arg0);
        }
        fn_8003CFD0((u32) &lbl_802B2900, arg0);
    }
}
