#include "types.h"

extern u8 lbl_19_bss_18[];
extern u32 lbl_19_data_B7FC;
extern u32 lbl_19_data_B800;

s32 fn_19_7900(u32 arg) {
    u8 *p = lbl_19_bss_18;
    u32 v;
    u32 c;
    s16 n;
    u8 s;

    if (*(s8 *) (p + 0x376) == 0) {
        *(u8 *) (p + 0x375) = 0;
        *(u8 *) (p + 0x376) = 1;
    }
    n = arg >> 16;
    v = lbl_19_data_B7FC;
    c = lbl_19_data_B800;
    for (; n != 0; n--) {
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
    lbl_19_data_B7FC = v;
    if (v & 1) {
        return *(s8 *) (p + 0x374);
    }
    return -*(s8 *) (p + 0x374);
}
