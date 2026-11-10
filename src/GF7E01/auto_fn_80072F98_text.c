#include "types.h"

typedef struct {
    u8 pad0[6];
    u16 unk6;
    u8 pad8[0xE - 8];
    s16 unkE;
    u8 pad10[0x1C - 0x10];
    const char *unk1C;
    u8 pad20[0x24 - 0x20];
    void (*unk24)(s32);
    void (*unk28)(void);
    void (*unk2C)(void *);
    u8 pad30[0x38 - 0x30];
    s16 unk38;
    s16 unk3A;
    u8 pad3C[0x23C - 0x3C];
    s8 unk23C;
} Obj;

extern u8 lbl_802B2900[];
extern u8 lbl_8020B2A0[];
extern void *lbl_803853A0[2];

extern void fn_8003CE84(void *, void *);
extern void fn_8003CFD0(void *, void *);
extern Obj *fn_8003D1D4(void *, s32, s32, s32);
extern void fn_8007323C(s32);
extern void fn_8007211C(s32);
extern void fn_80072060(void *);
extern void fn_80072A0C(void);

void fn_80072F98(s32 arg0, s16 arg1) {
    Obj *h;

    if (lbl_803853A0[1] != NULL) {
        fn_8003CE84(lbl_802B2900, lbl_803853A0[1]);
        fn_8003CFD0(lbl_802B2900, lbl_803853A0[1]);
    }
    h = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);
    if (h != NULL) {
        h->unkE = 0x24C;
        h->unk1C = (const char *) lbl_8020B2A0;
        h->unk38 = arg1;
        h->unk3A = 1;
        h->unk24 = fn_8007211C;
        h->unk2C = fn_80072060;
        h->unk6 |= 1;
        h->unk28 = fn_80072A0C;
        h->unk23C = 1;
        lbl_803853A0[1] = h;
        fn_8007323C(1);
    }
}
