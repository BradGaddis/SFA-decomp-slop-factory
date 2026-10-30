#include "types.h"

extern void fn_8001FD28(void *);
extern void fn_8015D214(void *);
extern void fn_80162108(void *);
extern void fn_8001FCF0(void *);

void fn_15_535C(u8 *self) {
    if (*(s16 *)(self + 0xDE) > 0) {
        fn_8001FD28(self);
        fn_8015D214(self + 0x40);
        fn_80162108(*(void **)(self + 0xA8));
        fn_8001FCF0(self);
    } else {
        fn_8015D214(self + 0x40);
        fn_80162108(*(void **)(self + 0xA8));
    }
}
