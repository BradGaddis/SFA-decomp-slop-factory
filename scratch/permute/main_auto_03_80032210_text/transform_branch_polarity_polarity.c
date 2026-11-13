#include "types.h"

typedef struct {
    u8 pad00[0xDE - 0x00];
    s16 de;
    s16 e0;
    u8 padE2[0xE6 - 0xE2];
    u8 e6;
    u8 padE7[0xEA - 0xE7];
    u16 ea;
    u16 ec;
} Self;

extern u8 lbl_802A2B60[];
typedef struct {
    u8 a00;
    u8 pad01[0x200];
} D20;

extern D20 lbl_802A2D20;
extern u8 lbl_80385C90;
extern s16 lbl_80225920[];
extern s16 lbl_80225938[];

void fn_80032210(Self *self, s32 kind) {
    s32 idx;
    s32 add;

    idx = 1;
    if (!(lbl_802A2B60[0x13D] != 1)) {
        return 0;
    }
        idx = lbl_80385C90;
        }
        switch (kind) {
        case 0x14:
        add = lbl_80225938[idx * 3];
        break;
        case 0x15:
        add = lbl_80225938[idx * 3 + 1];
        break;
        case 0x16:
        add = lbl_80225938[idx * 3 + 2];
        break;
        default:
        add = 0;
        break;
        }
        self->ea = self->ea + add;
        if (self->ea > self->ec) {
        self->ea = self->ec;
        }
        }
        s32 fn_800322BC(s32 kind) {
        s32 idx;
        idx = 1;
        if (lbl_802A2B60[0x13D] != 1) {
        idx = lbl_80385C90;
        }
        switch (kind) {
        case 0x14:
        return lbl_80225938[idx * 3];
        case 0x15:
        return lbl_80225938[idx * 3 + 1];
        case 0x16:
        return lbl_80225938[idx * 3 + 2];
}

void fn_80032348(Self *self, s32 kind) {
    s32 idx;

    idx = 1;
    if (lbl_802A2B60[0x13D] != 1) {
        idx = lbl_80385C90;
    }
    switch (kind) {
    case 0xE:
        self->de = self->de + lbl_80225920[idx * 3];
        break;
    case 0xF:
        self->de = self->de + lbl_80225920[idx * 3 + 1];
        break;
    case 0x10:
        self->de = self->de + lbl_80225920[idx * 3 + 2];
        break;
    }
    if (self->de > self->e0) {
        self->de = self->e0;
    }
}

s32 fn_80032404(Self *self) {
    s32 value;
    u8 current;

    if ((u32) self->e6 != 0) {
        return 0;
    }
    current = lbl_802A2D20.a00;
    value = 0x63;
    if (current < 0x63) {
        value = current + 1;
    }
    lbl_802A2D20.a00 = value;
    lbl_802A2B60[0x15] = value;
    return (s8) (u8) value;
}

s32 fn_80032460(Self *self, s32 value) {
    s32 mode;

    if (lbl_802A2B60[0x13D] != 1) {
        mode = lbl_80385C90;
        if (mode < 4 && mode >= 2) {
            value = value / 2;
        }
    }
    self->e0 = value;
    (*self).de = value;
    return (s16) value;
}

s32 fn_800324AC(Self *self, s32 value) {
    s32 mode;

    if (lbl_802A2B60[0x13D] != 1) {
        mode = lbl_80385C90;
        if (mode < 4 && mode >= 2) {
            value = value / 2;
        }
    }
    self->ec = value;
    self->ea = value;
    return (u16) value;
}
