#include "types.h"

typedef struct {
    u8 pad0[0x18];
    u8 f18[0xC];
    s16 f24;
    s16 f26;
    u8 pad2[4];
} Ent;

typedef struct {
    u8 pad0[0x24];
    f32 f24;
    f32 f28;
} TabEnt;

extern u8 lbl_80230038[];
extern Ent lbl_802CEC80[];
extern const f32 lbl_803886DC;
extern const f32 lbl_803886E0;
extern f32 fn_80070B80(void);
extern void fn_80070C78(Ent *, void *, f32, f32);
extern void fn_80016DE4(s32, Ent *, void *, s32, f32);

extern "C" void fn_80096390(void) {
    s32 i;
    s32 idx;
    Ent *p;
    f32 f;
    s32 cnt;

    p = lbl_802CEC80;
    for (i = 0; i < 0x40; i++) {
        if (p->f26 > 0) {
            TabEnt *t = (TabEnt *) (lbl_80230038 + p->f24 * 0x34);
            idx = *(s16 *) ((u8 *) t + (i & 3) * 2);
            fn_80070C78(p, t, t->f24, t->f28);
            f = fn_80070B80();
            if (f > lbl_803886DC) {
                cnt = p->f26;
                if (cnt < 0x1E0) {
                    f = f * ((f32) cnt / lbl_803886E0);
                }
                fn_80016DE4(idx, p, p->f18, 0, f);
            }
        }
        p++;
    }
}
