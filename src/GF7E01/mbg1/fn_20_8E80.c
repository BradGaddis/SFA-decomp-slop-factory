#include "types.h"

extern s16 lbl_20_bss_44C0[];
extern s32 lbl_20_bss_84C0;
extern s32 lbl_20_data_B834;
void fn_20_8E20(void);

u32 fn_20_8E80(s16 *out) {
    if (lbl_20_data_B834 == 0) {
        fn_20_8E20();
        return 0;
    }
    *out = lbl_20_bss_44C0[lbl_20_bss_84C0];
    lbl_20_bss_44C0[lbl_20_bss_84C0] = 0;
    lbl_20_bss_84C0++;
    if (lbl_20_bss_84C0 == 0x2000) {
        lbl_20_bss_84C0 = 0;
    }
    lbl_20_data_B834--;
    return 1;
}

__declspec(section ".text") static const u8 pad[12] = {0};
