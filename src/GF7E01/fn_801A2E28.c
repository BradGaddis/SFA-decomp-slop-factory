#include "types.h"

typedef struct { u8 f0; s8 f1; } Obj;

__declspec(section ".data") extern u8 lbl_802175E0[];

void fn_8019EA08(void *arg);

u32 fn_801A2E28(Obj *p) {
    if (p == 0) {
        fn_8019EA08(lbl_802175E0);
        return -1U;
    }
    return (u32) p->f1;
}
