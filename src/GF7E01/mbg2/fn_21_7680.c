#include "types.h"

extern u32 lbl_21_data_7530[];
extern u32 lbl_19_data_B578[];
extern u8 lbl_19_data_B508[];
extern u32 lbl_19_data_B728;
extern u32 lbl_19_data_B72C[];

u32 fn_21_7680(u16 i) {
    return lbl_21_data_7530[i];
}

__declspec(section ".text") static const u8 pad[12] = {0};
