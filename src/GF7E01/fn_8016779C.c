#include "types.h"

typedef struct { u8 pad[0xA]; s8 fA; u8 pad2[5]; } Sub;
typedef struct { u8 pad[0x24]; Sub *f24; } Obj;
void fn_801677F8(Obj *, u32);
void fn_801690A0(u8 *, u32, s32);
void fn_80167BC0(Obj *);

void fn_8016779C(u32 a, Obj *o) {
    if (o->f24->fA != 0) {
        fn_801677F8(o, a);
    } else {
        fn_801690A0((u8 *)o->f24 + 0x10, a, 8);
        fn_80167BC0(o);
    }
}
