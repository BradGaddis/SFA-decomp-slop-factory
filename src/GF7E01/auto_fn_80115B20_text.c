#include "types.h"

typedef struct {
    u32 f0;
    s16 f4;
    s16 f6;
    s32 f8;
    u32 fC;
} Sub;

typedef struct {
    u8 pad0[0x34];
    Sub s;
    u8 pad1[4];
} Ent;

__declspec(section ".data") extern Ent lbl_802A2B60[];
extern f32 lbl_80385720;
extern s32 lbl_80385724;
extern f32 lbl_80385B08;
extern u32 lbl_80386430;

void fn_80115B20(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    Ent *e;
    Sub *t;

    e = &lbl_802A2B60[arg0 & 3];
    t = &e->s;
    if ((s32) arg0 < 4 && (lbl_80386430 == 0 || t->f4 <= 0)) {
        t->f0 = arg1;
        t->f4 = (s16) (lbl_80385720 / lbl_80385B08);
        t->f6 = (s16) ((u8) arg1 / (u32) t->f4);
        t->f8 = lbl_80385724;
        if (t->f6 <= 0) {
            t->f6 = 1;
        }
        t->fC = 1;
    }
}
