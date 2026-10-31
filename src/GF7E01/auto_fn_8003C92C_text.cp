#include "types.h"

extern "C" {

extern f32 lbl_803874AC;
extern s32 fn_8015F430(void);

f32 fn_8003C92C(f32 a, f32 b) {
    s32 n = fn_8015F430() & 0x7FFF;
    f32 t = (f32)n / lbl_803874AC;
    return a + (b - a) * t;
}

}
