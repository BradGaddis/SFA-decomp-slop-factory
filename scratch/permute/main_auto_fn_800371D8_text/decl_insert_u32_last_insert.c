#include "types.h"

extern "C" u32 fn_8001DB04(u32);
extern "C" const f32 lbl_80385AF8;
extern "C" const f32 lbl_8038736C;

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
    u8  unk10;
    u8  unk11;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    u8  pad18[4];
    u8  unk1C;
    u8  pad1D[3];
    u32 b0;
} Slot;

extern "C" Slot lbl_802B25B0[16];

extern "C" s32 fn_800371D8(u32 *arg0, u32 arg1, u32 arg2) {
    s32 i;

    u32 p = fn_8001DB04((u8)arg2);
    if (p == 0) {
        return -1;
    }
    if ((u8)arg1 >= 4) {
        i = -1;
        goto out;
    }
    if ((u8)arg2 >= 4) {
        i = -1;
        goto out;
    }
    Slot *s;
    for (s = lbl_802B25B0, i = 0; i < 16; i++, s++) {
        if (s->unk0 == 0) {
            s->unk0 = p;
            s->unk8 = *(u32 *)p;
            s->unk4 = (u32)arg0;
            s->unkC = *(u32 *)arg0;
            s->unk12 = (s16)(lbl_8038736C * -lbl_80385AF8);
            s->unk16 = 0;
            s->unk14 = 0;
            s->unk10 = (u8)arg2;
            s->unk11 = (u8)arg1;
            s->unk1C = 0;
            goto out;
        }
    }
    i = -1;
out:
    return i;
}
