#include "types.h"

extern u8 lbl_21_data_7510[];

u8 fn_21_8020(u32 i) {
    return lbl_21_data_7510[i];
}

__declspec(section ".text") static const u8 pad[16] = {0};
