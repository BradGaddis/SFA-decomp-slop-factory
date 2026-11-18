#include "types.h"

extern u8 lbl_19_bss_18[];
extern u8 lbl_19_data_B3E8[];
extern u8 lbl_19_data_B4E8[];
extern s32 fn_19_8020(u16);

void fn_19_80A0(s32 arg) {
    u8 *g = lbl_19_bss_18;
    u32 lo;
    u32 hi;
    u32 tmp;
    u8 *s;

    switch (arg & 0xFFFF) {
    case 8:
        s = g + 0xBC;
        lo = *(u32 *) (s + 0x14) & 0xFF;
        hi = *(u8 *) (lbl_19_data_B3E8 + 8) & 0x7F;
        if (hi != 0) {
            *(u32 *) (s + 0x24) = hi + 1;
        } else {
            *(u32 *) (s + 0x24) = 0;
        }
        if (*(u8 *) (g + 0xBC) != 0) {
            if (*(u8 *) (s + 0x4A) != 0) {
                *(u32 *) (s + 0x14) = (*(u8 *) (lbl_19_data_B3E8 + 8) >> 7) & 1;
                *(u32 *) (s + 0x20) = *(u32 *) (s + 0x24);
                goto done;
            }
        }
        if (*(u8 *) (g + 0xBC) != 0) {
            if (lo != 0) {
                if (((*(u8 *) (lbl_19_data_B3E8 + 8) >> 7) & 1) == 0) {
                    *(u32 *) (s + 0x14) = 0;
                    *(u32 *) (s + 0x20) = *(u32 *) (s + 0x24);
                    *(u8 *) (s + 0x4A) = 0x80;
                    goto done;
                }
                *(u32 *) (s + 0x20) = *(u32 *) (s + 0x24);
            }
        } else if (*(u8 *) (s + 0x4A) != 0) {
            *(u32 *) (s + 0x20) = *(u32 *) (s + 0x24);
            *(u32 *) (s + 0x14) = (*(u8 *) (lbl_19_data_B3E8 + 8) >> 7) & 1;
            if (((*(u8 *) (lbl_19_data_B3E8 + 0x15) >> 2) & 1) != 0) {
                *(u8 *) (g + 0xBC) = 1;
            }
        }
done:
        if (hi == 0 && *(u32 *) (s + 0x14) == 0) {
            *(u8 *) (g + 0xBC) = 0;
        }
        break;
    case 10:
        tmp = *(u8 *) (lbl_19_data_B3E8 + 0xA);
        tmp |= (*(u8 *) (lbl_19_data_B3E8 + 0xB) << 8) & 0x7FF;
        *(u16 *) (g + 0xBC + 0xC) = (u16) tmp;
        *(u32 *) (g + 0xBC + 8) = fn_19_8020((u16) tmp);
        break;
    case 11:
        tmp = *(u8 *) (lbl_19_data_B3E8 + 0xA);
        tmp |= (*(u8 *) (lbl_19_data_B3E8 + 0xB) << 8) & 0x7FF;
        *(u16 *) (g + 0xBC + 0xC) = (u16) tmp;
        *(u32 *) (g + 0x390) = 0;
        lo = *(u8 *) (lbl_19_data_B4E8 + ((*(u8 *) (lbl_19_data_B3E8 + 0xB) >> 3) & 0x1F));
        *(u32 *) (g + 0xBC + 0x18) = lo;
        *(u32 *) (g + 0xBC + 0x10) = lo << 2;
        if (*(u8 *) (g + 0xBC) == 0 || *(u32 *) (g + 0xBC + 0x20) == 0) {
            *(u32 *) (g + 0xBC + 4) = 0;
            *(u16 *) (g + 0xBC + 0x48) = 0;
            *(u8 *) (g + 0xBC + 0x1C) = (u8) ((0x7F - *(u32 *) (g + 0x384)) >> 3) + 0x10;
            *(u32 *) (g + 0xBC + 8) = fn_19_8020((u16) tmp);
        } else {
            *(u32 *) (g + 0xBC + 8) = fn_19_8020((u16) tmp);
        }
        *(u8 *) (g + 0xBC + 0x4A) = 0x3C;
        *(u32 *) (g + 0xBC + 0x14) = (*(u8 *) (lbl_19_data_B3E8 + 8) >> 7) & 1;
        *(u32 *) (g + 0xBC + 0x20) = *(u32 *) (g + 0xBC + 0x24);
        if (((*(u8 *) (lbl_19_data_B3E8 + 0x15) >> 2) & 1) != 0 && (*(u8 *) (lbl_19_data_B3E8 + 8) & 0x7F) != 0) {
            if (*(u8 *) (g + 0xBC) == 0) {
                *(u8 *) (g + 0xBC) = 1;
            }
        } else {
            *(u8 *) (g + 0xBC) = 0;
        }
        break;
    default:
        break;
    }
}
