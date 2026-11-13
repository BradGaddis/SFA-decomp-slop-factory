#include "types.h"

extern u8 lbl_80296F80[];
extern void (*lbl_80386B8C)(void *, s32, s32);
extern s32 lbl_80386B90;

typedef struct {
    s32 f00;
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 f08;
    u8 f09;
    u8 f0A;
    u8 f0B;
    u8 f0C;
    u8 pad[0x13];
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
} Card;

extern s32 CARDProbeEx(u32, s32 *, s32 *);

void fn_80197AB4(Card *card)
{
    s32 r = CARDProbeEx(card->f00, &card->f20, &card->f24);
    s32 t;

    switch (r) {
    case -1:
        break;
    case -2:
        if ((s8) card->f04 == 0) {
            card->f04 = 1;
            card->f06 = 1;
            card->f08 = 0;
            card->f07 = 0;
            card->f09 = 1;
            card->f05 = 0;
        }
        break;
    case 0:
        if ((s8) card->f04 == 0) {
            card->f04 = 1;
        }
        break;
    case -3:
        if (card->f04 == 1) {
            card->f0A = 0;
            card->f0C = 0;
            card->f04 = 0;
            card->f06 = 1;
            card->f08 = 0;
            card->f07 = 0;
            card->f09 = 0;
            card->f05 = 0;
            card->f0B = 1;
            card->f20 = 0;
            card->f24 = 0;
            card->f28 = 0;
            card->f2C = 0;
            if (lbl_80386B8C != NULL) {
                t = card->f00 * 8;
                lbl_80386B8C(&lbl_80296F80[t], lbl_80386B90, t);
            }
        }
        break;
    }
}
