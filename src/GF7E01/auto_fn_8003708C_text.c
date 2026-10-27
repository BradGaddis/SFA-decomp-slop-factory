#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B25B0;
extern f32 lbl_80385AF8;
extern const f32 lbl_8038736C;

typedef struct {
    s32 unk0;
    u32 unk4;
    s32 unk8;
    s32 unkC;
    u8 unk10;
    u8 unk11;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    u8 pad18[4];
    u8 unk1C;
    u8 pad1D[3];
} Node;

u32 fn_8003708C(u32 arg0, u32 arg1) {
    Node *p;

    if (((s32) arg1 >= 0) && ((s32) arg1 < 0x10)) {
        p = (Node *) ((u8 *) &lbl_802B25B0 + (arg1 << 5));
        if (p->unk4 == arg0) {
            p->unk4 = 0;
            p->unk0 = 0;
            p->unkC = 0;
            p->unk8 = 0;
            p->unk12 = (s16) (lbl_8038736C * -lbl_80385AF8);
            p->unk16 = 0;
            p->unk14 = 0;
            p->unk10 = 6;
            p->unk11 = 6;
            p->unk1C = 0;
            return arg1;
        }
    }
    return -1U;
}
