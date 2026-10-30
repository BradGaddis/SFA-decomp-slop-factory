#include "types.h"

__declspec(section ".data") extern s16 lbl_13_data_148[4];

s32 fn_13_69EC(s32 unused, u8 *p) {
    lbl_13_data_148[0] = *(s16 *)(p + 0x14);
    lbl_13_data_148[1] = *(s16 *)(p + 0x16);
    lbl_13_data_148[2] = *(s16 *)(p + 0x18);
    lbl_13_data_148[3] = *(s16 *)(p + 0x1A);
    return 0;
}
