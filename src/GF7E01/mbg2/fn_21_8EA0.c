#include "types.h"

extern s16 lbl_21_bss_44C0[];
extern s32 lbl_21_bss_84C0;
extern s32 lbl_21_data_783C;
void fn_21_8E40(void);

u32 fn_21_8EA0(s16 *out) {
    if (lbl_21_data_783C == 0) {
        fn_21_8E40();
        return 0;
    }
    *out = lbl_21_bss_44C0[lbl_21_bss_84C0];
    lbl_21_bss_44C0[lbl_21_bss_84C0] = 0;
    lbl_21_bss_84C0++;
    if (lbl_21_bss_84C0 == 0x2000) {
        lbl_21_bss_84C0 = 0;
    }
    lbl_21_data_783C--;
    return 1;
}

__declspec(section ".text") static const u8 pad[12] = {0};
