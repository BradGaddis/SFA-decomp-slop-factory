#include "types.h"

typedef struct {
    void* unk00;
    u8 pad04[0x20];
    u8 unk24;
    u8 unk25;
    u8 unk26;
} G;

extern G lbl_802D1CA0;

extern u8 lbl_802A2D0C[];

void* fn_800A8D4C(void) {
    return lbl_802D1CA0.unk00;
}

void fn_800A8D5C(void* p) {
    lbl_802D1CA0.unk00 = p;
}

void fn_800A8D68(u8* a, u8* b) {
    G* g = &lbl_802D1CA0;
    if (a != NULL) {
        *a = g->unk26;
    }
    if (b != NULL) {
        *b = g->unk25;
    }
}

void fn_800A8D94(u8 a, u8 b) {
    lbl_802D1CA0.unk26 = a;
    lbl_802D1CA0.unk25 = b;
}
void fn_800A8DA8(s8 v) {
    G* g = &lbl_802D1CA0;
    s8 x;
    if (v != 0) {
        g->unk24 = v;
        return;
    }
    x = *(s8*)(lbl_802A2D0C + 6);
    switch (x) {
    case 1:
        g->unk24 = 0x24;
        break;
    default:
        g->unk24 = 0x18;
        break;
    }
}

void fn_800A8DF0(f32 a, f32 b) {
    *(f32*)((u8*)&lbl_802D1CA0 + 0x18) = a;
    *(f32*)((u8*)&lbl_802D1CA0 + 0x1C) = b;
}
