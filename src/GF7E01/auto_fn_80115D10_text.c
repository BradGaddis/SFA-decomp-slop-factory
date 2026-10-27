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

void fn_80176FD8(f32 *, f32 *, f32 *, f32 *, u32, u32);
void fn_80115DDC(f32, f32, f32, f32, u32);

__declspec(section ".data") extern Ent lbl_802A2B60[];
extern s32 lbl_80385B14;

void fn_80115D10(u32 arg0, u32 arg1, u32 arg2) {
    f32 a;
    f32 b;
    f32 c;
    f32 d;
    Ent *e;
    Sub *t;
    s32 k;

    if (lbl_80385B14 < 4) {
        e = &lbl_802A2B60[lbl_80385B14];
        t = &e->s;
        if (t->f8 <= 0) {
            k = *(s32 *) (arg0 + 0x34);
            if (k <= 2) {
                if (k == 0 || k == 2) {
                    if (t->fC != 0) {
                        t->fC = 0;
                    }
                    if (*(s32 *) (arg0 + 0x34) == 2) {
                        goto out;
                    }
                }
                if (t->f4 > 0) {
                    fn_80176FD8(&a, &b, &c, &d, 0, 0);
                    fn_80115DDC(a, b, c, d, t->f0);
                }
            }
        }
    }
out:
    ;
}
