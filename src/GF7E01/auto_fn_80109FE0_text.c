#include "types.h"

typedef struct {
    u8 pad0[0x6];
    u16 flags;
    u8 pad8[0x18];
    void (*f20)(void);
    u8 pad24[0x4];
    void (*f28)(void);
    void (*f2c)(void);
    u8 pad30[0x60];
    u32 f90;
} T;

typedef struct {
    u8 pad0[0x30];
    u32 f30;
    u8 pad34[0xc];
} E;

extern u8 lbl_802B2900[];
extern T *lbl_803863B8;
extern E lbl_802DCA10[];
extern const f32 lbl_8038A098;
extern const f32 lbl_8038A09C;
extern const f32 lbl_8038A0A0;

void fn_80020288(void *, s32);
void fn_8010A37C(void);
void fn_8010A0BC(void);
void fn_8010A0B0(void);
void fn_800FADE0(void *, s32, u32, f32, f32, f32, f32, f32);
T *fn_8003D1D4(void *, void *, s32, s32);

void fn_80109FE0(void *arg0) {
    T *p;

    if ((p = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400)) != NULL) {
        fn_80020288(p, 0);
        p->f20 = fn_8010A37C;
        p->f2c = fn_8010A0BC;
        p->f28 = fn_8010A0B0;
        p->flags |= 1;
        lbl_803863B8 = p;
        fn_800FADE0((u8 *)p + 0x40, 2, 0x10002D58, lbl_8038A098, lbl_8038A098,
                    lbl_8038A098, lbl_8038A09C, lbl_8038A0A0);
        lbl_802DCA10[0].f30 = 0;
        lbl_802DCA10[1].f30 = 0;
        lbl_802DCA10[2].f30 = 0;
        lbl_802DCA10[3].f30 = 0;
        lbl_803863B8->f90 = 1;
    }
}
