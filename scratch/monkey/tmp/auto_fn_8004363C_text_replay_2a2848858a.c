#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802272B8;
__declspec(section ".data") extern M2C_UNK lbl_802B2BC0;
extern s32 lbl_80385D60;
extern const f32 lbl_80387660;

u32 fn_8004363C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0) {
    u32 temp_r3_2;
    u32 temp_r6;
    u8 *temp_r3;
    u32 phi_r3;

    temp_r3 = (unsigned char *) (fn_8003E900((s32) arg0, 0));
    phi_r3 = (u32) temp_r3;
    if ((temp_r3 != NULL) && ((s32) M2C_FIELD(temp_r3, s32 *, 0x300) != (s32) arg1) && ((M2C_FIELD(temp_r3, u32 *, 0x2F4) = arg1, M2C_FIELD(temp_r3, s32 *, 0x2F8) = (s32) farg0, M2C_FIELD(temp_r3, u32 *, 0x2FC) = arg2, ((arg3 == 0) == 0)) || (((s32)0), ((M2C_FIELD(temp_r3, f32 *, 0x170) == lbl_80387660) != 0)))) {
        temp_r6 = M2C_FIELD(temp_r3, u32 *, 0x2F4);
        if ((s32) temp_r6 < 5) {
            fn_80040C8C(temp_r3 + 0x110, (u8 *)&lbl_802272B8 + (lbl_80385D60 * 0xA0) + (temp_r6 << 5), (s32) M2C_FIELD(temp_r3, u32 *, 0x2FC), (s32) temp_r6);
        } else {
            fn_80040C8C(temp_r3 + 0x110, &lbl_802B2BC0, (s32) M2C_FIELD(temp_r3, u32 *, 0x2FC), (s32) temp_r6);
        }
        temp_r3_2 = M2C_FIELD(temp_r3, u32 *, 0x2F4);
        M2C_FIELD(temp_r3, s32 *, 0x300) = (s32) temp_r3_2;
        M2C_FIELD(temp_r3, u32 *, 0x2F4) = -1U;
        phi_r3 = temp_r3_2;
    }
    return phi_r3;
}
