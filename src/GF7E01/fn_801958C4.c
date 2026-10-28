#include "types.h"

__declspec(section ".data") extern u8 lbl_80335F60;
typedef struct VT VT;
struct VT { u8 pad[0x1C]; void (*f1c)(void *); u8 pad2[8]; void (*f28)(void *, s32); };
typedef struct { VT *vt; } Obj;
void fn_801958C4(s32 arg) {
    Obj *o;

    o = *(Obj **)((u8 *)&lbl_80335F60 + 0x50);
    if (o == 0) return;
    if (arg == -1) o->vt->f1c(o);
    else o->vt->f28(o, arg);
}
