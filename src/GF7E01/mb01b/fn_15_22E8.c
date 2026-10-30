#include "types.h"

extern void fn_8015D214(void *);
extern void fn_80162108(void *);

void fn_15_22E8(u8 *self) {
    u8 *sub;

    sub = self + 0x40;
    if (*(s32 *)(self + 0xA8) > 0) {
        fn_8015D214(sub);
        fn_80162108(*(void **)(sub + 0x68));
    }
}
