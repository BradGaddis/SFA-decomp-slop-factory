#include "types.h"

typedef struct {
    u32 f0;
    u32 f4;
    u8 f8;
    u8 pad9[3];
    u32 fC;
} T;

void fn_8_42E60(T *__restrict s, u8 *__restrict p) {
    s->f0 = 0;
    s->f4 = 0;
    s->f8 = *p;
    s->fC = (u32) &s->f4;
}
