#include "types.h"

extern s32 lbl_80386A30;
extern f32 lbl_80386A34;
extern M2C_UNK lbl_80386A38;
extern const f32 lbl_8038ADE0;

void fn_80176068(void) {
    M2C_FIELD(&lbl_80386A38, s8 *, 0) = 0;
    M2C_FIELD(&lbl_80386A38, s8 *, 1) = 0;
    M2C_FIELD(&lbl_80386A38, s8 *, 2) = 0;
    M2C_FIELD(&lbl_80386A38, s8 *, 3) = 0;
    lbl_80386A34 = lbl_8038ADE0;
    lbl_80386A30 = 0xFFFFFF;
}
