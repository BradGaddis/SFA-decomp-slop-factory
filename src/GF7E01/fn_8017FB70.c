#include "types.h"

extern void fn_8015D25C(void *);
extern void fn_8015D1C4(void);
extern void fn_8017FC58(u32, u32, u32);
extern void fn_8015D214(void *);

typedef struct {
    f64 m[8];
} Mtx;

void fn_8017FB70(u32 a, u32 b, u32 c)
{
    __declspec(align(16)) Mtx m;

    fn_8015D25C(&m);
    fn_8015D1C4();
    fn_8017FC58(a, b, c);
    fn_8015D214(&m);
}
