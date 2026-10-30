#include "types.h"

struct H {
    u32 unk0;   // 0x0
    s32 id4;    // 0x4
    u32 unk8;   // 0x8
    u32 verC;   // 0xC
};

extern "C" bool fn_8_39F30(void *self, H *a, H *b) {
    s32 x = a->id4;
    u8 r;
    if (x != -1 && b->id4 != -1) {
        r = (x < b->id4);
    } else if (x != -1 && b->id4 == -1) {
        r = 1;
    } else if (x == -1 && b->id4 != -1) {
        r = 0;
    } else {
        r = a->verC < b->verC;
    }
    return r;
}
