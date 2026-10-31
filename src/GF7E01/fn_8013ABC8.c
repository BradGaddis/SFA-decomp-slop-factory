#include "types.h"

extern u32 SamplingRate_80386580;

extern void SISetSamplingRate(u32 rate);

void fn_8013ABC8(void) {
    SISetSamplingRate(SamplingRate_80386580);
}
