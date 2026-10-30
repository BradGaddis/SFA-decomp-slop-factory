#include "types.h"

extern f64 lbl_8_rodata_A58[];

void fn_8_37EF8(u8* self) {
    *(f64*)(self + 8) = *(f64*)(self + 8) + lbl_8_rodata_A58[0];
}
