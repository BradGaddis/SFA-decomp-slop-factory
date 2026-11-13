#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern void fn_801AB4BC(s32, ...);
extern u8 lbl_8021987C[];

typedef struct {
    u32 a;
    u32 b;
} Rec;

typedef struct {
    s32 (*fn)(s32);
    s32 arg;
} Entry;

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
    Rec tab[];
} T;

extern T lbl_803632C0;

void fn_801AAEE8(s32 idx, u32 arg0, u32 arg1) {
    T *p = &lbl_803632C0;
    {
        Entry *cb = (Entry *)((u8 *)p + 0xD0);
        if (cb->fn != 0) {
            cb->fn(cb->arg);
            if (p->counter == 0) {
                p->state = 1;
            }
            p->counter++;
        }
    }
    {
        u32 *t = (u32 *)((u8 *)p + 0xD8);
        t[idx * 2] = arg0;
        t[idx * 2 + 1] = arg1;
    }
    {
        Entry *cb = (Entry *)((u8 *)p + 0xC8);
        if (cb->fn != 0) {
            p->counter -= 1;
            if (p->counter == 0) {
                if (p->state != 1) {
                    fn_801AB4BC((s32) lbl_8021987C, p->state, 1);
                }
                p->state = 0;
            }
            cb->fn(cb->arg);
        }
    }
}
