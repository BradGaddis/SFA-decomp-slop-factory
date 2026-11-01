#include "types.h"

extern f32 fn_8015EFD0(s16);
extern f32 fn_8015F068(s16);
extern const f32 lbl_80386CD0;

/* extern */

/* extern */

void fn_800139F0(void *arg0, void *arg1, void *arg2) {
    f32 temp_f1;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f8;
    f32 temp_f9;

    temp_f27 = fn_8015F068(M2C_FIELD(arg1, s16 *, 0));
    temp_f28 = fn_8015EFD0(M2C_FIELD(arg1, s16 *, 0));
    temp_f30 = fn_8015F068(M2C_FIELD(arg1, s16 *, 2));
    temp_f29 = fn_8015EFD0(M2C_FIELD(arg1, s16 *, 2));
    temp_f31 = fn_8015F068(M2C_FIELD(arg1, s16 *, 4));
    temp_f1 = fn_8015EFD0(M2C_FIELD(arg1, s16 *, 4));
    M2C_FIELD(arg0, f32 *, 0) = (f32) (temp_f29 * temp_f1);
    temp_f8 = temp_f27 * temp_f30;
    M2C_FIELD(arg0, f32 *, 4) = (f32) (temp_f28 * temp_f31);
    temp_f9 = temp_f28 * temp_f30;
    M2C_FIELD(arg0, f32 *, 4) = (f32) ((temp_f8 * temp_f1) + M2C_FIELD(arg0, f32 *, 4));
    M2C_FIELD(arg0, f32 *, 8) = (f32) (temp_f27 * temp_f31);
    M2C_FIELD(arg0, f32 *, 8) = (f32) -((temp_f9 * temp_f1) - M2C_FIELD(arg0, f32 *, 8));
    M2C_FIELD(arg0, f32 *, 0xC) = (f32) (-temp_f29 * temp_f31);
    M2C_FIELD(arg0, f32 *, 0x10) = (f32) (temp_f28 * temp_f1);
    M2C_FIELD(arg0, f32 *, 0x10) = (f32) -((temp_f8 * temp_f31) - M2C_FIELD(arg0, f32 *, 0x10));
    M2C_FIELD(arg0, f32 *, 0x14) = (f32) (temp_f27 * temp_f1);
    M2C_FIELD(arg0, f32 *, 0x14) = (f32) ((temp_f9 * temp_f31) + M2C_FIELD(arg0, f32 *, 0x14));
    M2C_FIELD(arg0, f32 *, 0x18) = temp_f30;
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) (-temp_f27 * temp_f29);
    M2C_FIELD(arg0, f32 *, 0x20) = (f32) (temp_f28 * temp_f29);
    if (arg2 != NULL) {
        M2C_FIELD(arg0, f32 *, 0x24) = (f32) M2C_FIELD(arg2, f32 *, 0);
        M2C_FIELD(arg0, f32 *, 0x28) = (f32) M2C_FIELD(arg2, f32 *, 4);
        M2C_FIELD(arg0, f32 *, 0x2C) = (f32) M2C_FIELD(arg2, f32 *, 8);
        return;
    }
    M2C_FIELD(arg0, f32 *, 0x24) = (f32) lbl_80386CD0;
    M2C_FIELD(arg0, f32 *, 0x28) = (f32) lbl_80386CD0;
    M2C_FIELD(arg0, f32 *, 0x2C) = (f32) lbl_80386CD0;
}

/* extern */

/* extern */

