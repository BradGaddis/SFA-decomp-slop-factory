#include "types.h"

typedef struct {
    u8 pad0[6];
    u16 flags;
    u8 pad8[0x20 - 0x08];
    void (*f20)(void);
    void (*f24)(void);
    void (*f28)(void);
    void (*f2c)(void);
    u8 pad30[0x98 - 0x30];
    u32 f98;
    u8 pad9C[0xa4 - 0x9c];
    f32 a4;
    f32 a8;
    f32 ac;
    f32 b0;
    f32 b4;
    f32 b8;
    f32 bc;
    f32 c0;
} T;

extern u8 lbl_802B2900[];
extern T *lbl_803863D8;
extern const f32 lbl_8038A150;
extern const f32 lbl_8038A154;
extern const f32 lbl_8038A158;
extern f32 lbl_803863D0;

void fn_80020288(void *, s32);
void fn_8010B99C(void);
void fn_8010B2B0(void);
void fn_8010B2BC(void);
T *fn_8003D1D4(void *, void *, s32, s32);

void fn_8010B1F8(void *arg0) {
    T *p;

    if ((p = fn_8003D1D4(lbl_802B2900, arg0, -1, 0xD0)) != NULL) {
        fn_80020288(p, 0);
        p->f20 = fn_8010B99C;
        p->f2c = fn_8010B2BC;
        p->f28 = fn_8010B2B0;
        p->flags |= 1;
        lbl_803863D8 = p;
        p->a4 = lbl_8038A150;
        p->a8 = lbl_8038A154;
        p->ac = lbl_803863D0;
        p->b0 = lbl_8038A150;
        p->b4 = lbl_8038A158;
        p->b8 = lbl_8038A158;
        p->bc = lbl_8038A158;
        p->c0 = lbl_8038A158;
        p->f98 = 0;
    }
}
