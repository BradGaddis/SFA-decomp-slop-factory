#include "types.h"

__declspec(section ".data") extern u8 lbl_8022C1E0[];
extern const f32 lbl_80388338;
extern void fn_80094B80(void *arg0, s32 arg1, f32 arg2);
void fn_80082AD4(u8 *arg0) {
    s32 t;
    s32 arg;
    u8 *q;
    u32 *p;

    if ((s8) arg0[0x11D] != 0) {
        arg0[0x134] = arg0[0x11D];
    }
    p = *(u32 **) (arg0 + 0x32C);
    if (*(s16 *) ((u8 *) p + 6) == 2) {
        t = *(s16 *) (lbl_8022C1E0 + (s8) arg0[0x1FE] * 0xC + 8);
        arg = (s8) arg0[0x200];
        q = arg0 + 0x330;
        if (t != 1) {
            if (*(s16 *) ((u8 *) p + 6) != arg + 0x21) {
                fn_80094B80(p, arg + 0x21, __fres(lbl_80388338));
                if (t == 0) {
                    fn_80094B80(q, arg + 0x21, __fres(lbl_80388338));
                }
            }
        }
        arg0[0x1FE] = 1;
        arg0[0x1FF] = 2;
        arg0[0x367] = 0;
    }
}
