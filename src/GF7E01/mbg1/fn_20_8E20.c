#include "types.h"

extern s16 lbl_20_bss_44C0[];
extern s32 lbl_20_bss_84C0;
extern s32 lbl_20_data_B830;
extern s32 lbl_20_data_B834;

void fn_20_8E20(void) {
    u32 i;
    for (i = 0; i < 0x2000; i++) {
        lbl_20_bss_44C0[i] = 0;
    }
    lbl_20_bss_84C0 = 0;
    lbl_20_data_B830 = 0x690;
    lbl_20_data_B834 = 0x690;
}

__declspec(section ".text") static const u8 pad[24] = {0};
