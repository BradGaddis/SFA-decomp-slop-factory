#include "types.h"

extern const f32 lbl_11_rodata_16B0;

void *memset(void *p, s32 c, u32 n);
u8 *fn_8001F194(u16 a);

void fn_11_41EFC(u8 *obj, u16 arg) {
    u8 *p;

    memset(obj, 0, 0x2C);
    p = fn_8001F194((u16) arg);
    *(u16 *) (obj + 0x28) = arg;
    *(u8 *) (obj + 0x20) = 1;
    *(f32 *) (obj + 0x10) = (f32) (*(s16 *) (p + 6)) / lbl_11_rodata_16B0;
    *(u32 *) (obj + 0x24) = 0x670;
    *(u8 *) (obj + 0x2A) = 4;
}
