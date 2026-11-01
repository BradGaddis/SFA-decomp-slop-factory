#include "types.h"

typedef struct {
    u8 pad0[0x100];
    f32 f_100[0x11];
    u8 pad1[1];
    s8 f_145;
} Obj;

extern const f32 lbl_8038A314;
extern const f32 lbl_8038A318;

void fn_8015D214(void *);
f32 fn_80070990(s32, void *, f32);
void fn_8016106C(s32, s32);
void fn_801621B0(s32, f32);

void fn_80110010(Obj *o) {
    f32 v;

    fn_8015D214(&o->f_100[0]);
    v = fn_80070990(0x1CC, &o->f_100[0], lbl_8038A314);
    if (v > lbl_8038A318) {
        if (o->f_145 != 0) {
            fn_8016106C(0x1CC, 3);
            fn_801621B0(0x1CC, v);
        } else {
            fn_8016106C(0x1CD, 3);
            fn_801621B0(0x1CD, v);
        }
    }
}
