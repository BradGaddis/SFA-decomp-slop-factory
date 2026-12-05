#include "types.h"

typedef struct {
    u8 pad0[0xC];
    u32 *f0C;
    u32 f10;
    u8 pad14[0x4];
    s16 f18;
    s16 f1A;
    s16 f1C;
    s16 f1E;
    u8 pad20[0x4];
} Ent;

__declspec(section ".data") extern Ent lbl_802B3A70[];
__declspec(section ".data") extern s16 lbl_802B8270[];
extern s16 lbl_80385D80;

s32 fn_80067984(s32 arg0, u32 arg1) {
    Ent *e;

    if (arg0 < 0 || arg0 >= 0x200) {
        return -1;
    }
    e = &lbl_802B3A70[arg0];
    e->f1A = e->f1A & ~0x7FF;
    e->f1A = e->f1A | arg1;
    e->f1E = e->f1A;
    return 0;
}

s32 fn_800679D4(s32 arg0, s32 arg1) {
    Ent *e;

    if (arg0 < 0 || arg0 >= 0x200) {
        return -1;
    }
    e = &lbl_802B3A70[arg0];
    e->f1A = e->f1C;
    e->f1E = e->f1A;
    return 0;
}

s32 fn_80067A14(s32 arg0, s32 arg1) {
    Ent *e;

    if (arg0 < 0 || arg0 >= 0x200) {
        return -1;
    }
    e = &lbl_802B3A70[arg0];
    e->f1A = e->f1A & ~0xFFF;
    e->f1E = e->f1A;
    return 0;
}

void fn_80067A58(void) {
    s32 i;
    s32 j;
    s16 v;
    s16 id;
    Ent *e;

    for (i = 0; i < lbl_80385D80; i++) {
        id = lbl_802B8270[i];
        e = &lbl_802B3A70[id];
        if (e->f0C == NULL) {
            continue;
        }
        if (*e->f0C == e->f10) {
            continue;
        }
        *(s16 *) ((u8 *) lbl_802B3A70 + id * 0x24 + 0x18) = -1;
        for (j = i; j < 0x1FF; j++) {
            v = lbl_802B8270[j + 1];
            lbl_802B8270[j] = v;
        }
        lbl_802B8270[0x1FF] = id;
        lbl_80385D80 = lbl_80385D80 - 1;
        i--;
    }
}

s32 fn_80067B58(s32 arg0) {
    s32 i;
    s32 j;
    s16 v;

    for (i = 0; i < lbl_80385D80; i++) {
        if (lbl_802B8270[i] == arg0) {
            break;
        }
    }
    if (i >= lbl_80385D80) {
        return -1;
    }
    lbl_802B3A70[arg0].f18 = -1;
    for (j = i; j < 0x1FF; j++) {
        v = lbl_802B8270[j + 1];
        lbl_802B8270[j] = v;
    }
    lbl_802B8270[0x1FF] = arg0;
    lbl_80385D80 = lbl_80385D80 - 1;
    return 0;
}
