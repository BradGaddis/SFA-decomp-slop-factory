#include "types.h"

extern "C" {

extern f32 lbl_80385B00;

void fn_800A4C28(u8* p) {
    s32 a = *(s32*)(p + 0xE0);
    s32 b = *(s32*)(p + 0xD8);
    *(s32*)(p + 0xD8) = (s32)((f32)a * lbl_80385B00 + (f32)b);
    s32 n = *(s32*)(p + 0xD8);
    if (n > *(s32*)(p + 0x180) || n < *(s32*)(p + 0x17C)) {
        *(s32*)(p + 0xE0) = -*(s32*)(p + 0xE0);
    }
    *(s32*)(p + 0x98) = *(s32*)(p + 0xD8);
}

}
