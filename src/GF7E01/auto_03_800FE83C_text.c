#include "types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u8 pad0[8];
    u32 a;
    u32 b;
    u8 c;
    u8 pad1[3];
    u32 d;
} Ent;

extern s16 lbl_80386318;
extern s16 lbl_8038631A;
extern u8 lbl_802A2B60[];
extern u8 lbl_802D80D0[];
extern u32 lbl_8025B960[];

s16 fn_800FE83C(s32 arg0, s32 arg1, f32 f1, f32 f2, f32 f3) {
    Ent *p;

    if (lbl_8038631A != 0) {
        lbl_80386318 = 0;
        lbl_8038631A = 0;
    }
    if (arg1 < 7 || arg1 > 10) {
        if (lbl_80386318 >= 0x7C) {
            return -1;
        }
    } else if (lbl_80386318 >= 0x80) {
        return -1;
    }
    if (lbl_802A2B60[0x13D] == 0) {
        switch (arg1) {
        case 8:
            arg1 = 0xC;
            break;
        case 9:
            arg1 = 0xE;
            break;
        case 10:
            arg1 = 0xD;
            break;
        }
    }
    p = (Ent *) (lbl_802D80D0 + lbl_80386318 * 0x28);
    p->x = f1;
    p->y = f2;
    p->z = f3;
    p->a = arg0;
    p->b = arg1;
    if (arg1 >= 7 && arg1 <= 10) {
        p->c = lbl_802A2B60[arg1 * 0x48 - 0x1E2];
    }
    p->d = lbl_8025B960[arg1];
    return lbl_80386318++;
}
