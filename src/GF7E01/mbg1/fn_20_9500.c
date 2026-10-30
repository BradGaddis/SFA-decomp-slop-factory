#include "types.h"

extern s32 lbl_20_data_B734;
extern s32 lbl_20_data_B738;
extern u8 lbl_20_bss_1C[];
extern u8 lbl_20_bss_34[];
void fn_20_9160(void);

void fn_20_9500(u8 a) {
    lbl_20_data_B734 = 0x280;
    lbl_20_data_B738 = 0xA0;
    lbl_20_bss_1C[0] = 0;
    lbl_20_bss_34[0] = a;
    fn_20_9160();
}

__declspec(section ".text") static const u8 pad[16] = {0};
