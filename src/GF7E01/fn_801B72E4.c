#include "types.h"

typedef struct {
    u8 pad00[0x0C];
    void *f0C;
    u8 pad10[0x24];
    void *f34;
    u8 pad38[0x20];
    void *f58;
    void *f5C;
    u8 pad60[0x1C];
    void *f7C;
    void *f80;
    void *f84;
    void *f88;
    u8 pad8C[0x18];
    void *fA4;
    void *fA8;
    void *fAC;
    void *fB0;
    u8 padB4[0x1C];
    void *fD0;
    void *fD4;
    u8 padD8[0x18];
} Table;

extern Table lbl_8036A5A8;
extern void memset(void *, s32, u32);
extern void fn_801BBB80();
extern void fn_801BC1FC();
extern void fn_801BCB34();
extern void fn_801BCC0C();
extern void fn_801BCCC0();
extern void fn_801BCEF0();

void fn_801B72E4(void) {
    u8 *p;
    void **a;
    void **b;
    void **c;
    void **d;
    void **e;

    p = (u8 *) &lbl_8036A5A8;
    memset(p + 0xC8, 0, 0x28);
    memset(p + 0x78, 0, 0x50);
    memset(p + 0x50, 0, 0x28);
    memset(p + 0x28, 0, 0x28);
    memset(p, 0, 0x28);

    a = (void **) (p + 0xC8);
    b = (void **) (p + 0x78);
    c = (void **) (p + 0x50);
    d = (void **) (p + 0x28);
    e = (void **) p;

    a[2] = fn_801BC1FC;
    a[3] = fn_801BBB80;
    b[1] = fn_801BCEF0;
    b[2] = fn_801BCEF0;
    b[3] = fn_801BCEF0;
    b[4] = fn_801BCEF0;
    b[11] = fn_801BCEF0;
    b[12] = fn_801BCEF0;
    b[13] = fn_801BCEF0;
    b[14] = fn_801BCEF0;
    c[2] = fn_801BCCC0;
    c[3] = fn_801BCCC0;
    d[3] = fn_801BCC0C;
    e[3] = fn_801BCB34;
}
