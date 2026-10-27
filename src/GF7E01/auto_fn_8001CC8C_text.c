#include "types.h"

void *memset(void *, int, u32);                   /* extern */

void fn_8001CC8C(void *arg0) {
    memset(arg0, 0, 0x1B4);
    M2C_FIELD(arg0, s8 *, 0x10) = 0;
    M2C_FIELD(arg0, s8 *, 0x11) = 1;
    M2C_FIELD(arg0, s8 *, 0x15) = 1;
    M2C_FIELD(arg0, s8 *, 0x16) = 1;
    M2C_FIELD(arg0, s8 *, 0x17) = 1;
    M2C_FIELD(arg0, s8 *, 0x18) = 1;
}
