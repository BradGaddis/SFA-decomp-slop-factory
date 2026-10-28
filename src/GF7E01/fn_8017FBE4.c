#include "types.h"

extern void fn_8015D25C(void *);
extern void fn_8015CDF8(void);
extern void fn_8017FE7C(u32, u32, u32);
extern void fn_8015D214(void *);

typedef struct {
    f64 m[8];
} Mtx;

void fn_8017FBE4(u32 a, u32 b, u32 c)
{
    __declspec(align(16)) Mtx m;

    fn_8015D25C(&m);
    fn_8015CDF8();
    fn_8017FE7C(a, b, c);
    fn_8015D214(&m);
}
