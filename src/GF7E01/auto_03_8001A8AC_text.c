#include "types.h"

extern s32 lbl_80385C40;
extern s32 lbl_80385C44;
extern s32 lbl_80385C48;
extern s32 lbl_80385C4C;
extern s32 lbl_80385C50;
extern s32 lbl_80385C54;
extern s32 lbl_80385C58;
extern s32 lbl_80385C5C;
extern const M2C_UNK lbl_80386DB0;

typedef struct {
    s32 f00;
    void *f04;
    s32 f08;
    s32 f0C;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
    s32 f30;
    s32 f34;
    s16 f38;
    s16 f3A;
    s16 f3C;
    s16 f3E;
    s32 f40;
} T;

extern T lbl_8029C640[0x60];

void fn_8001A8AC(void) {
    s32 i;

    lbl_80385C40 = 0;
    lbl_80385C44 = 0;
    lbl_80385C48 = 0;
    lbl_80385C4C = 0;
    for (i = 0; i < 0x60; i++) {
        lbl_8029C640[i].f00 = 0;
        lbl_8029C640[i].f08 = 0;
        lbl_8029C640[i].f10 = -1;
        lbl_8029C640[i].f14 = 0;
        lbl_8029C640[i].f18 = 0;
        lbl_8029C640[i].f28 = 0;
        lbl_8029C640[i].f2C = 0;
        lbl_8029C640[i].f20 = 0;
        lbl_8029C640[i].f24 = 0;
        lbl_8029C640[i].f1C = 0;
        lbl_8029C640[i].f34 = 0;
        lbl_8029C640[i].f38 = 0;
        lbl_8029C640[i].f3A = 0;
        lbl_8029C640[i].f3C = 0;
        lbl_8029C640[i].f30 = 0;
        lbl_8029C640[i].f40 = 0;
        lbl_8029C640[i].f04 = (void *) &lbl_80386DB0;
    }
    lbl_80385C54 = 0;
    lbl_80385C58 = 0;
    lbl_80385C5C = 0;
    lbl_80385C50 = 0;
}
