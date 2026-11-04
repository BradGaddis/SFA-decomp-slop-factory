#include "types.h"

extern u8 lbl_80336E20[];
extern u32 lbl_80386B80;

void fn_80197BE4(void) {
    if (lbl_80386B80 != 0) {
        return;
    }
    lbl_80386B80 = 1;
    lbl_80336E20[0xA] = 0;
    lbl_80336E20[0xC] = 0;
    lbl_80336E20[0x4] = 0;
    lbl_80336E20[0x6] = 1;
    lbl_80336E20[0x8] = 0;
    lbl_80336E20[0x7] = 0;
    lbl_80336E20[0x9] = 0;
    lbl_80336E20[0x5] = 0;
    lbl_80336E20[0xB] = 1;
    lbl_80336E20[0xA04A] = 0;
    lbl_80336E20[0xA04C] = 0;
    lbl_80336E20[0xA044] = 0;
    lbl_80336E20[0xA046] = 1;
    lbl_80336E20[0xA048] = 0;
    lbl_80336E20[0xA047] = 0;
    lbl_80336E20[0xA049] = 0;
    lbl_80336E20[0xA045] = 0;
    lbl_80336E20[0xA04B] = 1;
}
