#include "types.h"

extern void fn_8003D75C(void *);
extern void fn_8015D214(void *);
extern void fn_80011CCC(void *, void *);
extern void fn_8015D974(void *);
extern void fn_8015D25C(void *);
extern void fn_80025C58(void *);
extern u8 lbl_13_bss_1564[];

void fn_13_6C70(u8 *p) {
    u8 *t = *(u8 **) (p + 0xe0);
    u8 buf[0x40] __attribute__((aligned(16)));

    if (t != NULL && *(u32 *) t == *(u32 *) (p + 0xe4)) {
        t = *(u8 **) (p + 0xe0);
    } else {
        t = NULL;
    }
    if (t != NULL) {
        fn_8003D75C(p);
        fn_8015D214(t + 0x40);
        fn_80011CCC(buf, lbl_13_bss_1564 + *(u32 *) (p + 0xe8) * 0x30);
        fn_8015D974(buf);
        fn_8015D974(p + 0x40);
        fn_8015D25C(p + 0x40);
        if (*(u16 *) (p + 6) & 2) {
            fn_80025C58(p);
        }
    }
}
