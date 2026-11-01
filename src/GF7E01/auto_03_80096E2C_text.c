typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

typedef struct {
    u8 pad00[0x26];
    u16 unk26;
    u8 pad28[0x2C - 0x28];
} Elem;

extern Elem lbl_802CEC80[64];
extern u16 lbl_80385F94;

typedef struct {
    u8 pad000[0x14E];
    u16 unk14E;
} Ctx;

extern Ctx *lbl_80385F8C;

typedef struct {
    u32 unk00;
    u32 unk04;
    u32 unk08;
    u32 unk0C;
} Quad;

extern Quad lbl_802344D0;

void fn_80096E2C(void) {
    s32 i;

    for (i = 0; i < 64; i++) {
        lbl_802CEC80[i].unk26 = 0;
    }
}

void fn_80096ECC(void) {
    if (lbl_80385F8C == 0) {
        return;
    }
    lbl_80385F8C->unk14E = 5;
}

void fn_80096EE4(void) {
    lbl_802344D0.unk00 = 0;
    lbl_80385F94 = 0;
    lbl_802344D0.unk04 = 0;
    lbl_802344D0.unk08 = 0;
    lbl_802344D0.unk0C = 0;
}
