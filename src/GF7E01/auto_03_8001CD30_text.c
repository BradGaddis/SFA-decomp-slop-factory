#pragma global_optimizer off
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad00[0x06];
    u8 unk06;
    u8 pad07[0x20 - 0x07];
} G2;

typedef struct {
    u8 pad000[0x88];
    u32 unk88;
    u8 pad08C[0xDC - 0x8C];
    u8 unkDC[4];
} G;

typedef struct {
    u8 pad000[0x142];
    u8 unk142;
} G3;

extern G2 lbl_802A2D0C;
extern G lbl_8029E460;
extern G3 lbl_802A2B60;
extern u32 lbl_80385C80;
extern u32 lbl_80385C84;
extern u32 lbl_80222810[];
extern u32 lbl_80222B78[];

void fn_8001CD30(void) {
    G *g = &lbl_8029E460;
    u8 *p;
    u32 zero = 0;

    g->unk88 = zero;
    lbl_80385C80 = (u32)&g->unkDC;
    switch ((int)lbl_802A2D0C.unk06) {
    case 1:
        lbl_80385C84 = (u32)lbl_80222810;
        break;
    default:
        lbl_80385C84 = (u32)lbl_80222B78;
    }

    p = (u8 *)lbl_80385C84;
    p[0x1C4] = 0;
    p[0x1C5] = 1;
    p[0x1C9] = 1;
    p[0x1CA] = 1;
    p[0x1CB] = 1;
    p[0x1CC] = 1;
}

u8 fn_8001CDA4(void) {
    int r = 0;
    u8 x = lbl_802A2B60.unk142;

    if (x == 2 || x == 8) {
        r = 1;
    }
    return r;
}
