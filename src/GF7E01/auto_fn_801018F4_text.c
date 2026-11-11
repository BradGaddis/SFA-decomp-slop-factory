#include "types.h"

typedef struct {
    u8 pad0[0x15C];
    s32 f15c;
} Base;

typedef struct {
    u8 pad0[0x18];
    s32 type;
    u8 pad1[0x24 - 0x1C];
    s32 val;
} Ent;

__declspec(section ".data") extern Ent lbl_802D80D0[];
extern s32 lbl_80385B04;
extern s16 lbl_8038631A;
extern Base *lbl_80386328;
extern const f32 lbl_80389D40;

void fn_801018F4(void) {
    Ent *p;
    Base *b;
    Base *c;
    s32 n;
    s32 t;

    lbl_8038631A = 1;
    p = lbl_802D80D0;
    b = lbl_80386328;
    b->f15c = b->f15c - (s32) (lbl_80389D40 * (f32) lbl_80385B04);
    c = lbl_80386328;
    for (n = 0x20; n != 0; n--) {
        t = p->type;
        if (t == 6 || t == 4 || t == 5) {
            p->val = c->f15c;
        }
        p++;
        t = p->type;
        if (t == 6 || t == 4 || t == 5) {
            p->val = c->f15c;
        }
        p++;
        t = p->type;
        if (t == 6 || t == 4 || t == 5) {
            p->val = c->f15c;
        }
        p++;
        t = p->type;
        if (t == 6 || t == 4 || t == 5) {
            p->val = c->f15c;
        }
        p++;
    }
}
