#include "types.h"

extern void PSMTXIdentity(void *);
extern const f32 lbl_8038B0C8;
extern u8 lbl_80336728[];

typedef struct {
    u8 pad0[0xC];
    f32 unkC;
    u8 unk10;
    u8 unk11;
    u8 unk12;
    u8 unk13;
    u8 pad14[0x5C];
    u8 unk70[0x30];
    u8 unkA0[0x7E];
    u8 unk11E;
    u8 pad11F;
} Rec;

void fn_80196888(void) {
    s32 i;
    Rec *p = (Rec *)lbl_80336728;

    for (i = 0; i < 4; i++) {
        PSMTXIdentity(p->unk70);
        PSMTXIdentity(p->unkA0);
        p->unk11E = 0xFF;
        p->unkC = lbl_8038B0C8;
        p->unk10 = 0xFF;
        p->unk11 = 0xFF;
        p->unk12 = 0xFF;
        p->unk13 = 0xFF;
        p++;
    }
}
