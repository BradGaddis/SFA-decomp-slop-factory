#include "types.h"

typedef struct {
    u8 pad00[0x48];
    s32 f48;
    u32 f4C;
    s32 f50;
    s32 f54;
    u8 pad58[0x04];
} Entry;

extern Entry lbl_803358E8[];

void fn_80194D08(s32 code, Entry *entry) {
    s32 idx;

    for (idx = 0; idx < 0x10; idx++) {
        if (&lbl_803358E8[idx] == entry) {
            break;
        }
    }
    if (idx == 0x10) {
        return;
    }
    if (code == -1) {
        lbl_803358E8[idx].f54 = -1;
        code = -7;
    } else if (code == -3) {
        lbl_803358E8[idx].f54 = -1;
        code = -1;
    } else {
        lbl_803358E8[idx].f48 += code;
        lbl_803358E8[idx].f54 = 0;
    }
    if (lbl_803358E8[idx].f4C != 0) {
        ((void (*)(s32, s32, s32))lbl_803358E8[idx].f4C)(
            idx, code, lbl_803358E8[idx].f50);
    }
}
