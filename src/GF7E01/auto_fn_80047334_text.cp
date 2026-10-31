#include "types.h"

extern "C" {

extern f32 lbl_803876A8;
extern void fn_800355EC(void*);

void fn_80047334(u8* self) {
    *(u32*)(self + 0x208) = 0;
    *(s32*)(self + 0x23c) = -1;
    *(u32*)(self + 0x240) = 0;
    *(s32*)(self + 0x244) = *(u32*)(self + 0x240) ? *(s32*)*(u32*)(self + 0x240) : -1;
    fn_800355EC(self + 0x20c);
    *(f32*)(self + 0x14c) = lbl_803876A8;
}

}
