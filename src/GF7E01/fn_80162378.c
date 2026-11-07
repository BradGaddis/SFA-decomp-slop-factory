#include "types.h"

typedef struct {
    u32 a, b, c, d;
} Quad;

extern void *fn_80169320(void *);
extern void fn_80164B70(void *, Quad *);

void fn_80162378(void *a, Quad *q) {
    void *r = fn_80169320(a);

    if (r != 0) {
        Quad tmp = *q;
        fn_80164B70(r, &tmp);
    }
}
