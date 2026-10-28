#include "types.h"

__declspec(section ".data") extern void (*lbl_8034C540)(void *, u32);

void fn_8019A174(u8 *arg0, u32 arg1) {
    void *p = *(void **)(arg0 + 0xb4);

    if (p != NULL) {
        lbl_8034C540(p, arg1);
    }
}
