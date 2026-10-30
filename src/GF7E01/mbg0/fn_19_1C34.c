#include "types.h"

typedef struct {
    u8 pad0[0x1C];
    u8 unk1C;
} Arg1;

typedef struct {
    u8 pad0[0x1298];
    u32 unk1298;
    u32 unk129C;
    u8 pad12A0[0x29];
    u8 unk12C9;
    u8 pad12CA[0x124];
    u8 unk13EE;
    u8 unk13EF;
    u8 pad13F0[8];
    u32 unk13F8;
} Obj;

extern s32 fn_19_9340(u32);
extern void fn_19_94C0(u32);
extern void fn_19_94E0(u32);
extern void lbl_19_text_1DEC(void *, void *);
extern void fn_8012D470(void);

void fn_19_1C34(Arg1 *a, Obj *p, u32 flags) {
    u32 f31 = flags & 0x1000;
    u32 f30 = flags & 0x400;
    s32 v;

    p->unk13F8 = flags;
    while (1) {
        if (f31 == 0) {
            v = fn_19_9340(0x4015);
            p->unk13EE = (p->unk13EE & 0xC0) | v;
            if (a->unk1C != 1) {
                p->unk13EF = 0xC0;
                p->unk13EE &= 0xC0;
            } else {
                p->unk13EF = 0xFF;
            }
            fn_19_94C0(p->unk1298 + 0xC000);
            fn_19_94E0(p->unk129C + 0xE000);
        }
        lbl_19_text_1DEC(a, p);
        if (f30 != 0) {
            break;
        }
        if ((p->unk12C9 & 0x2) != 0) {
            break;
        }
    }
    fn_8012D470();
}
