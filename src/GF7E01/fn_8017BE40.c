#include "types.h"

__declspec(section ".data") extern u8 lbl_80295B6C;
extern void fn_801778A0(void *);

void *fn_8017BE40(void *p, s16 n) {
    if (p != 0) {
        *(void **)p = &lbl_80295B6C;
        if (n > 0) {
            fn_801778A0(p);
        }
    }
    return p;
}
