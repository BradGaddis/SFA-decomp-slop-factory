#include "types.h"

s32 fn_801B23D0(u32);
u32 fn_801B24B4(u32, u32);

typedef struct { f64 a; f64 b; f64 c; f64 d; f64 e; } Five;

u32 fn_801B1F84(u32 arg0, u32 arg1) {
    if (fn_801B23D0(arg0) != 0) {
        return fn_801B24B4(0U, 0xFF020203U);
    }
    M2C_FIELD(arg1, Five *, 0) = M2C_FIELD(arg0, Five *, 0xA8);
    return 0U;
}
