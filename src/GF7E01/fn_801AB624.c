#include "types.h"

typedef struct {
    u8 pad0[4];
    s32 counter;
    s32 flag;
    u8 pad1[0xC4];
    void (*fn)(s32);
    s32 arg;
} T;

extern T lbl_803632C0;

void fn_801AB624(void) {
    T *p = &lbl_803632C0;
    if (p->fn != NULL) {
        p->fn(p->arg);
        if (p->counter == 0) {
            p->flag = 1;
        }
        p->counter++;
    }
}