void fn_80013B7C(void *arg0, void *arg1, void *arg2) {
    f32 temp_f9;
    f32 temp_f1;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f10;

    temp_f27 = fn_8015F068(M2C_FIELD(arg1, s16 *, 0));
    temp_f28 = fn_8015EFD0(M2C_FIELD(arg1, s16 *, 0));
    temp_f29 = fn_8015F068(M2C_FIELD(arg1, s16 *, 2));
    temp_f30 = fn_8015EFD0(M2C_FIELD(arg1, s16 *, 2));
    temp_f31 = fn_8015F068(M2C_FIELD(arg1, s16 *, 4));
    temp_f1 = fn_8015EFD0(M2C_FIELD(arg1, s16 *, 4));
    M2C_FIELD(arg0, f32 *, 0) = (f32) (temp_f30 * temp_f1);
    temp_f9 = temp_f27 * temp_f29;
    temp_f10 = temp_f27 * temp_f30;
    M2C_FIELD(arg0, f32 *, 0) = (f32) ((temp_f9 * temp_f31) + M2C_FIELD(arg0, f32 *, 0));
    M2C_FIELD(arg0, f32 *, 4) = (f32) (temp_f28 * temp_f31);
    M2C_FIELD(arg0, f32 *, 8) = (f32) (-temp_f29 * temp_f1);
    M2C_FIELD(arg0, f32 *, 8) = (f32) ((temp_f10 * temp_f31) + M2C_FIELD(arg0, f32 *, 8));
    M2C_FIELD(arg0, f32 *, 0xC) = (f32) (-temp_f30 * temp_f31);
    M2C_FIELD(arg0, f32 *, 0xC) = (f32) ((temp_f9 * temp_f1) + M2C_FIELD(arg0, f32 *, 0xC));
    M2C_FIELD(arg0, f32 *, 0x10) = (f32) (temp_f28 * temp_f1);
    M2C_FIELD(arg0, f32 *, 0x14) = (f32) (temp_f29 * temp_f31);
    M2C_FIELD(arg0, f32 *, 0x14) = (f32) ((temp_f10 * temp_f1) + M2C_FIELD(arg0, f32 *, 0x14));
    M2C_FIELD(arg0, f32 *, 0x18) = (f32) (temp_f28 * temp_f29);
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) -temp_f27;
    M2C_FIELD(arg0, f32 *, 0x20) = (f32) (temp_f28 * temp_f30);
    if (arg2 != NULL) {
        M2C_FIELD(arg0, f32 *, 0x24) = (f32) M2C_FIELD(arg2, f32 *, 0);
        M2C_FIELD(arg0, f32 *, 0x28) = (f32) M2C_FIELD(arg2, f32 *, 4);
        M2C_FIELD(arg0, f32 *, 0x2C) = (f32) M2C_FIELD(arg2, f32 *, 8);
        return;
    }
    M2C_FIELD(arg0, f32 *, 0x24) = (f32) lbl_80386CD0;
    M2C_FIELD(arg0, f32 *, 0x28) = (f32) lbl_80386CD0;
    M2C_FIELD(arg0, f32 *, 0x2C) = (f32) lbl_80386CD0;
}

/* extern */

/* extern */

void fn_80013D0C(void *arg0, void *arg1, void *arg2) {
    f32 temp_f1;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f7;
    f32 temp_f8;

    temp_f30 = fn_8015F068(M2C_FIELD(arg1, s16 *, 0));
    temp_f31 = fn_8015EFD0(M2C_FIELD(arg1, s16 *, 0));
    temp_f27 = fn_8015F068(M2C_FIELD(arg1, s16 *, 2));
    temp_f28 = fn_8015EFD0(M2C_FIELD(arg1, s16 *, 2));
    temp_f29 = fn_8015F068(M2C_FIELD(arg1, s16 *, 4));
    temp_f1 = fn_8015EFD0(M2C_FIELD(arg1, s16 *, 4));
    M2C_FIELD(arg0, f32 *, 0) = (f32) (temp_f28 * temp_f1);
    temp_f8 = temp_f28 * temp_f29;
    M2C_FIELD(arg0, f32 *, 4) = (f32) (temp_f30 * temp_f27);
    M2C_FIELD(arg0, f32 *, 4) = (f32) ((temp_f31 * temp_f8) + M2C_FIELD(arg0, f32 *, 4));
    temp_f7 = temp_f27 * temp_f29;
    M2C_FIELD(arg0, f32 *, 8) = (f32) (-temp_f31 * temp_f27);
    M2C_FIELD(arg0, f32 *, 8) = (f32) ((temp_f30 * temp_f8) + M2C_FIELD(arg0, f32 *, 8));
    M2C_FIELD(arg0, f32 *, 0xC) = (f32) -temp_f29;
    M2C_FIELD(arg0, f32 *, 0x10) = (f32) (temp_f31 * temp_f1);
    M2C_FIELD(arg0, f32 *, 0x14) = (f32) (temp_f30 * temp_f1);
    M2C_FIELD(arg0, f32 *, 0x18) = (f32) (temp_f27 * temp_f1);
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) (-temp_f30 * temp_f28);
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) ((temp_f31 * temp_f7) + M2C_FIELD(arg0, f32 *, 0x1C));
    M2C_FIELD(arg0, f32 *, 0x20) = (f32) (temp_f31 * temp_f28);
    M2C_FIELD(arg0, f32 *, 0x20) = (f32) ((temp_f30 * temp_f7) + M2C_FIELD(arg0, f32 *, 0x20));
    if (arg2 != NULL) {
        M2C_FIELD(arg0, f32 *, 0x24) = (f32) M2C_FIELD(arg2, f32 *, 0);
        M2C_FIELD(arg0, f32 *, 0x28) = (f32) M2C_FIELD(arg2, f32 *, 4);
        M2C_FIELD(arg0, f32 *, 0x2C) = (f32) M2C_FIELD(arg2, f32 *, 8);
        return;
    }
    M2C_FIELD(arg0, f32 *, 0x24) = (f32) lbl_80386CD0;
    M2C_FIELD(arg0, f32 *, 0x28) = (f32) lbl_80386CD0;
    M2C_FIELD(arg0, f32 *, 0x2C) = (f32) lbl_80386CD0;
}

