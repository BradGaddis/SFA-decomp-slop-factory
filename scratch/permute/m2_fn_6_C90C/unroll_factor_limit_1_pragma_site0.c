#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_6_data_0;
extern M2C_UNK lbl_8021D06C;
extern M2C_UNK lbl_802995E0;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802A2E40;

void fn_6_C90C(s32 arg0) {
    M2C_UNK *var_r24;
    M2C_UNK *var_r25;
    M2C_UNK *var_r26;
    s32 temp_r24;
    s32 temp_r3;
    s32 var_r23;
    u8 temp_r5;
    void *temp_r6;
    u8 *var_r22;

    fn_8001D904();
    temp_r24 = *((u8 *)&lbl_6_data_0 + 0x55C + ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 4) * 8));
    M2C_FIELD(&lbl_802995E0, s8 *, 3) = (s8) temp_r24;
    M2C_FIELD(&lbl_802A2E40, s8 *, 0) = (s8) temp_r24;
    M2C_FIELD(&lbl_802A2E40, u8 *, 1) = (u8) M2C_FIELD(&lbl_802995E0, u8 *, 6);
    M2C_FIELD(&lbl_802A2E40, u8 *, 2) = (u8) M2C_FIELD(&lbl_802995E0, u8 *, 8);
    M2C_FIELD(&lbl_802A2E40, s8 *, 5) = 4;
    M2C_FIELD(&lbl_802A2E40, u8 *, 4) = (u8) M2C_FIELD(&lbl_802995E0, u8 *, 0xF);
    M2C_FIELD(&lbl_802A2E40, u8 *, 7) = (u8) M2C_FIELD(&lbl_802995E0, u8 *, 0xC);
    M2C_FIELD(&lbl_802A2E40, u8 *, 3) = (u8) M2C_FIELD(&lbl_802995E0, u8 *, 0xD);
    M2C_FIELD(&lbl_802A2E40, u8 *, 0xF) = (u8) M2C_FIELD(&lbl_802995E0, u8 *, 0xE);
    M2C_FIELD(&lbl_802A2E40, u8 *, 8) = (u8) M2C_FIELD(&lbl_802995E0, u8 *, 0xA);
    M2C_FIELD(&lbl_802A2E40, s8 *, 9) = 0;
    M2C_FIELD(&lbl_802A2E40, u8 *, 0xA) = (u8) M2C_FIELD(&lbl_802995E0, u8 *, 0xB);
    M2C_FIELD(&lbl_802A2E40, s8 *, 0x10) = 0;
    if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x10) == 1) {
        goto block_7;
    }
    if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x10) >= 1) {
        goto block_4;
    }
    if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x10) >= 0) {
        goto block_6;
    }
    goto block_24;
block_4:
    if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x10) >= 3) {
        goto block_24;
    }
    goto block_13;
block_6:
    M2C_FIELD(&lbl_802A2E40, s8 *, 0x11) = 1;
    goto block_24;
block_7:
    M2C_FIELD(&lbl_802A2E40, s8 *, 0x11) = 1;
    if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x11) == 1) {
        goto block_12;
    }
    if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x11) >= 1) {
        goto block_13;
    }
    if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x11) >= 0) {
        goto block_11;
    }
    goto block_13;
block_11:
    M2C_FIELD(&lbl_802A2E40, s8 *, 0x12) = 2;
    goto block_13;
block_12:
    M2C_FIELD(&lbl_802A2E40, s8 *, 0x12) = 1;
block_13:
    if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x11) == 2) {
        goto block_22;
    }
    if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x11) >= 2) {
        goto block_18;
    }
    if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x11) == 0) {
        goto block_20;
    }
    if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x11) >= 0) {
        goto block_21;
    }
    goto block_24;
block_18:
    if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x11) >= 4) {
        goto block_24;
    }
    goto block_23;
block_20:
    M2C_FIELD(&lbl_802A2E40, s8 *, 0x11) = 1;
    M2C_FIELD(&lbl_802A2E40, s8 *, 0x12) = 2;
    M2C_FIELD(&lbl_802A2E40, s8 *, 0x13) = 3;
    goto block_24;
