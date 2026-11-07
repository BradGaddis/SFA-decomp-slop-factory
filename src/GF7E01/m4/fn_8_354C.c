#include "types.h"

extern u8 lbl_8_bss_8[];
extern void *fn_8_3C5C(void *, void *, void *, void *);

s32 fn_8_354C(u8 *obj, s32 key) {
    struct { s32 x; s32 y; s32 a; s32 b; } s;
    void *r;
    s.a = *(s32 *)lbl_8_bss_8;
    s.b = *((s32 *)lbl_8_bss_8 + 1);
    s.x = key;
    s.y = key;
    r = fn_8_3C5C(*(void **)(obj + 0x14), *(void **)(obj + 0x18), &s.a, &s.y);
    if (r != *(void **)(obj + 0x18) && *(s32 *)r == key) {
        return *(s32 *)((u8 *)r + 4);
    }
    return -1;
}
