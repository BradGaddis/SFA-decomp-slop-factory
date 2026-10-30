#include "types.h"

typedef struct {
    s8 flag0;
    s8 flag1;
    s8 active;
    u8 pad;
    f32 value;
    u32 handle;
} Entry;

extern Entry lbl_802DD4C0[4];
extern u8 lbl_802A2B60[];
extern u32 lbl_80260438[];
extern const f32 lbl_8038A8EC;

void fn_8012632C(s32 idx, s32 a) {
    s32 h;
    s32 m;

    if (lbl_802DD4C0[idx].active == 0) {
        return;
    }
    if (lbl_802A2B60[0x13D] == 0 && idx != 0) {
        return;
    }
    m = a & 3;
    h = lbl_80260438[m];
    if (lbl_802DD4C0[idx].active == 0) {
        return;
    }
    if (lbl_802DD4C0[idx].flag0 != 0 && lbl_802DD4C0[idx].flag1 >= m) {
        return;
    }
    lbl_802DD4C0[idx].flag0 = 1;
    lbl_802DD4C0[idx].flag1 = m;
    lbl_802DD4C0[idx].value = lbl_8038A8EC;
    lbl_802DD4C0[idx].handle = h;
}

void fn_801263D0(u32 idx, s32 v) {
    lbl_802DD4C0[idx & 3].active = (v == 1);
}

void fn_801263F8(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        lbl_802DD4C0[i].flag0 = 0;
        lbl_802DD4C0[i].flag1 = 0;
        lbl_802DD4C0[i].active = 0;
        lbl_802DD4C0[i].value = lbl_8038A8EC;
        lbl_802DD4C0[i].handle = 0;
    }
}
