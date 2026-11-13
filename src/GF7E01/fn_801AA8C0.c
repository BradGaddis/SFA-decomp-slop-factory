#include "types.h"

extern void fn_801AB4BC(s32, ...);
extern u8 lbl_8021987C[];

typedef struct {
    void (*fn)(s32);
    s32 arg;
} Cb;

typedef struct {
    u8 pad0[4];
    volatile s32 counter;
    volatile s32 state;
    u8 pad1[0x30];
    s32 (*hook)(s32 *);
    u8 pad40[0x88];
    Cb exit;
    Cb enter;
} T;

extern T lbl_803632C0;

s32 fn_801AA8C0(s32 *arg) {
    T *p = &lbl_803632C0;
    s32 old;
    s32 ret;

    if (p->hook != 0) {
        return p->hook(arg);
    }
    if (p->enter.fn != 0) {
        p->enter.fn(p->enter.arg);
        if (p->counter == 0) {
            p->state = 1;
        }
        p->counter += 1;
    }
    old = *arg;
    *arg = 1;
    ret = (old != 1);
    if (p->exit.fn != 0) {
        p->counter -= 1;
        if (p->counter == 0) {
            if (p->state != 1) {
                fn_801AB4BC((s32) lbl_8021987C, p->state, 1);
            }
            p->state = 0;
        }
        p->exit.fn(p->exit.arg);
    }
    return ret;
}
