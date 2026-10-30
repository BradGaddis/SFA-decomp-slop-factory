#include "types.h"

typedef struct {
    u8 pad0[0x10];
    u8 *flags;  /* 0x10 */
    u8 pad14[8];
    u32 *arr;   /* 0x1C */
} Obj;

void fn_8_4186C(Obj *o, s32 i, u32 v) {
    o->flags[i] = 1;
    o->arr[i] = v;
}
