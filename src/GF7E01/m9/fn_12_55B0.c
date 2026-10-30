#include "types.h"

extern void fn_8015D214(void *);
extern void fn_8015D1C4(void);
extern void fn_8003D8A8(void *);

void fn_12_55B0(u8 *arg0) {
    u8 *p = arg0;
    s32 i;

    for (i = 0; i < *(s8 *) (arg0 + 0x378);) {
        if ((*(u8 *) (p + 0xB0) >> 7) & 1) {
            u32 h = *(u32 *) (arg0 + 0x370);
            if (h == 0) {
                fn_8015D214(*(u8 **) (arg0 + 0x10) + 0x40);
            } else {
                fn_8015D214((void *) h);
            }
        } else {
            fn_8015D1C4();
        }
        fn_8003D8A8(p + 0x40);
        i++;
        p += 0xC0;
    }
}
