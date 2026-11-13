#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80215C08;

u32 fn_8015CA04(u32 arg0) {
    u32 sp8;
    s32 *temp_r3;
    s32 temp_r27;
    s32 temp_r3_2;
    s32 temp_ret_3;
    u32 temp_r25;
    u32 temp_r29;
    u32 temp_r3_3;
    u32 temp_ret;
    u32 temp_ret_2;
    void *temp_r24;
    s32 phi_r26;
    u8 *phi_r24;
    u16 phi_r25;

    temp_r3 = (int *) (fn_80174E1C());
    temp_r29 = M2C_FIELD(temp_r3, u32 *, 0);
    temp_r25 = M2C_FIELD(temp_r3, u32 *, 4);
    temp_ret = fn_80194654(arg0, 2U, 1U, 3U, 0U);
    temp_r3_2 = temp_ret;
    if (0 > temp_r3_2) {
        fn_801F75F0((u32) &lbl_80215C08, (*( f32 *)(void *)&(temp_ret)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        return 0U;
    }
    temp_r27 = (temp_r29 * temp_r25 * 4) + 0x12;
    temp_ret_2 = fn_8015FFD4(temp_r27);
    temp_r3_3 = temp_ret_2;
    if (!temp_r3_3) {
        fn_801F75F0((u32) ((u8 *)&lbl_80215C08 + 0x1C), (*( f32 *)(void *)&(temp_ret_2)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        return 0U;
    }
    fn_80157F44(temp_r3_3);
    phi_r26 = temp_r25 - 1;
    phi_r24 = (unsigned char *) (temp_r3_3 + fn_8015CB84(temp_r3_3, temp_r29, temp_r25));
loop_9:
    if ((phi_r26 >= 0) != 0) {
        phi_r25 = 0U;
loop_7:
        if (phi_r25 < temp_r29) {
            fn_8015810C((u32) phi_r25, (u32) (u16) phi_r26);
            M2C_FIELD(phi_r24, s8 *, 0) = (s8) sp8;
            M2C_FIELD(phi_r24, u8 *, 1) = (u8) (sp8 >> 8U);
            M2C_FIELD(phi_r24, u8 *, 2) = (u8) (sp8 >> 0x10U);
            M2C_FIELD(phi_r24, s8 *, 3) = (s8) (sp8 >> 0x18U);
            temp_r24 = phi_r24 + 4;
            phi_r25 += 1;
            phi_r24 = temp_r24;
            phi_r24 = temp_r24;
            goto loop_7;
        }
        phi_r26 -= 1;
        goto loop_9;
    }
    temp_ret_3 = fn_80194B40(temp_r3_2, (s32) temp_r3_3, temp_r27);
    if (temp_ret_3 < (u32) temp_r27) {
        fn_80194930((u32) temp_r3_2, (u32) (u64) fn_801F75F0((u32) ((u8 *)&lbl_80215C08 + 0x5C), (*( f32 *)(void *)&(temp_ret_3)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)), ((s32)0));
        fn_80160030((s32) temp_r3_3);
        return 0U;
    }
    fn_80194930((u32) temp_r3_2, (u32) (u64) temp_ret_3, ((s32)0));
    fn_80160030((s32) temp_r3_3);
    return 1U;
}
