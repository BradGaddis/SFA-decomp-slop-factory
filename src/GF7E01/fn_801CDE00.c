#include "types.h"

typedef struct Ring {
    u8  pad[0x164];
    s32 value;
    s32 count;
    s32 slot[32];
} Ring;

typedef struct Obj {
    u8   pad[0xD28];
    Ring ring;
} Obj;

void fn_801CEA24(void *);
void fn_801CEA04(void *);

void fn_801CDE00(Obj *arg0, s32 arg1) {
    Ring *r = &arg0->ring;
    u32 local[4];
    s32 i;
    fn_801CEA24(local);
    r->value += arg1;
    i = r->count;
    i += 1;
    r->slot[i % 32] = r->value;
    r->count = i;
    fn_801CEA04(local);
}
