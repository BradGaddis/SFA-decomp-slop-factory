#include "types.h"

extern u8 lbl_19_data_B508[];

u8 fn_19_8000(u32 i) {
    return lbl_19_data_B508[i];
}

__declspec(section ".text") static const u8 pad[16] = {0};
