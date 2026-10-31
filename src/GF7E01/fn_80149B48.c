#include "types.h"

extern void (*lbl_8038587C)(void *);

void fn_80149B48(u8 *self) {
    u8 i;
    u8 *p;

    p = self;
    for (i = 0; i < 9; i++) {
        if (*(void **) (p + 0xC) != 0) {
            lbl_8038587C(*(void **) (p + 0xC));
            *(u32 *) (p + 0xC) = 0;
        }
        p += 0x14;
    }
    p = self;
    for (i = 0; i < 9; i++) {
        if (*(void **) (p + 0xC0) != 0) {
            lbl_8038587C(*(void **) (p + 0xC0));
            *(u32 *) (p + 0xC0) = 0;
        }
        p += 0x14;
    }
    if (*(s32 *) (self + 0x1A4) != 0) {
        p = self;
        for (i = 0; i < 3; i++) {
            if (*(void **) (p + 0x1AC) != 0) {
                lbl_8038587C(*(void **) (p + 0x1AC));
                *(u32 *) (p + 0x1AC) = 0;
            }
            p += 4;
        }
    }
}
