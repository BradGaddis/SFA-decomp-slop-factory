#pragma ppc_unroll_factor_limit 1
#include "types.h"




#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_801EF738();
extern "C" M2C_UNK fn_801EF760();

extern "C" void fn_801F09C4(void *arg0) {
    void *sp30;

    u8 *sp;
    sp30 = sp - 0x50;
    fn_801EF738();
    fn_801EF760();
    return;
}
