#include "types.h"

M2C_UNK fn_800D5E48();

static inline u8 *slot_base(u8 const *arg0) {
    u8 n = M2C_FIELD(M2C_FIELD(arg0, void **, 0x6C), u8 *, 9);
    if (n != 0) {
        return arg0 + n + 0x6C;
    }
    return (u8 *) NULL;
}

void fn_800D6254(u8 *arg0, u8 *arg1) {
    u8 *base;
    f32 *src;
    f32 *t;
    s32 i;
    s32 n;

    if (arg1 != NULL) {
        src = (f32 *) arg1;
        i = 0;
        for (n = 0; n < 3; n++) {
            base = slot_base(arg0);
            t = src + 1;
            *(f32 *) (i + base) = src[0];
            base = slot_base(arg0);
            *(f32 *) (base + 4 + i) = t[0];
            base = slot_base(arg0);
            *(f32 *) (base + 8 + i) = t[1];
            src += 3;
            i += 0xC;
        }
        fn_800D5E48(arg0, src, base, t + 1, i);
    }
}
