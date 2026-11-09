#include "types.h"

typedef struct S_fn_801CDD58_x {
    u8 pad_000[0x1EC];
    s32 f_1EC;
    u8 pad_1F0[4];
    s32 f_1F4;
    s32 f_1F8;
    s32 arr[1];
} S_fn_801CDD58_x;

extern void fn_801CEA24(void *);
extern void fn_801CEA04(void *);

s32 fn_801CDD58(u8 *arg0, s32 arg1, s32 arg2) {
    S_fn_801CDD58_x *s;
    u8 sp8[8];
    s32 ret;

    s = (S_fn_801CDD58_x *) (arg0 + 0xD28);
    fn_801CEA24(sp8);
    if (s->f_1F4 - s->f_1F8 >= 0x20) {
        ret = 0;
    } else {
        s->f_1EC = arg2;
        s->arr[s->f_1F4 % 0x20] = arg1;
        s->f_1F4 = s->f_1F4 + 1;
        ret = 1;
    }
    fn_801CEA04(sp8);
    return ret;
}
