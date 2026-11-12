#include "types.h"

typedef struct Elem {
    u8 _00[0x24];
    u8 f24[0xC];
    f32 f30;
    f32 f34;
    s16 f38;
} Elem;

typedef struct Obj {
    u8 _00[8];
    u16 f8;
    u8 _0A[0x2E];
    s16 f38;
    Elem e[1];
} Obj;

extern s32 lbl_80385F08;
extern f32 lbl_80388578;
extern f32 lbl_80388580;

void fn_80177604(void);
void fn_801775E4(void);
f32 fn_80070C78(void *, f32, f32);
f32 fn_80070B80(f32);
void fn_8001475C(void *, void *);
void fn_8016106C(s32, s32);
void fn_80016D70(s32, void *, f32);

void fn_8008E498(Obj *arg0)
{
    Elem *p;
    s32 i;
    f32 t;
    f32 v;
    u8 sp8[0x38];

    if (arg0 == (Obj *) lbl_80385F08) {
        fn_80177604();
        fn_801775E4();
    }
    v = lbl_80388578;
    p = (Elem *) ((u8 *) arg0 + 0x3C);
    for (i = 0; i < arg0->f38; i++) {
        if (p->f30 > v) {
            t = fn_80070C78(p->f24, p->f34, lbl_80388580);
            if (t >= lbl_80388578) {
                fn_8001475C(sp8, p);
                t = fn_80070B80(t);
                fn_8016106C(p->f38, 3);
                fn_80016D70(p->f38, sp8, p->f30 * t);
                fn_8016106C(p->f38, 1);
            }
        }
        p++;
    }
    if (arg0->f8 == 0) {
        fn_80177604();
        fn_801775E4();
    }
}
