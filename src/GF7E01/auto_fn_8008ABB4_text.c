#include "types.h"

M2C_UNK fn_8016255C(s16, f32, f32);                 /* extern */
M2C_UNK fn_801625C0(M2C_UNK *, f32, f32, f32);      /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802C0358;
extern f32 lbl_80385ED4;
extern f32 lbl_80385ED8;
extern s16 lbl_80385EDC;

void fn_8008ABB4(void) {
    fn_8016255C(lbl_80385EDC, lbl_80385ED4, lbl_80385ED8);
    fn_801625C0(&lbl_802C0358, M2C_FIELD(&lbl_802C0358, f32 *, 0), M2C_FIELD(&lbl_802C0358, f32 *, 4), M2C_FIELD(&lbl_802C0358, f32 *, 8));
}
