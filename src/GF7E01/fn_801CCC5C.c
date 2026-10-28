#include "types.h"

extern void fn_801CEA24(u8 *);
extern void fn_801CEA04(u8 *);

void fn_801CCC5C(u8 *self, s32 idx, u32 *a, u32 *b) {
    u8 local[8];
    u8 *p;

    p = self + idx * 0x74;
    fn_801CEA24(local);
    *a = *(u32 *)(p + 0x1330);
    *b = *(u32 *)(p + 0x1334);
    fn_801CEA04(local);
}
