#include "types.h"

extern void fn_80125804(void *);

void fn_12_6E34(u8 *arg0) {
    s32 i;
    u8 *p;

    if (*(u16 *) (arg0 + 0x100) & 0x100) {
        if (*(u32 *) (arg0 + 0x1F0) != 0) {
            p = *(u8 **) (arg0 + 0x1F0) + 0x38;
            for (i = 0; i < *(s8 *) (*(u8 **) (arg0 + 0x1F0) + 0x290);) {
                fn_80125804(p);
                i++;
                p += 0x48;
            }
        }
    }
}
