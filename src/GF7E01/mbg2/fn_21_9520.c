#include "types.h"

extern s32 lbl_21_data_773C;
extern s32 lbl_21_data_7740;
extern u8 lbl_21_bss_1C[];
extern u8 lbl_21_bss_34[];
void fn_21_9180(void);

void fn_21_9520(u8 a) {
    lbl_21_data_773C = 0x280;
    lbl_21_data_7740 = 0xA0;
    lbl_21_bss_1C[0] = 0;
    lbl_21_bss_34[0] = a;
    fn_21_9180();
}

__declspec(section ".text") static const u8 pad[16] = {0};
