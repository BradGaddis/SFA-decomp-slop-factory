#include "types.h"

extern u32 lbl_80385AFC;

typedef struct S942C {
    u8 pad_10[0x10];
    u8 *f_10;
    u8 pad_14[0x94 - 0x14];
    s32 f_94;
    u8 pad_98[0xE8 - 0x98];
    f32 f_E8;
    u8 pad_EC[0x100 - 0xEC];
    u8 *f_100;
    u8 pad_104[0x10C - 0x104];
    u32 f_10C;
} S942C;
void fn_17_942C(S942C *p) {
    p->f_E8 = ((S942C *)p->f_10)->f_E8;
    if (*(p->f_100 + p->f_10C + 0x196) != 0) {
        p->f_94 -= (s32)(lbl_80385AFC << 11) >> 8;
        p->f_94 = p->f_94 < 0 ? 0 : p->f_94;
    } else {
        p->f_94 += (s32)(lbl_80385AFC << 11) >> 8;
        p->f_94 = p->f_94 > 0x4000 ? 0x4000 : p->f_94;
    }
}
