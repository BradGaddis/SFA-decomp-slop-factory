#include "types.h"

extern s32 fn_801E9BFC();                                  /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8021C458;

u32 fn_801EB2C0(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_ret;
    u32 temp_r28;
    u8 temp_r25;
    u8 temp_r26;
    s32 phi_r27;
    s32 phi_r30;
    u32 phi_r28;
    s32 phi_r4;
    void *phi_r29;
    s32 phi_r24;
    s32 phi_r26;
    s32 phi_r25;
    s32 phi_r24_2;
    u32 phi_r30_2;

    u32 saved_reg_r25;
    u32 saved_reg_r26;
    u32 saved_reg_r29;
    u32 saved_reg_r28;
    M2C_FIELD(arg1, M2C_UNK *, 0) = -1;
    phi_r27 = arg3 + 1;
    phi_r30 = 0;
    phi_r28 = saved_reg_r28;
    phi_r29 = (void *) (saved_reg_r29);
    phi_r24 = 1;
    phi_r26 = saved_reg_r26;
    phi_r25 = saved_reg_r25;
    phi_r24_2 = 1;
    phi_r30_2 = 0U;
loop_25:
    if ((phi_r27 != 0) && ((s32) M2C_FIELD(arg1, M2C_UNK *, 0) == -1) && (phi_r30 == 0)) {
        MWTRACE(1, (s32) &lbl_8021C458);
        temp_r3 = TRKMessageSend((void *) arg0);
        phi_r30 = temp_r3;
        phi_r30_2 = (u32) temp_r3;
        if (temp_r3 == 0) {
            if ((s32) arg4 != 0) {
                phi_r28 = 0U;
                phi_r28 = 0U;
            }
loop_4:
            temp_ret = fn_801E9BFC();
            M2C_FIELD(arg1, M2C_UNK *, 0) = temp_ret;
            temp_r3_2 = M2C_FIELD(arg1, M2C_UNK *, 0);
            phi_r4 = (s32) (u32) (u64) temp_ret;
            if (temp_r3_2 == -1) {
                if (((s32) arg4 == 0) || (temp_r28 = phi_r28 + 1, phi_r28 = temp_r28, phi_r28 = temp_r28, phi_r4 = 0x04C50000, ((temp_r28 < 0x04C4B3ECU) != 0))) {
                    goto loop_4;
                }
            }
            if (temp_r3_2 != -1) {
                temp_r3_3 = TRKGetBuffer(temp_r3_2, phi_r4);
                TRKSetBufferPosition(temp_r3_3, 0);
                OutputData(temp_r3_3 + 0x10, M2C_FIELD(temp_r3_3, s32 *, 8));
                temp_r26 = M2C_FIELD(temp_r3_3, u8 *, 0x14);
                MWTRACE(1, (s32) ((u8 *)&lbl_8021C458 + 0x18));
                phi_r29 = (void *) temp_r3_3;
                phi_r29 = (void *) temp_r3_3;
                phi_r29 = (void *) temp_r3_3;
                phi_r24 = 0;
                phi_r24 = 0;
                phi_r24 = 0;
                phi_r26 = (s32) temp_r26;
                phi_r26 = (s32) temp_r26;
                phi_r26 = (s32) temp_r26;
                phi_r24_2 = 0;
                phi_r24_2 = 0;
                phi_r24_2 = 0;
                if ((temp_r26 < 0x80U) != 0) {
                    TRKProcessInput(M2C_FIELD(arg1, M2C_UNK *, 0));
                    M2C_FIELD(arg1, M2C_UNK *, 0) = -1;
                    goto loop_4;
                }
            }
            if ((s32) M2C_FIELD(arg1, M2C_UNK *, 0) != -1) {
                if ((u32) M2C_FIELD(phi_r29, u32 *, 8) < 0x40U) {
                    phi_r24 = 1;
                    phi_r24 = 1;
                    phi_r24_2 = 1;
                    phi_r24_2 = 1;
                }
                if ((temp_r3 == 0) && (phi_r24 == 0)) {
                    temp_r25 = M2C_FIELD(phi_r29, u8 *, 0x18);
                    MWTRACE(1, (s32) ((u8 *)&lbl_8021C458 + 0x40));
                    phi_r25 = (s32) temp_r25;
                    phi_r25 = (s32) temp_r25;
                }
                if ((temp_r3 == 0) && (!phi_r24) && ((phi_r26 != 0x80) || (phi_r25 != 0))) {
                    MWTRACE(8, (s32) ((u8 *)&lbl_8021C458 + 0x54));
                    phi_r24 = 1;
                    phi_r24_2 = 1;
                    phi_r24_2 = 1;
                }
                if ((temp_r3 != 0) || (phi_r24_2 != 0)) {
                    TRKReleaseBuffer(M2C_FIELD(arg1, M2C_UNK *, 0), ((s32)0));
                    M2C_FIELD(arg1, M2C_UNK *, 0) = -1;
                }
            }
        }
        phi_r27 -= 1;
        goto loop_25;
    }
    if ((s32) M2C_FIELD(arg1, M2C_UNK *, 0) == -1) {
        phi_r30_2 = 0x800U;
    }
    return phi_r30_2;
}
