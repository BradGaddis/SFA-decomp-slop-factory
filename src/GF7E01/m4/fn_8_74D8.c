#include "types.h"

extern u32 lbl_8_data_E70[];

void fn_8_751C(u8* self);

u8* fn_8_74D8(u8* self) {
    fn_8_751C(self);
    *(u8**)self = (u8*)lbl_8_data_E70;
    *(u32*)(self + 0x174) = 0;
    return self;
}
