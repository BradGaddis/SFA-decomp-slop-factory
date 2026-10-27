#include "types.h"

f32 fn_8015EFD0(s16);                               /* extern */
f32 fn_8015F068(s16);                               /* extern */
extern const f32 lbl_80386CD8;
extern f32 lbl_80386CDC;

void fn_800153A4(void *arg0, void *arg1, void *arg2) {
    f32 temp_f9;
    f32 temp_f1;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f10;

    temp_f27 = fn_8015F068(M2C_FIELD(arg1, s16 *, 0));
    temp_f28 = fn_8015EFD0(M2C_FIELD(arg1, s16 *, 0));
    temp_f29 = fn_8015F068(M2C_FIELD(arg1, s16 *, 2));
    temp_f30 = fn_8015EFD0(M2C_FIELD(arg1, s16 *, 2));
    temp_f31 = fn_8015F068(M2C_FIELD(arg1, s16 *, 4));
    temp_f1 = fn_8015EFD0(M2C_FIELD(arg1, s16 *, 4));
    temp_f3 = -temp_f28;
    temp_f9 = temp_f27 * temp_f29;
    M2C_FIELD(arg0, f32 *, 0) = (f32) (temp_f30 * temp_f1);
    M2C_FIELD(arg0, f32 *, 0) = (f32) -((temp_f9 * temp_f31) - M2C_FIELD(arg0, f32 *, 0));
    temp_f10 = temp_f27 * temp_f30;
    M2C_FIELD(arg0, f32 *, 4) = (f32) (temp_f30 * temp_f31);
    M2C_FIELD(arg0, f32 *, 4) = (f32) ((temp_f9 * temp_f1) + M2C_FIELD(arg0, f32 *, 4));
    M2C_FIELD(arg0, f32 *, 8) = (f32) (temp_f3 * temp_f29);
    M2C_FIELD(arg0, f32 *, 0xC) = (f32) lbl_80386CD8;
    M2C_FIELD(arg0, f32 *, 0x10) = (f32) (temp_f3 * temp_f31);
    M2C_FIELD(arg0, f32 *, 0x14) = (f32) (temp_f28 * temp_f1);
    M2C_FIELD(arg0, f32 *, 0x18) = temp_f27;
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) lbl_80386CD8;
    M2C_FIELD(arg0, f32 *, 0x20) = (f32) (temp_f29 * temp_f1);
    M2C_FIELD(arg0, f32 *, 0x20) = (f32) ((temp_f10 * temp_f31) + M2C_FIELD(arg0, f32 *, 0x20));
    M2C_FIELD(arg0, f32 *, 0x24) = (f32) (temp_f29 * temp_f31);
    M2C_FIELD(arg0, f32 *, 0x24) = (f32) -((temp_f10 * temp_f1) - M2C_FIELD(arg0, f32 *, 0x24));
    M2C_FIELD(arg0, f32 *, 0x28) = (f32) (temp_f28 * temp_f30);
    M2C_FIELD(arg0, f32 *, 0x2C) = (f32) lbl_80386CD8;
    if (arg2 != NULL) {
        M2C_FIELD(arg0, f32 *, 0x30) = (f32) M2C_FIELD(arg2, f32 *, 0);
        M2C_FIELD(arg0, f32 *, 0x34) = (f32) M2C_FIELD(arg2, f32 *, 4);
        M2C_FIELD(arg0, f32 *, 0x38) = (f32) M2C_FIELD(arg2, f32 *, 8);
    } else {
        M2C_FIELD(arg0, f32 *, 0x30) = (f32) lbl_80386CD8;
        M2C_FIELD(arg0, f32 *, 0x34) = (f32) lbl_80386CD8;
        M2C_FIELD(arg0, f32 *, 0x38) = (f32) lbl_80386CD8;
    }
    M2C_FIELD(arg0, f32 *, 0x3C) = (f32) lbl_80386CDC;
}
