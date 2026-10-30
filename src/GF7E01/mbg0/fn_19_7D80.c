#include "types.h"

__declspec(section ".data") extern u8 lbl_19_data_B3E8[];
__declspec(section ".data") extern u8 lbl_19_bss_16C[];

extern s32 fn_19_7D60(u32);
extern void fn_19_7C60(u16);

void fn_19_7D80(u16 arg) {
    switch (arg) {
    case 0x10:
        *(s32 *) (lbl_19_bss_16C + 8) = fn_19_7D60(lbl_19_data_B3E8[0x10] & 0xF);
        break;
    case 0x11:
        *(u16 *) (lbl_19_bss_16C + 0x1E) = lbl_19_data_B3E8[0x11] & 0x7F;
        fn_19_7C60(*(u16 *) (lbl_19_bss_16C + 0x1E));
        break;
    case 0x12:
        *(u16 *) (lbl_19_bss_16C + 0x18) = lbl_19_data_B3E8[0x12] << 6;
        break;
    case 0x13:
        *(u32 *) (lbl_19_bss_16C + 0x10) = lbl_19_data_B3E8[0x13] << 4;
        break;
    }
}
