#include "types.h"

typedef struct Entry_0C {
    u8 pad0[8];
    void *ptr8;
    u8 padC[0xC - 0xC];
} Entry_0C;

__declspec(section ".data") extern Entry_0C lbl_80327A60[];

u32 fn_8018D5DC(u32 arg0) {
    return (u32) M2C_FIELD(lbl_80327A60[(u16) arg0].ptr8, u16 *, 8);
}
