#include "types.h"

extern void fn_80162610(s32);
extern void fn_8015D214(void *);
extern void fn_80162108(void *);

void fn_17_B4B4(u8 *p) {
    u8 *q = p + 0x40;
    if (*(s32 *)(p + 0xA8) > 0) {
        fn_80162610(0);
        fn_8015D214(q);
        fn_80162108(*(void **)(q + 0x68));
    }
}
