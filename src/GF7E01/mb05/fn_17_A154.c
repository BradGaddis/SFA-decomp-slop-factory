#include "types.h"

extern void fn_80162610(s32);
extern void fn_8015D214(void *);
extern void fn_80162108(void *);

void fn_17_A154(u8 *p) {
    fn_80162610(0);
    fn_8015D214(p + 0x40);
    fn_80162108(*(void **)(p + 0xA8));
}