block_21:
    M2C_FIELD(&lbl_802A2E40, s8 *, 0x11) = 1;
    M2C_FIELD(&lbl_802A2E40, s8 *, 0x12) = 1;
    M2C_FIELD(&lbl_802A2E40, s8 *, 0x13) = 1;
    goto block_24;
block_22:
    M2C_FIELD(&lbl_802A2E40, s8 *, 0x11) = 0;
    M2C_FIELD(&lbl_802A2E40, s8 *, 0x12) = 1;
    M2C_FIELD(&lbl_802A2E40, s8 *, 0x13) = 1;
    goto block_24;
block_23:
    M2C_FIELD(&lbl_802A2E40, s8 *, 0x11) = 1;
    M2C_FIELD(&lbl_802A2E40, s8 *, 0x12) = 2;
    M2C_FIELD(&lbl_802A2E40, s8 *, 0x13) = 2;
block_24:
    M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) = 0U;
    var_r26 = &lbl_802A2E40;
    var_r25 = &lbl_802A2B60;
    var_r22 = (unsigned char *) (arg0 + 0x2DC);
    var_r24 = &lbl_802995E0;
    var_r23 = 0;
    goto loop_28;
block_25:
    temp_r3 = fn_8001CAB4((s32) (s8) M2C_FIELD(var_r22, u8 *, 0x21));
    M2C_FIELD(var_r26, u8 *, 0xB) = (u8) M2C_FIELD(var_r22, u8 *, 0x11);
    M2C_FIELD(var_r25, u8 *, 0x120) = (u8) *((u8 *)&lbl_6_data_0 + 0x650 + ((s8) M2C_FIELD(temp_r3, u8 *, 0x10) * 4));
    temp_r5 = M2C_FIELD(var_r25, u8 *, 0x120);
    M2C_FIELD(var_r25, s8 *, 0x124) = (s8) (2 & ((s32) ~((temp_r5 - 2) | (2 - temp_r5)) >> 0x1F));
    M2C_FIELD(var_r25, u8 *, 0x121) = (u8) ((s8) M2C_FIELD(temp_r3, u8 *, 0x17) == 0);
    M2C_FIELD(var_r25, u8 *, 0x122) = (u8) ((s8) M2C_FIELD(temp_r3, u8 *, 0x15) == 0);
    M2C_FIELD(var_r25, u8 *, 0x123) = (u8) ((s8) M2C_FIELD(temp_r3, u8 *, 0x16) == 0);
    M2C_FIELD(var_r25, u8 *, 0x125) = (u8) M2C_FIELD(temp_r3, u8 *, 0x18);
    M2C_FIELD(var_r25, u8 *, 0x126) = (u8) M2C_FIELD(var_r24, u8 *, 0x13);
    fn_801FA8E4((u32) (var_r22 + 0x2A), fn_8001C924((u32) (s8) M2C_FIELD(var_r22, u8 *, 0x21)), ((s32)0), ((s32)0));
    if ((u32) M2C_FIELD(var_r22, u32 *, 0) != 0xBU) {
        goto block_27;
    }
    M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) = (u8) (M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) | (1 << var_r23));
block_27:
    var_r26 += 1;
    var_r25 += 7;
    var_r24 += 1;
    var_r23 += 1;
    var_r22 += 0x3C;
loop_28:
    if (var_r23 < (s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x1A)) {
        goto block_25;
    }
    temp_r6 = &lbl_8021D06C + ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 4) * 7);
    M2C_FIELD(&lbl_802A2E40, s8 *, 6) = (s8) (M2C_FIELD(temp_r6, u8 *, 4) | (M2C_FIELD(temp_r6, u8 *, 1) & M2C_FIELD(((u8 *)&lbl_6_data_0 + 0x5DC + ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 6) * 0xC)), u8 *, 1)));
    M2C_FIELD(&lbl_802995E0, s32 *, 0x24) = fn_8001E43C();
    return;
}
