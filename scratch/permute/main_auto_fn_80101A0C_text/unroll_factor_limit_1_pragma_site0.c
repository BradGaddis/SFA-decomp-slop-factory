#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8025B960;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802D94D0;
extern u32 lbl_80385B14;
extern void *lbl_8038631C;
extern const f32 lbl_80389D50;
extern const f32 lbl_80389E1C;
extern const f32 lbl_80389E20;

void fn_80101A0C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6) {
    void *temp_r5;
    void *temp_r11;
    f32 temp_f2;

    temp_r5 = (u8 *)&lbl_802D94D0 + (lbl_80385B14 * 0x38);
    temp_r11 = (u8 *)&lbl_8025B960 + 0xC8 + ((s8) *((u8 *)&lbl_8025B960 + 0x8C + M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C)) * 0x54);
    lbl_8038631C = temp_r11;
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x14D) != 0) {
            switch (arg0) {                         /* switch 1 */
            case 0:                                 /* switch 1 */
                lbl_8038631C = (u8 *)&lbl_8025B960 + 0xFE0;
                break;
            case 1:                                 /* switch 1 */
                lbl_8038631C = (u8 *)&lbl_8025B960 + 0xFE0 + 0x54;
                break;
            case 2:                                 /* switch 1 */
                lbl_8038631C = (u8 *)&lbl_8025B960 + 0xFE0 + 0xA8;
                break;
            case 10:                                /* switch 1 */
                lbl_8038631C = (u8 *)&lbl_8025B960 + 0xFE0 + 0xFC;
                break;
            case 4:                                 /* switch 1 */
                lbl_8038631C = (u8 *)&lbl_8025B960 + 0xFE0 + 0x150;
                break;
            case 5:                                 /* switch 1 */
                lbl_8038631C = (u8 *)&lbl_8025B960 + 0xFE0 + 0x1A4;
                break;
            case 6:                                 /* switch 1 */
                lbl_8038631C = (u8 *)&lbl_8025B960 + 0xFE0 + 0x1F8;
                break;
            case 3:                                 /* switch 1 */
                lbl_8038631C = (u8 *)&lbl_8025B960 + 0xFE0 + 0x24C;
                break;
            case 9:                                 /* switch 1 */
                lbl_8038631C = (u8 *)&lbl_8025B960 + 0xFE0 + 0x2A0;
                break;
            case 12:                                /* switch 1 */
                lbl_8038631C = (u8 *)&lbl_8025B960 + 0xFE0 + 0x2F4;
                break;
            case 13:                                /* switch 1 */
                lbl_8038631C = (u8 *)&lbl_8025B960 + 0xFE0 + 0x348;
                break;
            case 15:                                /* switch 1 */
                lbl_8038631C = (u8 *)&lbl_8025B960 + 0xFE0 + 0x39C;
                break;
            case 16:                                /* switch 1 */
                lbl_8038631C = (u8 *)&lbl_8025B960 + 0xFE0 + 0x3F0;
                break;
            default:                                /* switch 1 */
                lbl_8038631C = temp_r11;
                break;
            }
        } else {
            lbl_8038631C = temp_r11;
        }
    } else {
        switch ((s32) arg0) {                       /* switch 2; irregular */
        case 1:                                     /* switch 2 */
            if ((s32) arg1 == 0) {
                if (M2C_FIELD(temp_r5, f32 *, 4) > lbl_80389E1C) {
                    lbl_8038631C = (u8 *)&lbl_8025B960 + 0xD40 + 0x54;
                } else {
                    lbl_8038631C = (u8 *)&lbl_8025B960 + 0xD40;
                }
            } else {
                lbl_8038631C = (u8 *)&lbl_8025B960 + 0xD40;
            }
            break;
        case 10:                                    /* switch 2 */
            if ((s32) arg1 == 1) {
                lbl_8038631C = (u8 *)&lbl_8025B960 + 0xDE8 + 0x54;
            } else if (M2C_FIELD(temp_r5, f32 *, 0) > lbl_80389E20) {
                lbl_8038631C = (u8 *)&lbl_8025B960 + 0xDE8;
            } else {
                lbl_8038631C = (u8 *)&lbl_8025B960 + 0xDE8 + 0x54;
            }
            break;
        case 6:                                     /* switch 2 */
            if ((s32) arg1 == 1) {
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0x1B) {
                    lbl_8038631C = (u8 *)&lbl_8025B960 + 0xE90 + 0xA8;
                } else {
                    lbl_8038631C = (u8 *)&lbl_8025B960 + 0xE90 + 0xFC;
                }
            } else {
                temp_f2 = M2C_FIELD(temp_r5, f32 *, 0);
                if ((temp_f2 > lbl_80389D50) && (M2C_FIELD(temp_r5, f32 *, 8) < lbl_80389D50)) {
                    lbl_8038631C = (u8 *)&lbl_8025B960 + 0xE90;
                } else if ((temp_f2 < lbl_80389D50) && (M2C_FIELD(temp_r5, f32 *, 8) > lbl_80389D50)) {
                    lbl_8038631C = (u8 *)&lbl_8025B960 + 0xE90 + 0x54;
                } else if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0x1B) {
                    lbl_8038631C = (u8 *)&lbl_8025B960 + 0xE90 + 0xA8;
                } else {
                    lbl_8038631C = (u8 *)&lbl_8025B960 + 0xE90 + 0xFC;
                }
            }
            break;
        case 0:
        default:                                    /* switch 2 */
            lbl_8038631C = temp_r11;
            break;
        }
    }
    fn_800FE4A0(lbl_80385B14, (u32) M2C_FIELD(temp_r5, u16 *, 0x18), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
}
