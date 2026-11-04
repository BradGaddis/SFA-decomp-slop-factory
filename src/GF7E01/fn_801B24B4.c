#include "types.h"

typedef struct T24B4 {
    void *f0;
    void *f4;
    s32 f8;
    s32 fc;
} T24B4;

extern u8 lbl_8036A4E8[];

s32 fn_801B24B4(T24B4 *a, s32 b) {
    T24B4 *p = a;
    if (p == 0) {
        p = *(T24B4 **)lbl_8036A4E8;
        p->f8 = b;
        if (b != 0 && p->f0 != 0) {
            ((void (*)(void *))p->f0)(p->f4);
        }
    } else {
        p->fc = b;
        if (b != 0 && p->f4 != 0) {
            ((void (*)(s32))p->f4)(p->f8);
        }
    }
    return b;
}
