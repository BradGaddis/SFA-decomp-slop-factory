#include "types.h"
typedef struct { f64 x; f64 y; } Vec2;
u32 fn_801B2148(u32 arg0, u32 arg1) {
    if (fn_801B23D0(arg0) != 0) {
        return fn_801B24B4(0U, 0xFF020201U);
    }
    *(Vec2 *) arg1 = *(Vec2 *) (arg0 + 0x18);
    return 0U;
}
