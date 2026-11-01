#include "types.h"

extern void (*lbl_8034C544)();

void fn_8019A104(u8* obj, s32 n) {
    if (*(u32*) (obj + 0xB4) != 0) {
        lbl_8034C544(*(u32*) (obj + 0xB4), n);
    }
    *(u32*) (obj + 0xB8) = n;
    *(u32*) (obj + 0xBC) = n / 0x60;
}
