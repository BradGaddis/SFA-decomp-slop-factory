#include "types.h"

__declspec(section ".data") extern s32 lbl_17_bss_264;
__declspec(section ".data") extern f32 lbl_17_rodata_138;
__declspec(section ".data") extern f32 lbl_17_rodata_13C;
__declspec(section ".data") extern f32 lbl_17_rodata_C0;
__declspec(section ".data") extern f32 lbl_17_rodata_CC;
extern f32 lbl_80385B08;

void fn_17_2F94(void *arg0) {
    s32 temp_r7;
    u8 temp_r0;
    u8 temp_r5;
    u8 temp_r5_2;
    u8 temp_r6;
    u8 temp_r6_2;

    temp_r0 = M2C_FIELD(arg0, u8 *, 0x20E);
    switch (temp_r0) {                              /* switch 1 */
    case 0:                                         /* switch 1 */
        M2C_FIELD(arg0, s32 *, 0xC8) = 0;
        M2C_FIELD(arg0, f32 *, 0x210) = (f32) lbl_17_rodata_138;
        M2C_FIELD(arg0, u8 *, 0x20E) = 1U;
        return;
    case 1:                                         /* switch 1 */
        M2C_FIELD(arg0, f32 *, 0x210) = (f32) (M2C_FIELD(arg0, f32 *, 0x210) - lbl_80385B08);
        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
        if (M2C_FIELD(arg0, f32 *, 0x210) == lbl_17_rodata_13C) {
            M2C_FIELD(arg0, s8 *, 0x1FE) = 3;
            M2C_FIELD(arg0, u8 *, 0x20E) = 2U;
            return;
        }
    default:                                        /* switch 1 */
        return;
    case 2:                                         /* switch 1 */
        M2C_FIELD(arg0, f32 *, 0x210) = (f32) (M2C_FIELD(arg0, f32 *, 0x210) - lbl_80385B08);
        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
        if (M2C_FIELD(arg0, f32 *, 0x210) == lbl_17_rodata_CC) {
            M2C_FIELD(arg0, s8 *, 0x1FF) = 1;
        }
        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
        if (M2C_FIELD(arg0, f32 *, 0x210) == lbl_17_rodata_C0) {
            M2C_FIELD(arg0, u8 *, 0x20E) = 3U;
            return;
        }
        break;
    case 3:                                         /* switch 1 */
        temp_r6 = M2C_FIELD(arg0, u8 *, 0x177);
        if (temp_r6 >= 6U) {
            M2C_FIELD(arg0, s32 *, 0xC8) = 5;
            M2C_FIELD(arg0, u8 *, 0x20E) = 7U;
            return;
        }
        temp_r7 = (temp_r6 * 0x10) & 0xFF0;
        if ((s32) M2C_FIELD(arg0, s32 *, 0x214) >= (s32) *(lbl_17_bss_264 + temp_r7)) {
            if (M2C_FIELD((lbl_17_bss_264 + temp_r7), f32 *, 4) > lbl_17_rodata_C0) {
                M2C_FIELD(arg0, f32 *, 0x1EC) = (f32) lbl_17_rodata_C0;
                M2C_FIELD(arg0, s32 *, 0xC8) = 1;
                M2C_FIELD(arg0, u8 *, 0x20E) = 4U;
                return;
            }
            goto block_14;
        }
block_14:
        if ((u8) M2C_FIELD(arg0, u8 *, 0x20F) == 0) {
            if (temp_r6 < 6U) {
loop_17:
                temp_r6_2 = M2C_FIELD(arg0, u8 *, 0x20D);
                temp_r5 = *(lbl_17_bss_264 + ((M2C_FIELD(arg0, u8 *, 0x177) * 0x10) + temp_r6_2 + 8));
                M2C_FIELD(arg0, u8 *, 0x20D) = (u8) (temp_r6_2 + 1);
                if ((u8) M2C_FIELD(arg0, u8 *, 0x20D) >= 8U) {
                    M2C_FIELD(arg0, u8 *, 0x20D) = 0U;
                }
                if ((s8) temp_r5 == 0) {
                    goto loop_17;
                }
                switch ((s8) temp_r5) {             /* switch 2; irregular */
                case 1:                             /* switch 2 */
                    M2C_FIELD(arg0, s32 *, 0xC8) = 2;
                    M2C_FIELD(arg0, u8 *, 0x20F) = 1U;
                    return;
                case 2:                             /* switch 2 */
                    if ((u8) M2C_FIELD(arg0, u8 *, 0x177) != 5) {
                        M2C_FIELD(arg0, s32 *, 0xC8) = 3;
                        M2C_FIELD(arg0, u8 *, 0x20F) = 1U;
                        M2C_FIELD(arg0, u8 *, 0x20E) = 5U;
                        return;
                    }
                    goto loop_17;
                case 3:                             /* switch 2 */
                    M2C_FIELD(arg0, s32 *, 0xC8) = 4;
                    M2C_FIELD(arg0, u8 *, 0x20F) = 1U;
                    M2C_FIELD(arg0, u8 *, 0x20E) = 6U;
                    return;
                }
            }
        }
        break;
    case 4:                                         /* switch 1 */
        M2C_FIELD(arg0, f32 *, 0x1EC) = (f32) (M2C_FIELD(arg0, f32 *, 0x1EC) + lbl_80385B08);
        temp_r5_2 = M2C_FIELD(arg0, u8 *, 0x177);
        if (M2C_FIELD(arg0, f32 *, 0x1EC) > M2C_FIELD((lbl_17_bss_264 + ((temp_r5_2 * 0x10) & 0xFF0)), f32 *, 4)) {
            if (temp_r5_2 == 5) {
                M2C_FIELD(arg0, s32 *, 0xC8) = 3;
                M2C_FIELD(arg0, u8 *, 0x20F) = 1U;
                M2C_FIELD(arg0, u8 *, 0x20E) = 5U;
                return;
            }
            M2C_FIELD(arg0, u8 *, 0x20F) = 0U;
            M2C_FIELD(arg0, u8 *, 0x20E) = 3U;
            return;
        }
        break;
    case 5:                                         /* switch 1 */
        if ((u8) M2C_FIELD(arg0, u8 *, 0x20F) == 0) {
            M2C_FIELD(arg0, s32 *, 0xC8) = 2;
            M2C_FIELD(arg0, u8 *, 0x20E) = 3U;
            return;
        }
        break;
    case 6:                                         /* switch 1 */
        if ((u8) M2C_FIELD(arg0, u8 *, 0x20F) == 0) {
            M2C_FIELD(arg0, s32 *, 0xC8) = 2;
            M2C_FIELD(arg0, u8 *, 0x20E) = 3U;
            return;
        }
        break;
    case 7:                                         /* switch 1 */
        if ((u8) M2C_FIELD(arg0, u8 *, 0x20C) != 0) {
            M2C_FIELD(arg0, s32 *, 0xC8) = 6;
            M2C_FIELD(arg0, u8 *, 0x20E) = 8U;
            return;
        }
        break;
    }
}