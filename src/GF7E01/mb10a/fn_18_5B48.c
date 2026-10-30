#include "types.h"

extern void fn_80162610(u32);
extern void fn_8015D214(void *);
extern void fn_80162108(void *);

void fn_18_5B48(u8 *self) {
    fn_80162610(0);
    fn_8015D214(self + 0x40);
    fn_80162108(*(void **)(self + 0xA8));
}
