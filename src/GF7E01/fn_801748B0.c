#include "types.h"

u32 fn_80158E10(u32, u32, u32, u32);

extern f32 lbl_803869B8;
extern M2C_UNK lbl_803869BC;
extern u8 *lbl_803869E0;

u32 fn_801748B0(f32 farg0) {
    lbl_803869B8 = farg0;
    M2C_FIELD(lbl_803869E0, s8 *, 0x32) = (s8) ((f32) M2C_FIELD(&lbl_803869BC, u8 *, 0) * farg0);
    M2C_FIELD(lbl_803869E0, s8 *, 0x33) = (s8) ((f32) M2C_FIELD(&lbl_803869BC, u8 *, 1) * farg0);
    M2C_FIELD(lbl_803869E0, s8 *, 0x34) = (s8) ((f32) M2C_FIELD(&lbl_803869BC, u8 *, 2) * farg0);
    M2C_FIELD(lbl_803869E0, s8 *, 0x35) = (s8) ((f32) M2C_FIELD(&lbl_803869BC, u8 *, 3) * farg0);
    M2C_FIELD(lbl_803869E0, s8 *, 0x36) = (s8) ((f32) M2C_FIELD(&lbl_803869BC, u8 *, 4) * farg0);
    M2C_FIELD(lbl_803869E0, s8 *, 0x37) = (s8) ((f32) M2C_FIELD(&lbl_803869BC, u8 *, 5) * farg0);
    M2C_FIELD(lbl_803869E0, s8 *, 0x38) = (s8) ((f32) M2C_FIELD(&lbl_803869BC, u8 *, 6) * farg0);
    return fn_80158E10((u32) M2C_FIELD(lbl_803869E0, u8 *, 0x19), (u32) (lbl_803869E0 + 0x1A), 1U, (u32) (lbl_803869E0 + 0x32));
}
