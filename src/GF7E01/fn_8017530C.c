#include "types.h"

typedef struct { u32 a; u32 b; } E;
typedef struct { u8 pad[0x20]; E *p; u32 n; } S;
__declspec(section ".data") extern S lbl_802FB050;
void fn_8017530C(void) {
    u32 n = lbl_802FB050.n;
    u32 z = 0;
    E *p = lbl_802FB050.p;
    for (; n > z; n--) { p->a = 0; p->b = 0; p++; }
}
