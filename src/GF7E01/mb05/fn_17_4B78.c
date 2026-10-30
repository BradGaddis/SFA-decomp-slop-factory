#include "types.h"

extern void fn_8003D75C(void *);
extern void fn_80025C58(void *);

void fn_17_4B78(u8 *p) {
    fn_8003D75C(p);
    if ((*(u16 *)(p + 6) & 2) != 0) {
        fn_80025C58(p);
    }
}
