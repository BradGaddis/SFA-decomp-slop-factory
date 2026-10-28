#include "types.h"

typedef struct {
    s64 a;
    s64 b;
    s64 c;
    u32 n;
} S;

void fn_801DBD24(S *p, u32 unused, s64 v) {
    p->a += v;
    p->b = (p->b > v) ? v : p->b;
    p->c = (p->c < v) ? v : p->c;
    p->n++;
}
