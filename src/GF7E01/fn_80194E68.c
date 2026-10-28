#include "types.h"

typedef struct Entry Entry;
struct Entry {
    u8 pad0[0x48];
    s32 f48;
    void (*fn4C)(u32, s32, s32);
    s32 f50;
    u32 f54;
    u8 pad58[4];
};

__declspec(section ".data") extern Entry lbl_803358E8[];

void fn_80194E68(u32 idx, s32 arg1) {
    if (arg1 == 0) {
        lbl_803358E8[idx].f48 += arg1;
        lbl_803358E8[idx].f54 = 0;
    } else {
        lbl_803358E8[idx].f54 = -1;
    }
    if (lbl_803358E8[idx].fn4C != NULL) {
        lbl_803358E8[idx].fn4C(idx, arg1, lbl_803358E8[idx].f50);
    }
}
