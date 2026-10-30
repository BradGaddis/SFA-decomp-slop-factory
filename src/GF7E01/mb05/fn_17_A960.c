#include "types.h"

extern void fn_8003D75C(void *);
extern void fn_8015D214(void *);
extern void fn_80011CCC(void *, void *);
extern void fn_8015D974(void *);
extern void fn_8003D8A8(void *);
extern void fn_80025C58(void *);

void fn_17_A960(u8 *p) {
    u8 buf[0x40] __attribute__((aligned(16)));
    switch (*(s32 *)(p + 0x114)) {
    case 0:
        fn_8003D75C(p);
        break;
    case 1:
        fn_8015D214(*(u8 **)(p + 0x12C) + 0x40);
        fn_80011CCC(buf, *(u8 **)(p + 0x12C) + 0x318);
        fn_8015D974(buf);
        fn_8015D974(p + 0x130);
        fn_8003D8A8(p + 0x40);
        break;
    }
    if ((*(u16 *)(p + 6) & 2) != 0) {
        fn_80025C58(p);
    }
}
