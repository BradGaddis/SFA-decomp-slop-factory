#include "types.h"

extern u8 lbl_20_bss_18[];
extern u32 lbl_20_data_B7FC;
__declspec(section ".data") extern u32 lbl_20_data_B800;

s8 fn_20_7900(u32 arg0) {
    u8* b;
    u32 i;
    u32 n;
    s32 v;
    s8 x;
    u32 state;
    u32 mask;

    b = lbl_20_bss_18;

    if ((s8)b[0x376] == 0) {
        b[0x375] = 0;
        b[0x376] = 1;
    }

    n = arg0 >> 16;
    state = lbl_20_data_B7FC;
    v = b[0x375];
    mask = lbl_20_data_B800;

    for (i = 0; i < n; i++) {
        v = state & 3;
        if (v == 3 || v == 0) {
            state = (state >> 1) | mask;
        } else if (v == 1) {
            state = state >> 1;
        }
    }

    b[0x375] = v;
    lbl_20_data_B7FC = state;

    x = (s8) (u32) $b[0x374];
    if (state & 1) {
        return x;
    }
    return -x;
}
