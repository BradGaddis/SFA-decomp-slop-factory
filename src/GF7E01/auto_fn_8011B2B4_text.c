#include "types.h"

M2C_UNK fn_80067B58(s32);                           /* extern */
M2C_UNK fn_80091020(f32, s32);                      /* extern */
M2C_UNK fn_80160030(s32 *);                         /* extern */
extern const f32 lbl_8038A6D8;

void fn_8011B2B4(void *arg0) {
    s32 i;
    u8 *p;
    s32 *q;
    s32 j;
    s32 v;

    i = 0;
    p = arg0;
    do {
        v = M2C_FIELD(p, s32 *, 0xD4);
        if (v >= 0) {
            fn_80091020(lbl_8038A6D8, v);
            M2C_FIELD(p, s32 *, 0xD4) = -1;
        }
        i += 1;
        p += 4;
    } while (i < 6);
    if ((s8) M2C_FIELD(arg0, u8 *, 0xC4) >= 0) {
        q = M2C_FIELD(arg0, s32 **, 0xC0);
        j = 0;
        while (j < (s8) M2C_FIELD(arg0, u8 *, 0xC4)) {
            v = M2C_FIELD(q, s32 *, 0x34);
            if (v >= 0) {
                fn_80067B58(v);
            }
            j += 1;
            q += 0xC0 / 4;
            *M2C_FIELD(arg0, s32 **, 0xC0) = -1;
        }
        fn_80160030(M2C_FIELD(arg0, s32 **, 0xC0));
    }
}
