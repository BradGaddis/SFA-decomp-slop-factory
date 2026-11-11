#include "types.h"

typedef struct {
    u8 pad0[0x24];
    s16 state;
    u8 pad1[0x68 - 0x26];
    s32 id;
    u8 pad2[0x74 - 0x6C];
} Ent;

extern Ent lbl_802C07B0[];
extern u32 lbl_80385F2C;
extern const f32 lbl_803885E8;
extern const f32 lbl_80388600;
extern const f32 lbl_80388604;

extern void fn_8018A940(Ent *);
extern void fn_8018AFFC(s32, Ent *);

u32 fn_80091020(s32 arg0, f32 farg0) {
    Ent *p;
    s32 i;

    i = 0;
    p = lbl_802C07B0;
    while (i != 0x80) {
        if (p->id == arg0) {
            goto found;
        }
        p++;
        i++;
    }
    i = -1;
found:
    if (lbl_80385F2C == 0U || i < 0 || i >= 0x80) {
        return -1U;
    }
    p = &lbl_802C07B0[i];
    switch (p->state) {
    case 0:
    case 1:
    default:
        p->state = 0;
        break;
    case 2:
        if (farg0 <= lbl_803885E8) {
            fn_8018A940(p);
            p->state = 0;
        } else {
            fn_8018AFFC((s32) ((lbl_80388600 * farg0) / lbl_80388604), p);
            p->state = 3;
        }
        break;
    case 3:
        break;
    }
    return -1U;
}
