#include "types.h"

typedef struct Buf {
    void *p;
    s32 n;
} Buf;

extern void fn_8019F80C();
extern void *fn_801AA304(void *p, s32 n, s32 m);
extern void *fn_801A94D4(void *p, s32 n);
extern void *fn_8019F1A4(s32 a, void *b, void *c);
extern void fn_8019EFEC(void *a, s32 b, s32 c, s32 d);
extern void fn_8019F014(void *a);
extern void fn_8019ED74();
extern void fn_8019F008(void *a);
extern void fn_8019F118(void *a);
extern void fn_8019F7C8();
extern void *memcpy(void *d, const void *s, u32 n);

extern u8 lbl_8034D630[];
extern u8 lbl_8034D670[];

void fn_8019EB9C(u8 *arg0, s32 arg1, s32 arg2, s32 arg3) {
u32 a[2];
    Buf b1;
    Buf b0;
    void *r31;
    void *o0;
    void *r29;

    fn_8019F80C();
    r31 = fn_801AA304(lbl_8034D670, 0x400, 0);
    a[0] = (u32)fn_801A94D4(lbl_8034D630, 0x20);
    a[1] = (u32)fn_801A94D4(lbl_8034D630 + 0x20, 0x20);
    o0 = *(void **)(arg0 + 0x14);
    r29 = fn_8019F1A4(2, (void *)&a[0], r31);
    fn_8019EFEC(r29, arg1, arg2, arg3);
    fn_8019F014(r29);
    fn_8019ED74();
    (*(void (**)(void *, s32, s32, Buf *))(*(u32 *)r31 + 0x18))(r31, 1, 0x400, &b1);
    if (b1.n == 0) {
loop_1:
        goto loop_1;
    }
    (*(void (**)(void *, s32, s32, Buf *))(*(u32 *)o0 + 0x18))(o0, 0, b1.n, &b0);
    if (b0.n < b1.n) {
loop_3:
        goto loop_3;
    }
    memcpy(b0.p, b1.p, b1.n);
    (*(void (**)(void *, s32, Buf *))(*(u32 *)r31 + 0x20))(r31, 0, &b1);
    (*(void (**)(void *, s32, Buf *))(*(u32 *)o0 + 0x20))(o0, 1, &b0);
    fn_8019F008(r29);
    fn_8019F118(r29);
    (*(void (**)(void *))(*(u32 *)r31 + 0xC))(r31);
    (*(void (**)(void *))(*(u32 *)a[1] + 0xC))((void *)a[1]);
    (*(void (**)(void *))(*(u32 *)a[0] + 0xC))((void *)a[0]);
    fn_8019F7C8();
}
