#include "types.h"

extern s16 lbl_21_bss_44C0[];
extern s32 lbl_21_bss_84C0;
extern s32 lbl_21_data_7838;
extern s32 lbl_21_data_783C;

void fn_21_8E40(void) {
    u32 i;
    for (i = 0; i < 0x2000; i++) {
        lbl_21_bss_44C0[i] = 0;
    }
    lbl_21_bss_84C0 = 0;
    lbl_21_data_7838 = 0x690;
    lbl_21_data_783C = 0x690;
}

__declspec(section ".text") static const u8 pad[24] = {0};
