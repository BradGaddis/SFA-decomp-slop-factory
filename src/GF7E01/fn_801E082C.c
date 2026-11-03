#include "types.h"

extern void fn_801A1A48(u32, u32);
extern void fn_801A1ADC(u32, u32, u32, u32, u32);
extern void fn_801A1654(u32, u32);
void fn_801E082C(u32 a, u32 b, u32 c, u32 d, u32 e) {
    fn_801A1A48(a, b);
    fn_801A1ADC(a, b, c, d, e);
    fn_801A1654(a, e);
}
