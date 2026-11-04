#include "types.h"

typedef struct {
    u32 *f0;
    u32 f4;
} T;

extern void fn_800D3E08(void *);

#define CHK(p, c) \
    do { \
        c = 0; \
        if ((p)->f0 != 0 && *(p)->f0 == (p)->f4) { \
            c = 1; \
        } \
    } while (0)

void *fn_800D3124(T *p) {
    u8 c;
    u32 *q;

    if (p != 0) {
        CHK(p, c);
        if (!c) {
            return p->f0;
        }
        CHK(p, c);
        fn_800D3E08(c ? p->f0 : 0);
        p->f0 = 0;
        q = p->f0;
        p->f4 = q ? *q : (u32) -1;
        return q;
    }
    return p;
}
