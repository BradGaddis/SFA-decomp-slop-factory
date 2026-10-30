#include "types.h"

extern void fn_8001FD28(void *);
extern void fn_8015D214(void *);
extern void fn_8016213C(s32, s32, f32);
extern void fn_8001FCF0(void *);

void fn_17_4B2C(u8 *p) {
    fn_8001FD28(p);
    fn_8015D214(p + 0x40);
    fn_8016213C(0x1620, 0x1621, *(f32 *)(p + 0x110));
    fn_8001FCF0(p);
}
