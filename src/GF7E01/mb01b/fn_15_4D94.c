#include "types.h"

extern void fn_8003D75C(void);
extern void fn_80025C58(void *);

void fn_15_4D94(u8 *self) {
    fn_8003D75C();
    if (*(u16 *)(self + 6) & 2) {
        fn_80025C58(self);
    }
    *(u16 *)(self + 0xE2) = 0;
}
