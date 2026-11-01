#include "types.h"

typedef struct {
    u32 w[8];
    u16 h;
    u8 b1;
    u8 b2;
    u8 b3;
} Rec;

extern Rec lbl_802BF8B8;
extern Rec lbl_802BF8E0;
extern s8 lbl_80385EB0;
extern u8 lbl_80385EB1;

void fn_80078AC0(void) {
    if (lbl_80385EB0) {
        Rec* d = &lbl_802BF8B8;
        Rec* s = &lbl_802BF8E0;
        int i;

        for (i = 0; i < 8; i++) d->w[i] = s->w[i];
        d->h = s->h;
        d->b1 = s->b1;
        d->b2 = s->b2;
        d->b3 = s->b3;
        lbl_80385EB1 = 1;
    }
}
