#include "types.h"

typedef struct {
    u32 unk00; u32 unk04; u32 unk08; u32 unk0C;
    u32 unk10; u32 unk14; u32 unk18; u32 unk1C;
    u32 unk20; u32 unk24; u32 unk28; u32 unk2C;
    u32 unk30; u32 unk34; u32 unk38; u32 unk3C;
} T;

extern T lbl_802C9640[0x61];
extern volatile $u32 $lbl_80385AE4;
extern s32 lbl_80385F44;
extern s32 lbl_80385F48;
extern s32 lbl_80385F4C;
extern s32 lbl_80385F54;
extern s32 lbl_80385F60;
extern s32 lbl_80385F64;
extern s32 lbl_80385F68;
extern s32 lbl_80385F6C;
extern u32 lbl_80385F70;
extern s32 lbl_80385F78;

void fn_800951BC(void) {
    if (lbl_80385F68 > 0 && lbl_80385F70 != lbl_80385AE4) {
        lbl_80385F64 = 0;
        lbl_80385F60 = 0;
        lbl_80385F6C = (lbl_80385F6C != 0) ? 0 : (lbl_80385F68 >> 1);
        lbl_80385F70 = lbl_80385AE4;
    }
}

void fn_80095208(void) {
    int i;

    for (i = 0; i < 0x61; i++) {
        lbl_802C9640[i].unk00 = 0;
        lbl_802C9640[i].unk04 = 0;
        lbl_802C9640[i].unk08 = 0;
        lbl_802C9640[i].unk0C = 0;
        lbl_802C9640[i].unk10 = 0;
        lbl_802C9640[i].unk14 = 0;
        lbl_802C9640[i].unk18 = 0;
        lbl_802C9640[i].unk1C = 0;
        lbl_802C9640[i].unk20 = 0;
        lbl_802C9640[i].unk24 = 0;
        lbl_802C9640[i].unk28 = 0;
        lbl_802C9640[i].unk2C = 0;
        lbl_802C9640[i].unk30 = 0;
        lbl_802C9640[i].unk34 = 0;
        lbl_802C9640[i].unk38 = 0;
        lbl_802C9640[i].unk3C = 0;
    }
    lbl_80385F48 = 0;
    lbl_80385F4C = 0;
    lbl_80385F54 = 0;
    lbl_80385F78 = 0;
    lbl_80385F44 = 0;
}
