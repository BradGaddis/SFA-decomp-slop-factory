#include "types.h"

__declspec(section ".data") extern void (*lbl_8034C548)(void*);

void fn_8019A0A0(u8* p) {
    void* fp;

    fp = *(void**)(p + 0xB4);
    if (fp != 0) {
        lbl_8034C548(fp);
    }
}
