#include "types.h"
typedef struct { u32 x; u8 pad[0x104]; u32 f108; } S;
void fn_80077614(S *arg0) {
    S *t = *(S **)((u8 *)arg0 + 0x38);
    if (t->x != -1) {
        *(u32 *)((u8 *)t + 0x108) = 0;
    }
}
