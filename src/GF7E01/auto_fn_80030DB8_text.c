#include "types.h"

extern const f32 lbl_80387324;
extern const f32 lbl_80387320;
extern const f32 lbl_80387330;
extern void fn_8015EFD0(u16 v);

void fn_80030DB8(f32 x) {
    fn_8015EFD0((u16)(s32)(lbl_80387330 + (lbl_80387324 * x) / lbl_80387320));
}
