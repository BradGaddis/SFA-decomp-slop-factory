#include "types.h"

extern void fn_800E8FBC();

void fn_800E8FAC(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0x20) = (int *)(&fn_800E8FBC);
}
