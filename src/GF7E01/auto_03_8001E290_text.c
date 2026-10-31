#include "types.h"

typedef struct Rec {
    u16 count[0x3A];
} Rec;

extern u8 lbl_802A2B60[];
extern u8 lbl_802A2E54[];

void fn_8001E290(u32 a, u32 b) {
    s32 v;
    u16 *p;

    if (b >= 4) {
        return;
    }

    v = -1;
    switch (a) {
    case 0xC:
        v = 0;
        break;
    }
    if (v < 0) {
        return;
    }

    p = &((Rec *) (lbl_802A2E54 + 0x84))[b].count[v];
    if (*p >= 0xFFFF) {
        return;
    }
    (*p)++;
}

void fn_8001E2E8(u32 a, u32 b) {
    s32 v;
    u16 *p;

    if (b >= 4) {
        return;
    }

    v = -1;
    switch (a) {
    case 11:
        v = 2;
        break;
    case 13:
        v = 1;
        break;
    case 15:
        v = 3;
        break;
    case 16:
        v = 4;
        break;
    case 27:
        v = 8;
        break;
    case 17:
        v = 8;
        break;
    case 20:
        v = 5;
        break;
    case 21:
        v = 6;
        break;
    case 22:
        v = 7;
        break;
    }

    if (v < 0) {
        return;
    }

    p = &((Rec *) (lbl_802A2E54 + 0x84))[b].count[v];
    if (*p >= 0xFFFF) {
        return;
    }
    (*p)++;
}

s32 fn_8001E398(void) {
    if (lbl_802A2B60[0x13D] == 1 && lbl_802A2E54[7] < lbl_802A2B60[0x153]) {
        return 1;
    }
    return 0;
}
