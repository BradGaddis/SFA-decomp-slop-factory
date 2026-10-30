#include "types.h"

void fn_17_3594(u8 *arg0) {
    s32 idx;
    s32 i;
    s32 n;

    if (arg0[0x19D] != 0) {
        arg0[0x19D] = arg0[0x19D] - 1;
        return;
    }
    if (*(s32 *)(arg0 + 0xC8) != 2) {
        return;
    }
    if (arg0[0x172] >= 2) {
        return;
    }
    n = 6 - arg0[0x177];
    if (n > 1) {
        n = n - 1;
    }
    if ((s32)arg0[0x172] >= n) {
        return;
    }
    i = 0;
    if (arg0[0x168] == 0) {
        i = 1;
    }
    if (arg0[0x169] == 0) {
        i = i + 1;
    }
    if (arg0[0x16A] == 0) {
        i = i + 1;
    }
    if (arg0[0x16B] == 0) {
        i = i + 1;
    }
    if (arg0[0x16C] == 0) {
        i = i + 1;
    }
    if (arg0[0x16D] == 0) {
        i = i + 1;
    }
    if (i <= 0) {
        idx = -1;
    } else {
        arg0[0x1FD] = 1 - arg0[0x1FD];
        idx = (arg0[0x1FC] - arg0[0x1FD] + 4) % 6;
        while (arg0[idx + 0x168] != 0) {
            idx = (idx + 5) % 6;
        }
        arg0[0x1FC] = idx;
    }
    if (idx >= 0) {
        arg0[idx + 0x168] = 2;
        arg0[idx + 0x178] = 1;
        ((s32 *)(arg0 + 0x1A4))[idx] = 0;
        arg0[0x170] = arg0[0x170] + 1;
        arg0[0x172] = arg0[0x172] + 1;
        arg0[0x19D] = 3;
    }
}
