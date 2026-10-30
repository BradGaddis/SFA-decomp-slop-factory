#include "types.h"

extern u8 lbl_802E1740[];
extern u32 lbl_803867C0;
extern u32 lbl_803867C4;
extern u32 lbl_803867CC;
extern u32 lbl_803867D0;

void fn_80146F3C(void) {
    lbl_803867D0 = 0;
    lbl_803867C0 = 0;
    lbl_803867C4 = (u32)lbl_802E1740;
    lbl_803867CC = 1;
}
