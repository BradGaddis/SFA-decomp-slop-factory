#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FBAE0;

u32 fn_80177F38(f32 farg0, f32 farg1, f32 farg2) {
    M2C_FIELD(&lbl_802FBAE0, f32 *, 0) = farg0;
    M2C_FIELD(&lbl_802FBAE0, f32 *, 4) = farg1;
    M2C_FIELD(&lbl_802FBAE0, f32 *, 8) = farg2;
    return (u32) &lbl_802FBAE0;
}
