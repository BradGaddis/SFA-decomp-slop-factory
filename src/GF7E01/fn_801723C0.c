#include "types.h"

extern void fn_8015D25C(void *);
extern void fn_8015CDF8(void);
extern void fn_80172444(u32, u32, u32, u32);
extern void fn_8015D214(void *);

typedef struct {
    f64 m[8];
} Mtx;

void fn_801723C0(u32 a, u32 b, u32 c, u32 d)
{
    __declspec(align(16)) Mtx m;

    fn_8015D25C(&m);
    fn_8015CDF8();
    fn_80172444(a, b, c, d);
    fn_8015D214(&m);
}
