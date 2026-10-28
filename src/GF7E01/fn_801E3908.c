#include "types.h"

extern s32 fn_801D6A34(u32 *, u32 *);
extern void fn_801E3E14(s32);
extern void fn_801E0538(void *, ...);
__declspec(section ".data") extern u8 lbl_8021B620;
typedef struct S S;
struct S { u8 pad[0x40]; u32 *f40; u8 pad44[0x1D0-0x44]; u32 f1D0; u32 f1D4; u32 f1D8; u32 f1DC; u32 f1E0; u32 f1E4; u32 f1E8; u32 f1EC; u32 f1F0; u32 f1F4; u32 f1F8; u32 f1FC; };
void fn_801E3908(S *s) {
    u32 buf[6];
    u32 v;
    u32 *p;

    v = s->f1D0;
    p = s->f40;
    if (v == 0) return;
    if (v == s->f1F4) {
        buf[0] = 1;
        buf[1] = v;
        buf[2] = s->f1F8;
        buf[3] = s->f1FC;
        buf[4] = 0;
        buf[5] = 0;
    } else if (v == s->f1D4) {
        buf[0] = 0;
        buf[1] = v;
        buf[2] = s->f1D8;
        buf[3] = s->f1DC;
        buf[4] = s->f1E0;
        buf[5] = 0;
    } else {
        buf[0] = s->f1E4;
        buf[1] = v;
        buf[2] = s->f1E8;
        buf[3] = s->f1EC;
        buf[4] = s->f1F0;
        buf[5] = 0;
    }
    if (fn_801D6A34(p, buf) != 0) {
        fn_801E3E14(-0x138);
        fn_801E0538(&lbl_8021B620);
    }
}
