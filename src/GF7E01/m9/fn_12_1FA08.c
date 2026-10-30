#include "types.h"

extern s32 fn_8001EFBC(void *, s32);

s32 fn_12_1FA08(u8 *arg0, void *arg1) {
    u8 *e = *(u8 **) (arg0 + 0x10);
    s32 n;

    if (e == 0 || *(u32 *) (e + 0xC0) == 0) {
        return 0;
    }
    if (*(s8 *) (e + 0xB9) != 0) {
        return 0;
    }
    (*(void (**)(void)) (e + 0xC0))();
    n = fn_8001EFBC(arg1, 1) * 3;
    if (n > 0) {
        *(s16 *) (arg0 + 0x268) -= n;
        if (*(s16 *) (arg0 + 0x268) < 1) {
            *(s16 *) (arg0 + 0x268) = 1;
        }
        *(s16 *) (e + 0xB0) -= n;
        *(u8 *) (e + 0xB8) = 1;
    } else {
        *(u8 *) (e + 0xBA) = 1;
    }
}
