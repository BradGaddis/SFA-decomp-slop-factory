#include "types.h"

extern u8 lbl_19_bss_370[];
extern u8 lbl_19_bss_49C[];
extern void fn_801340A4(u8 *, u32, u32);

void fn_19_8A00(u16 arg0, u8 arg1) {
    u16 v;

    if (arg0 >= 0x5000U && arg0 <= 0x5015U) {
        arg0 = arg0 + -0xF40;
    }
    v = (u16) arg0;
    fn_801340A4(lbl_19_bss_49C, ((u32) (v - 0x4000) << 24) | ((arg1 & 0xFF) << 16), 0U);
    switch ((u8) v) {
    case 3:
        lbl_19_bss_370[0] = 2;
        break;
    case 7:
        lbl_19_bss_370[1] = 2;
        break;
    case 0xB:
        lbl_19_bss_370[2] = 2;
        break;
    case 0xF:
        lbl_19_bss_370[3] = 2;
        break;
    case 0x15:
        if (!(arg1 & 1)) {
            lbl_19_bss_370[0] = 1;
        }
        if (!(arg1 & 2)) {
            lbl_19_bss_370[1] = 1;
        }
        if (!(arg1 & 4)) {
            lbl_19_bss_370[2] = 1;
        }
        if (!(arg1 & 8)) {
            lbl_19_bss_370[3] = 1;
        }
        if (!(arg1 & 0x10)) {
            lbl_19_bss_370[4] = 1;
        }
        if (arg1 & 0x10) {
            lbl_19_bss_370[4] = 2;
        }
        break;
    case 0xC3:
        lbl_19_bss_370[6] = 2;
        break;
    case 0xC7:
        lbl_19_bss_370[7] = 2;
        break;
    case 0xCB:
        lbl_19_bss_370[8] = 2;
        break;
    case 0xD5:
        if (!(arg1 & 1)) {
            lbl_19_bss_370[6] = 1;
        }
        if (!(arg1 & 2)) {
            lbl_19_bss_370[7] = 1;
        }
        if (!(arg1 & 4)) {
            lbl_19_bss_370[8] = 1;
        }
        break;
    }
}