/* extern */

/* extern */

void fn_80013E9C(void *arg0, void *arg1, void *arg2) {
    f32 temp_f1;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f8;
    f32 temp_f9;

    temp_f27 = fn_8015F068(M2C_FIELD(arg1, s16 *, 0));
    temp_f28 = fn_8015EFD0(M2C_FIELD(arg1, s16 *, 0));
    temp_f29 = fn_8015F068(M2C_FIELD(arg1, s16 *, 2));
    temp_f30 = fn_8015EFD0(M2C_FIELD(arg1, s16 *, 2));
    temp_f31 = fn_8015F068(M2C_FIELD(arg1, s16 *, 4));
    temp_f1 = fn_8015EFD0(M2C_FIELD(arg1, s16 *, 4));
    temp_f2 = -temp_f28;
    temp_f8 = temp_f27 * temp_f29;
    M2C_FIELD(arg0, f32 *, 0) = (f32) (temp_f30 * temp_f1);
    temp_f9 = temp_f27 * temp_f30;
    M2C_FIELD(arg0, f32 *, 0) = (f32) -((temp_f8 * temp_f31) - M2C_FIELD(arg0, f32 *, 0));
    M2C_FIELD(arg0, f32 *, 4) = (f32) (temp_f30 * temp_f31);
    M2C_FIELD(arg0, f32 *, 4) = (f32) ((temp_f8 * temp_f1) + M2C_FIELD(arg0, f32 *, 4));
    M2C_FIELD(arg0, f32 *, 8) = (f32) (temp_f2 * temp_f29);
    M2C_FIELD(arg0, f32 *, 0xC) = (f32) (temp_f2 * temp_f31);
    M2C_FIELD(arg0, f32 *, 0x10) = (f32) (temp_f28 * temp_f1);
    M2C_FIELD(arg0, f32 *, 0x14) = temp_f27;
    M2C_FIELD(arg0, f32 *, 0x18) = (f32) (temp_f29 * temp_f1);
    M2C_FIELD(arg0, f32 *, 0x18) = (f32) ((temp_f9 * temp_f31) + M2C_FIELD(arg0, f32 *, 0x18));
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) (temp_f29 * temp_f31);
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) -((temp_f9 * temp_f1) - M2C_FIELD(arg0, f32 *, 0x1C));
    M2C_FIELD(arg0, f32 *, 0x20) = (f32) (temp_f28 * temp_f30);
    if (arg2 != NULL) {
        M2C_FIELD(arg0, f32 *, 0x24) = (f32) M2C_FIELD(arg2, f32 *, 0);
        M2C_FIELD(arg0, f32 *, 0x28) = (f32) M2C_FIELD(arg2, f32 *, 4);
        M2C_FIELD(arg0, f32 *, 0x2C) = (f32) M2C_FIELD(arg2, f32 *, 8);
        return;
    }
    M2C_FIELD(arg0, f32 *, 0x24) = (f32) lbl_80386CD0;
    M2C_FIELD(arg0, f32 *, 0x28) = (f32) lbl_80386CD0;
    M2C_FIELD(arg0, f32 *, 0x2C) = (f32) lbl_80386CD0;
}

/* extern */

/* extern */

