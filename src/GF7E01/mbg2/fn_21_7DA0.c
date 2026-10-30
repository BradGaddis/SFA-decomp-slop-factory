#include "types.h"

__declspec(section ".data") extern u8 lbl_21_data_73F0[];
__declspec(section ".data") extern u8 lbl_21_bss_16C[];

extern s32 fn_21_7D80(u32);
extern void fn_21_7C80(u16);

void fn_21_7DA0(u16 arg) {
    switch (arg) {
    case 0x10:
        *(s32 *) (lbl_21_bss_16C + 8) = fn_21_7D80(lbl_21_data_73F0[0x10] & 0xF);
        break;
    case 0x11:
        *(u16 *) (lbl_21_bss_16C + 0x1E) = lbl_21_data_73F0[0x11] & 0x7F;
        fn_21_7C80(*(u16 *) (lbl_21_bss_16C + 0x1E));
        break;
    case 0x12:
        *(u16 *) (lbl_21_bss_16C + 0x18) = lbl_21_data_73F0[0x12] << 6;
        break;
    case 0x13:
        *(u32 *) (lbl_21_bss_16C + 0x10) = lbl_21_data_73F0[0x13] << 4;
        break;
    }
}
