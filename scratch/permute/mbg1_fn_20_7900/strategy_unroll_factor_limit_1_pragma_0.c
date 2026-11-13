#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern u8 lbl_20_bss_18[];
extern u32 lbl_20_data_B7FC;
extern u32 lbl_20_data_B800;

s32 fn_20_7900(u32 arg) {
    u8 *p = lbl_20_bss_18;
    u32 i;
    u32 n;
    u32 v;
    u32 c;
    u32 s;
    u8 b;
    s32 r;

    if (*(s8 *) (p + 0x376) == 0) {
        *(u8 *) (p + 0x375) = 0;
        *(u8 *) (p + 0x376) = 1;
    }
    n = arg >> 16;
    v = lbl_20_data_B7FC;
    c = lbl_20_data_B800;
    s = *(u8 *) (p + 0x375);
    for (i = 0; i < n; i++) {
        s = v & 3;
        switch (s) {
        case 0:
        case 3:
            v = (v >> 1) | c;
            break;
        case 1:
        case 2:
            v >>= 1;
            break;
        }
    }
    *(u8 *) (p + 0x375) = s;
    lbl_20_data_B7FC = v;
    b = *(u8 *) (p + 0x374);
    if (v & 1) {
        r = (s8) b;
    } else {
        r = (s8) -b;
    }
    return r;
}