void fn_80014024(void *arg0, void *arg1, void *arg2) {
    f32 temp_f1;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f6;
    f32 temp_f7;

    temp_f31 = fn_8015F068(M2C_FIELD(arg1, s16 *, 0));
    temp_f27 = fn_8015EFD0(M2C_FIELD(arg1, s16 *, 0));
    temp_f28 = fn_8015F068(M2C_FIELD(arg1, s16 *, 2));
    temp_f29 = fn_8015EFD0(M2C_FIELD(arg1, s16 *, 2));
    temp_f30 = fn_8015F068(M2C_FIELD(arg1, s16 *, 4));
    temp_f1 = fn_8015EFD0(M2C_FIELD(arg1, s16 *, 4));
    M2C_FIELD(arg0, f32 *, 0) = (f32) (temp_f29 * temp_f1);
    M2C_FIELD(arg0, f32 *, 4) = temp_f30;
    temp_f7 = temp_f29 * temp_f30;
    M2C_FIELD(arg0, f32 *, 8) = (f32) (-temp_f28 * temp_f1);
    temp_f6 = temp_f28 * temp_f30;
    M2C_FIELD(arg0, f32 *, 0xC) = (f32) (temp_f31 * temp_f28);
    M2C_FIELD(arg0, f32 *, 0xC) = (f32) -((temp_f27 * temp_f7) - M2C_FIELD(arg0, f32 *, 0xC));
    M2C_FIELD(arg0, f32 *, 0x10) = (f32) (temp_f27 * temp_f1);
    M2C_FIELD(arg0, f32 *, 0x14) = (f32) (temp_f31 * temp_f29);
    M2C_FIELD(arg0, f32 *, 0x14) = (f32) ((temp_f27 * temp_f6) + M2C_FIELD(arg0, f32 *, 0x14));
    M2C_FIELD(arg0, f32 *, 0x18) = (f32) (temp_f27 * temp_f28);
    M2C_FIELD(arg0, f32 *, 0x18) = (f32) ((temp_f31 * temp_f7) + M2C_FIELD(arg0, f32 *, 0x18));
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) (-temp_f31 * temp_f1);
    M2C_FIELD(arg0, f32 *, 0x20) = (f32) (temp_f27 * temp_f29);
    M2C_FIELD(arg0, f32 *, 0x20) = (f32) -((temp_f31 * temp_f6) - M2C_FIELD(arg0, f32 *, 0x20));
    if (arg2 != NULL) {
        M2C_FIELD(arg0, f32 *, 0x24) = (f32) M2C_FIELD(arg2, f32 *, 0);
        M2C_FIELD(arg0, f32 *, 0x28) = (f32) M2C_FIELD(arg2, f32 *, 4);
        M2C_FIELD(arg0, f32 *, 0x2C) = (f32) M2C_FIELD(arg2, f32 *, 8);
        return;
    }
    M2C_FIELD(arg0, f32 *, 0x24) = (f32) lbl_80386CD0;
    M2C_FIELD(arg0, f32 *, 0x28) = (f32) lbl_80386CD0;
    M2C_FIELD(arg0, f32 *, 0x2C) = (f32) lbl_80386CD0;
}

/* extern */

/* extern */

void fn_800141B0(void *arg0, void *arg1, void *arg2) {
    f32 temp_f1;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f7;
    f32 temp_f8;

    temp_f27 = fn_8015F068(M2C_FIELD(arg1, s16 *, 0));
    temp_f28 = fn_8015EFD0(M2C_FIELD(arg1, s16 *, 0));
    temp_f29 = fn_8015F068(M2C_FIELD(arg1, s16 *, 2));
    temp_f30 = fn_8015EFD0(M2C_FIELD(arg1, s16 *, 2));
    temp_f31 = fn_8015F068(M2C_FIELD(arg1, s16 *, 4));
    temp_f1 = fn_8015EFD0(M2C_FIELD(arg1, s16 *, 4));
    M2C_FIELD(arg0, f32 *, 0) = (f32) (temp_f30 * temp_f1);
    M2C_FIELD(arg0, f32 *, 4) = (f32) (temp_f30 * temp_f31);
    temp_f7 = temp_f27 * temp_f29;
    M2C_FIELD(arg0, f32 *, 8) = (f32) -temp_f29;
    M2C_FIELD(arg0, f32 *, 0xC) = (f32) (-temp_f28 * temp_f31);
    temp_f8 = temp_f28 * temp_f29;
    M2C_FIELD(arg0, f32 *, 0xC) = (f32) ((temp_f7 * temp_f1) + M2C_FIELD(arg0, f32 *, 0xC));
    M2C_FIELD(arg0, f32 *, 0x10) = (f32) (temp_f28 * temp_f1);
    M2C_FIELD(arg0, f32 *, 0x10) = (f32) ((temp_f7 * temp_f31) + M2C_FIELD(arg0, f32 *, 0x10));
    M2C_FIELD(arg0, f32 *, 0x14) = (f32) (temp_f27 * temp_f30);
    M2C_FIELD(arg0, f32 *, 0x18) = (f32) (temp_f27 * temp_f31);
    M2C_FIELD(arg0, f32 *, 0x18) = (f32) ((temp_f8 * temp_f1) + M2C_FIELD(arg0, f32 *, 0x18));
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) (-temp_f27 * temp_f1);
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) ((temp_f8 * temp_f31) + M2C_FIELD(arg0, f32 *, 0x1C));
    M2C_FIELD(arg0, f32 *, 0x20) = (f32) (temp_f28 * temp_f30);
    if (arg2 != NULL) {
        M2C_FIELD(arg0, f32 *, 0x24) = (f32) M2C_FIELD(arg2, f32 *, 0);
        M2C_FIELD(arg0, f32 *, 0x28) = (f32) M2C_FIELD(arg2, f32 *, 4);
        M2C_FIELD(arg0, f32 *, 0x2C) = (f32) M2C_FIELD(arg2, f32 *, 8);
        return;
    }
    M2C_FIELD(arg0, f32 *, 0x24) = (f32) lbl_80386CD0;
    M2C_FIELD(arg0, f32 *, 0x28) = (f32) lbl_80386CD0;
    M2C_FIELD(arg0, f32 *, 0x2C) = (f32) lbl_80386CD0;
}
