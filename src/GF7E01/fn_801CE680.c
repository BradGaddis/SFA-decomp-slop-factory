#include "types.h"

extern s32 fn_801CEF48();
extern void fn_801CE62C(void *);

void fn_801CE680(u8 *p) {
    u32 v;
    u32 *src;
    u32 *dst;
    s32 n;
    u32 a;
    u32 b;

    if (M2C_FIELD(p, u32 *, 0x34C8) == 0) {
        v = 0;
    } else {
        if (fn_801CEF48() > 0) {
            v = 0;
        } else {
            v = M2C_FIELD(p, u32 *, 0x34C8) + 0xC;
        }
    }
    if (v != 0) {
        src = (u32 *) (v - 4);
        dst = (u32 *) (p + 0x74);
        for (n = 0x112; n != 0; n--) {
            a = src[1];
            b = *(src += 2);
            dst[1] = a;
            *(dst += 2) = b;
        }
        dst[1] = src[1];
        fn_801CE62C(p + 0x78);
        M2C_FIELD(p, u32 *, 0x930) = M2C_FIELD(p, u32 *, 0x9C);
        M2C_FIELD(p, u32 *, 0x934) = M2C_FIELD(p, u32 *, 0xA0);
        M2C_FIELD(p, u32 *, 0x938) = M2C_FIELD(p, u32 *, 0xA4);
    }
}
