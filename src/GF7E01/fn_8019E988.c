#include "types.h"

extern void fn_801AB4BC(s32, ...);
extern void fn_801FA828(void *, void *, s32);
extern void fn_801FA8A0(void *, void *, s32);
extern u8 lbl_8034D500[];

typedef struct Ctx {
    void (*fn)(s32, void *);
    s32 arg;
    u8 pad[0x20];
    u8 buf[0x100];
} Ctx;

void fn_8019E988(s32 arg0, s32 arg1) {
    Ctx *p = (Ctx *) lbl_8034D500;

    fn_801FA8A0(p->buf, (void *) arg0, 0xFF);
    fn_801FA828(p->buf, (void *) arg1, 0xFF);
    if (p->fn != 0) {
        p->fn(p->arg, p->buf);
    }
    fn_801AB4BC((s32) p->buf);
}
