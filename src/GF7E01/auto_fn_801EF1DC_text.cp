#include "types.h"

extern "C" {

void fn_801EF1DC(u8* p, void (*fn)(u8*, s32), s32 stride, u32 count) {
    u8* q = p + stride * count;
    while (count != 0) {
        q -= stride;
        fn(q, -1);
        count--;
    }
}

}
