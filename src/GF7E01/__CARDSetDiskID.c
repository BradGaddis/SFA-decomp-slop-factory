#include "types.h"

__declspec(section ".data") extern u8 lbl_802F9820[];

void __CARDSetDiskID(u32 arg0) {
    u8 *p = lbl_802F9820;

    *(u32 *) (p + 0x10C) = arg0 ? arg0 : (u32) (p + 0x220);
    *(u32 *) (p + 0x21C) = arg0 ? arg0 : (u32) (p + 0x220);
}
