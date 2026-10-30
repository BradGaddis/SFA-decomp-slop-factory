#include "types.h"

extern s32 lbl_19_data_B734;
extern s32 lbl_19_data_B738;
extern u8 lbl_19_bss_1C[];
extern u8 lbl_19_bss_34[];
void fn_19_9160(void);

void fn_19_9500(u8 a) {
    lbl_19_data_B734 = 0x280;
    lbl_19_data_B738 = 0xA0;
    lbl_19_bss_1C[0] = 0;
    lbl_19_bss_34[0] = a;
    fn_19_9160();
}

__declspec(section ".text") static const u8 pad[16] = {0};
