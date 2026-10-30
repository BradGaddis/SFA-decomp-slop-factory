#include "types.h"

extern void fn_8001FD28(void *);
extern void fn_8015D214(void *);
extern void fn_80162108(void *);
extern void fn_8001FCF0(void *);

void fn_17_98D0(u8 *p) {
    fn_8001FD28(p);
    if (*(s16 *)((u8 *)*(void **)(p + 0x10) + 0xDE) <= 0x320) {
        *(u32 *)(p + 0xA8) = 0x161B;
    } else {
        *(u32 *)(p + 0xA8) = 0x161C;
    }
    fn_8015D214(p + 0x40);
    fn_80162108(*(void **)(p + 0xA8));
    fn_80162108(*(void **)(p + 0x178));
    fn_8001FCF0(p);
}
