#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B25B0;
extern f32 lbl_80385AF8;
extern const f32 lbl_8038736C;

typedef struct {
    u32 unk0;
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

u32 fn_8003711C(u32 arg0, u8 arg1, u32 arg2, u8 arg3) {
    Node *p;
    s32 i;
    f32 temp;

    if (arg1 >= 4) {
        return -1U;
    }
    if (arg3 >= 4) {
        return -1U;
    }
    p = (Node *) &lbl_802B25B0;
    temp = lbl_8038736C * -lbl_80385AF8;
    for (i = 0; i < 0x10; i++, p++) {
        if (p->unk0 == 0) {
            p->unk0 = arg2;
            p->unk8 = *(s32 *) arg2;
            p->unk4 = arg0;
            p->unkC = *(s32 *) arg0;
            p->unk12 = (s16) temp;
            p->unk16 = 0;
            p->unk14 = 0;
            p->unk10 = arg3;
            p->unk11 = arg1;
            p->unk1C = 0;
            return i;
        }
    }
    return -1U;
}
