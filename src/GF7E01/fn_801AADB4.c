#include "types.h"

extern void fn_801AB4BC(s32, ...);
extern u8 lbl_8021987C[];

typedef struct {
    u8 pad0[4];
    volatile s32 counter;
    volatile s32 state;
    u8 pad1[0xB4];
    u32 pair0;
    u32 pair1;
    void (*fn)(s32);
    s32 arg;
    void (*fn2)(s32);
    s32 arg2;
} T;

extern T lbl_803632C0;

void fn_801AADB4(s32 arg0, s32 arg1) {
    T *p = &lbl_803632C0;

    if (p->fn2 != 0) {
        p->fn2(p->arg2);
        if (p->counter == 0) {
            p->state = 1;
        }
        p->counter++;
    }
    p->pair0 = (u32) arg0;
    p->pair1 = (u32) arg1;
    if (p->fn != 0) {
        p->counter -= 1;
        if (p->counter == 0) {
            if (p->state != 1) {
                fn_801AB4BC((s32) lbl_8021987C, p->state, 1);
            }
            p->state = 0;
        }
        p->fn(p->arg);
    }
}
