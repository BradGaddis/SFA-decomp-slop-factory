#include "types.h"

extern "C" {

extern f32 lbl_80385B00;

void fn_800A4B9C(u8* p) {
    s32 a = *(s32*)(p + 0xDC);
    s32 b = *(s32*)(p + 0xD4);
    *(s32*)(p + 0xD4) = (s32)((f32)a * lbl_80385B00 + (f32)b);
    s32 n = *(s32*)(p + 0xD4);
    if (n > *(s32*)(p + 0x180) || n < *(s32*)(p + 0x17C)) {
        *(s32*)(p + 0xDC) = -*(s32*)(p + 0xDC);
    }
    *(s32*)(p + 0x94) = *(s32*)(p + 0xD4);
}

}
