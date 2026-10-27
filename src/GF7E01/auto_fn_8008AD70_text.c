#include "types.h"

M2C_UNK fn_8016255C(s16, f32, f32, f32, f32);       /* extern */
extern f32 lbl_80385ED0;
extern f32 lbl_80385ED4;
extern f32 lbl_80385ED8;
extern s16 lbl_80385EDC;
extern const f32 lbl_803884C0;

void fn_8008AD70(f32 farg0) {
    fn_8016255C(lbl_80385EDC, (farg0 * lbl_80385ED0) + lbl_80385ED4, (farg0 * ((lbl_803884C0 * lbl_80385ED0) + lbl_803884C0)) + lbl_80385ED8, lbl_80385ED0, farg0);
}
