#include "types.h"

extern void fn_801F1BF4(void *, void *, u32);
extern void fn_801F201C(void *, void *, u32);

void fn_801F1B48(void *a, u8 *p) {
    u32 hdr;
    u32 size;

    if (p == 0) {
        return;
    }
    hdr = *(u32 *) (p - 4);
    if ((hdr & 1) == 0) {
        size = *(u32 *) (hdr + 8);
    } else {
        size = (*(u32 *) (p - 8) & ~7) - 8;
    }
    if (size <= 0x44) {
        fn_801F1BF4(a, p, size);
    } else {
        fn_801F201C(a, p, size);
    }
}
