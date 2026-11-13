#pragma ppc_unroll_factor_limit 1
#include "types.h"

u32 fn_8019B9F4(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    s32 temp_r0;
    s32 temp_r10;
    u32 temp_r10_2;
    s32 temp_r4;
    u32 temp_r31;
    s32 temp_r5;
    u32 temp_r10_3;
    u32 b0;
    s32 temp_r11;

    temp_r10 = (((((M2C_FIELD(arg0, u8 *, 0) & ~0xFF00) | ((M2C_FIELD(arg0, u8 *, 1) << 8) & 0xFF00)) & ~0xFF0000) | ((M2C_FIELD(arg0, u8 *, 2) << 0x10) & 0xFF0000)) & ~0xFF000000) | (M2C_FIELD(arg0, u8 *, 3) << 0x18);
    if (((u32) (temp_r10 + 0xFF9C0000) != 0x732EU) && ((u32) (temp_r10 + 0x9B920000) != 0x732EU)) {
        return 0U;
    }
    temp_r10_2 = (((((M2C_FIELD(arg0, u8 *, 4) & ~0xFF00) | ((M2C_FIELD(arg0, u8 *, 5) << 8) & 0xFF00)) & ~0xFF0000) | ((M2C_FIELD(arg0, u8 *, 6) << 0x10) & 0xFF0000)) & ~0xFF000000) | (M2C_FIELD(arg0, u8 *, 7) << 0x18);
    temp_r0 = ((((((temp_r10_2 >> 8U) & 0xFF00 & ~0xFF) | (temp_r10_2 >> 0x18U)) & ~0xFF0000) | ((temp_r10_2 << 8) & 0xFF0000)) & ~0xFF000000) | (temp_r10_2 << 0x18);
    if (temp_r0 > (s32) arg1) {
        return 0U;
    }
    temp_r31 = (((((M2C_FIELD(arg0, u8 *, 0xC) & ~0xFF00) | ((M2C_FIELD(arg0, u8 *, 0xD) << 8) & 0xFF00)) & ~0xFF0000) | ((M2C_FIELD(arg0, u8 *, 0xE) << 0x10) & 0xFF0000)) & ~0xFF000000) | (M2C_FIELD(arg0, u8 *, 0xF) << 0x18);
    temp_r11 = ((((((temp_r31 >> 8U) & 0xFF00 & ~0xFF) | (temp_r31 >> 0x18U)) & ~0xFF0000) | ((temp_r31 << 8) & 0xFF0000)) & ~0xFF000000) | (temp_r31 << 0x18);
    temp_r10_3 = (((((M2C_FIELD(arg0, u8 *, 8) & ~0xFF00) | ((M2C_FIELD(arg0, u8 *, 9) << 8) & 0xFF00)) & ~0xFF0000) | ((M2C_FIELD(arg0, u8 *, 0xA) << 0x10) & 0xFF0000)) & ~0xFF000000) | (M2C_FIELD(arg0, u8 *, 0xB) << 0x18);
    temp_r4 = ((((((temp_r10_3 >> 8U) & 0xFF00 & ~0xFF) | (temp_r10_3 >> 0x18U)) & ~0xFF0000) | ((temp_r10_3 << 8) & 0xFF0000)) & ~0xFF000000) | (temp_r10_3 << 0x18);
    switch (temp_r11) {                             /* switch 1; irregular */
    case 1:                                         /* switch 1 */
        *((u8 *)0) = 2;
        *((u8 *)0) = 8;
block_15:
        M2C_FIELD(arg2, M2C_UNK *, 0) = (s32) ((((((M2C_FIELD(arg0, u8 *, 0x10) & ~0xFF00) | ((M2C_FIELD(arg0, u8 *, 0x11) << 8) & 0xFF00)) & ~0xFF0000) | ((M2C_FIELD(arg0, u8 *, 0x12) << 0x10) & 0xFF0000)) & ~0xFF000000) | (M2C_FIELD(arg0, u8 *, 0x13) << 0x18));
        ((s32)0);
        M2C_FIELD(arg3, M2C_UNK *, 0) = (s32) ((((((M2C_FIELD(arg0, u8 *, 0x14) & ~0xFF00) | ((M2C_FIELD(arg0, u8 *, 0x15) << 8) & 0xFF00)) & ~0xFF0000) | ((M2C_FIELD(arg0, u8 *, 0x16) << 0x10) & 0xFF0000)) & ~0xFF000000) | (M2C_FIELD(arg0, u8 *, 0x17) << 0x18));
        ((s32)0);
        temp_r5 = *((u8 *)0);
        switch (temp_r5) {                          /* switch 2; irregular */
        case 2:                                     /* switch 2 */
            *((u8 *)0) = temp_r4 / (s32) M2C_FIELD(arg3, M2C_UNK *, 0);
            break;
        case 1:                                     /* switch 2 */
            *((u8 *)0) = temp_r4 / (s32) M2C_FIELD(arg3, M2C_UNK *, 0);
            break;
        case 0:                                     /* switch 2 */
            *((u8 *)0) = (s32) ((s32) (((u32) temp_r4 >> 0x1FU) + temp_r4) >> 1) / (s32) M2C_FIELD(arg3, M2C_UNK *, 0);
            break;
        default:                                    /* switch 2 */
            *((u8 *)0) = 0x7FFF0000;
            break;
        }
        return arg0 + temp_r0;
    case 2:                                         /* switch 1 */
        *((u8 *)0) = 1;
        *((u8 *)0) = 8;
        goto block_15;
    case 3:                                         /* switch 1 */
        *((u8 *)0) = 0;
        *((u8 *)0) = 0x10;
        goto block_15;
    default:                                        /* switch 1 */
        return 0U;
    }
}
