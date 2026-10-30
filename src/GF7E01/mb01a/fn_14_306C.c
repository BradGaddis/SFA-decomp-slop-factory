#include "types.h"

extern void fn_8001FD28(void *);
extern void fn_8015D214(void *);
extern void fn_80162108(void *);
extern void fn_8001FCF0(void *);

void fn_14_306C(u8 *self) {
    u8 *p;

    p = *(u8 **)(self + 0x10);
    fn_8001FD28(self);
    if (*(u8 *)(p + 0x100) != 0) {
        if (*(s16 *)(p + 0xDE) > 0x7D0) {
            *(s32 *)(self + 0xA8) = 0x15F9;
        } else {
            *(s32 *)(self + 0xA8) = 0x15FC;
        }
    } else {
        if (*(s16 *)(p + 0xDE) > 0x7D0) {
            *(s32 *)(self + 0xA8) = 0x15F8;
        } else {
            *(s32 *)(self + 0xA8) = 0x15FB;
        }
    }
    fn_8015D214(self + 0x40);
    fn_80162108(*(void **)(self + 0xA8));
    fn_8001FCF0(self);
}
