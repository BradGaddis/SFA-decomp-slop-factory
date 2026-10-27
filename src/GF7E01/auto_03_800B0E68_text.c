#include "types.h"

extern void *__restrict lbl_80386070;

void fn_800B0E68(s8 arg0) {
    M2C_FIELD(lbl_80386070, s8 *, 0xEB) = arg0;
}

void fn_800B0E74(s32 arg0) {
    if ((void *) lbl_80386070 != NULL) {
        M2C_FIELD(lbl_80386070, s32 *, 0x214) = arg0;
    }
}

void fn_800B0E88(s32 arg0) {
    if ((void *) lbl_80386070 != NULL) {
        M2C_FIELD(lbl_80386070, s32 *, 0x210) = arg0;
    }
}

void fn_800B0E9C(s32 arg0) {
    if ((void *) lbl_80386070 != NULL) {
        M2C_FIELD(lbl_80386070, s32 *, 0x20C) = arg0;
    }
}

void fn_800B0EB0(s32 arg0) {
    if ((void *) lbl_80386070 != NULL) {
        M2C_FIELD(lbl_80386070, s32 *, 0x208) = arg0;
    }
}

void fn_800B0EC4(s32 arg0) {
    if ((void *) lbl_80386070 != NULL) {
        M2C_FIELD(lbl_80386070, s32 *, 0x204) = arg0;
    }
}

void fn_800B0ED8(s32 arg0) {
    if ((void *) lbl_80386070 != NULL) {
        M2C_FIELD(lbl_80386070, s32 *, 0x15C) = arg0;
    }
}

void fn_800B0EEC(s8 arg0) {
    if ((void *) lbl_80386070 != NULL) {
        M2C_FIELD(lbl_80386070, s8 *, 0xE9) = arg0;
    }
}

void fn_800B0F00(s8 arg0) {
    if ((void *) lbl_80386070 != NULL) {
        M2C_FIELD(lbl_80386070, s8 *, 0xE7) = arg0;
    }
}

void fn_800B0F14(void *__restrict arg0, void *__restrict arg1, s32 *arg2) {
    if ((void *) lbl_80386070 != NULL) {
        if (arg0 != NULL) {
            M2C_FIELD(arg0, f32 *, 0) = (f32) M2C_FIELD(lbl_80386070, f32 *, 0x50);
            M2C_FIELD(arg0, f32 *, 4) = (f32) M2C_FIELD(lbl_80386070, f32 *, 0x54);
            M2C_FIELD(arg0, f32 *, 8) = (f32) M2C_FIELD(lbl_80386070, f32 *, 0x58);
        }
        if (arg1 != NULL) {
            M2C_FIELD(arg1, s32 *, 0) = (s32) M2C_FIELD(lbl_80386070, s32 *, 0x80);
            M2C_FIELD(arg1, s32 *, 4) = (s32) M2C_FIELD(lbl_80386070, s32 *, 0x84);
            M2C_FIELD(arg1, s32 *, 8) = (s32) M2C_FIELD(lbl_80386070, s32 *, 0x88);
        }
        if (arg2 != NULL) {
            *arg2 = M2C_FIELD(lbl_80386070, s32 *, 0x90);
        }
    }
}

void fn_800B0F7C(s8 arg0) {
    if ((void *) lbl_80386070 != NULL) {
        M2C_FIELD(lbl_80386070, s8 *, 0xE5) = arg0;
    }
}

void fn_800B0F90(s32 arg0) {
    if ((void *) lbl_80386070 != NULL) {
        M2C_FIELD(lbl_80386070, s32 *, 0x1C4) = arg0;
    }
}
