#include "types.h"

extern u8 lbl_8_data_994[];
extern u8 lbl_8_data_9A0[];
extern void fn_801778A0(void *p);

u8 *fn_8_2824(u8 *self, s16 a) {
    if (self) {
        *(u8 **)(self + 8) = lbl_8_data_994;
        if (self + 0x10) {
            u8 *e = *(u8 **)(self + 0x14);
            u8 *p = *(u8 **)(self + 0x10);
            while (p != e) {
                p += 8;
            }
        }
        if (self) {
            *(u8 **)(self + 8) = lbl_8_data_9A0;
        }
        if (a > 0) {
            fn_801778A0(self);
        }
    }
    return self;
}
