#include "types.h"

extern u8 lbl_20_data_B508[];

u8 fn_20_8000(u32 i) {
    return lbl_20_data_B508[i];
}

__declspec(section ".text") static const u8 pad[16] = {0};
