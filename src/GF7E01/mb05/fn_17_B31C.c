#include "types.h"

extern void fn_8001FD28(void *);
extern void fn_8015D214(void *);
extern void fn_80162108(void *);
extern void fn_8001FCF0(void *);

void fn_17_B31C(u8 *p) {
    fn_8001FD28(p);
    fn_8015D214(p + 0x40);
    fn_80162108(*(void **)(p + 0xA8));
    fn_8001FCF0(p);
}
