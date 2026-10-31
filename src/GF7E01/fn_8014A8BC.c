#include "types.h"

extern void (*lbl_8038587C)(void *);

void fn_8014A8BC(u8 *self) {
    u8 i;
    u8 *p;

    p = self;
    for (i = 0; i < 6; i++) {
        if (*(void **) (p + 0xC) != 0) {
            lbl_8038587C(*(void **) (p + 0xC));
            *(u32 *) (p + 0xC) = 0;
        }
        p += 0x14;
    }
    p = self;
    for (i = 0; i < 6; i++) {
        if (*(void **) (p + 0x84) != 0) {
            lbl_8038587C(*(void **) (p + 0x84));
            *(u32 *) (p + 0x84) = 0;
        }
        p += 0x14;
    }
    if (*(s32 *) (self + 0x120) != 0) {
        p = self;
        for (i = 0; i < 3; i++) {
            if (*(void **) (p + 0x124) != 0) {
                lbl_8038587C(*(void **) (p + 0x124));
                *(u32 *) (p + 0x124) = 0;
            }
            p += 4;
        }
    }
}
