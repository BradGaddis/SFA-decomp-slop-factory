#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8022A04C;
__declspec(section ".data") extern M2C_UNK lbl_802B2CD0;
extern s32 lbl_80385DA8;
extern s32 lbl_80385DB4;
extern s32 lbl_80385DC0;

u32 fn_80067F84(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6) {
    s16 temp_r9;
    s32 *temp_r8;
    s32 temp_r0;
    s32 temp_r0_2;
    s16 *phi_r6;
    s32 *phi_r8;
    s32 phi_r3;
    u8 *phi_r7;

    temp_r0 = lbl_80385DA8 * 4;
    phi_r8 = (int *) ((u8 *)&lbl_802B2CD0 + 0x5B74 + temp_r0);
    phi_r7 = (u8 *)&lbl_802B2CD0 + 0x5A38 + temp_r0;
    do {
        if ((s32) lbl_80385DA8 < 1) {
            phi_r3 = -1;
        } else {
            temp_r8 = phi_r8 - 4;
            lbl_80385DA8 -= 1;
            phi_r6 = (short *) (*((u8 *)&lbl_8022A04C + (M2C_FIELD(phi_r7, s32 *, -4) * 4)));
            phi_r8 = temp_r8;
            phi_r7 -= 4;
loop_5:
            temp_r9 = *phi_r6;
            if ((temp_r9 >= 0) != 0) {
                *((u8 *)&lbl_802B2CD0 + 0x260 + (temp_r9 * 4)) = 0;
                phi_r6 += 2;
                goto loop_5;
            }
            temp_r0_2 = *temp_r8;
            lbl_80385DB4 = temp_r0_2;
            lbl_80385DC0 = temp_r0_2;
            phi_r3 = 0;
        }
    } while (!phi_r3);
    return 0U;
}

u32 fn_8006801C(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    s16 temp_r5;
    s32 temp_r0;
    s32 temp_r6;
    s32 temp_r8;
    s16 *phi_r6;

    if ((s32) lbl_80385DA8 < 1) {
        return -1U;
    }
    temp_r6 = lbl_80385DA8 - 1;
    temp_r8 = temp_r6 * 4;
    lbl_80385DA8 = temp_r6;
    phi_r6 = (short *) (*((u8 *)&lbl_8022A04C + (*((u8 *)&lbl_802B2CD0 + 0x5A38 + temp_r8) * 4)));
loop_4:
    temp_r5 = *phi_r6;
    if (temp_r5 >= 0) {
        *((u8 *)&lbl_802B2CD0 + 0x260 + (temp_r5 * 4)) = 0;
        phi_r6 += 2;
        goto loop_4;
    }
    temp_r0 = *((u8 *)&lbl_802B2CD0 + 0x5B74 + temp_r8);
    lbl_80385DB4 = temp_r0;
    lbl_80385DC0 = temp_r0;
    return 0U;
}
