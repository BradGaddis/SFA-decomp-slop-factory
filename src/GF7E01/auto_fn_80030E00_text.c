#include "types.h"

extern const f32 lbl_80387320;
extern const f32 lbl_80387324;
extern const f32 lbl_80387330;

u16 fn_80030E00(f32 farg0) {
    return (u16) (s32) (lbl_80387330 + ((lbl_80387324 * farg0) / lbl_80387320));
}
