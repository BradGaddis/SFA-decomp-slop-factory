#include "types.h"

typedef struct Ctx {
    u8 pad0[0x90];
    u32 unk90;
    u8 unk94;
    u8 unk95;
    u8 pad1[0xA8 - 0x96];
    u32 cnt[4];
    u8 pad2[0x128 - 0xB8];
    s16 unk128[4];
    u8 pad3[0x138 - 0x130];
    f32 unk138[4];
    u8 pad4[0x188 - 0x148];
    u8 unk188[0x10];
} Ctx;

extern Ctx *lbl_80386350;
extern u8 lbl_802A2B60[];
extern u8 lbl_802A2E54[];
extern const f32 lbl_80389EF4;
extern u8 fn_8001E398[];

void fn_80104778(u32 arg) {
    if (lbl_80386350 == 0) {
        return;
    }
    if (arg >= 4) {
        return;
    }
    if (lbl_80386350->unk128[arg] != 0) {
        return;
    }
    lbl_80386350->unk128[arg] = 1;
    lbl_80386350->unk138[arg] = lbl_80389EF4;
}

void fn_801047C0(u32 arg) {
    if (lbl_80386350 == 0) {
        return;
    }
    lbl_80386350->unk90 = arg;
}

void fn_801047D4(u32 arg) {
    u32 j;

    if (lbl_80386350 == 0) {
        return;
    }
    lbl_80386350->cnt[arg]++;
    if ((u32) fn_8001E398 == 0) {
        return;
    }
    for (j = 0; j < 4; j++) {
        if ((*(u8 *) (lbl_802A2B60 + 0x152) & (1 << j)) != 0 && j != arg
            && *(u8 *) (lbl_802A2E54 + arg + 0x14) == *(u8 *) (lbl_802A2E54 + j + 0x14)) {
            lbl_80386350->cnt[j]++;
        }
    }
}

void fn_801048C0(u8 arg) {
    if (lbl_80386350 == 0) {
        return;
    }
    lbl_80386350->unk95 = arg;
}

void fn_801048D4(u8 arg) {
    if (lbl_80386350 == 0) {
        return;
    }
    lbl_80386350->unk94 = arg;
}

void fn_801048E8(u32 arg0, u8 arg1) {
    if (lbl_80386350 == 0) {
        return;
    }
    lbl_80386350->unk188[arg0] = arg1;
}

void fn_80104900(void) {
}
