#include "types.h"

extern s32 lbl_80385AFC;

void fn_8007E714(void *arg0, void *arg1) {
    s32 temp_r4;
    s32 temp_r5;
    u8 temp_r0;

    M2C_FIELD(arg0, s8 *, 0x11D) = 0;
    if (M2C_FIELD(arg0, s16 *, 0x12C) <= 0) {
        M2C_FIELD(arg0, s16 *, 0x12C) = 0;
        M2C_FIELD(arg0, u8 *, 0x12B) = 0U;
        temp_r5 = M2C_FIELD(arg1, s32 *, 0x10);
        if (temp_r5 & 0x40) {
            M2C_FIELD(arg0, s16 *, 0x12C) = 0xF00;
            M2C_FIELD(arg0, u8 *, 0x12B) = 1U;
        } else if (temp_r5 & 0x10000) {
            M2C_FIELD(arg0, s16 *, 0x12C) = 0xF00;
            M2C_FIELD(arg0, u8 *, 0x12B) = 2U;
        } else if (temp_r5 & 0x20000) {
            M2C_FIELD(arg0, s16 *, 0x12C) = 0xF00;
            M2C_FIELD(arg0, u8 *, 0x12B) = 3U;
        }
    }
    temp_r0 = M2C_FIELD(arg0, u8 *, 0x12B);
    switch ((s8) temp_r0) {                         /* irregular */
    case 1:
        if (M2C_FIELD(arg1, s32 *, 8) & 0x40) {
            temp_r4 = M2C_FIELD(arg1, s32 *, 0x10);
            if (temp_r4 & 0x10000) {
                M2C_FIELD(arg0, s16 *, 0x12C) = 0;
                M2C_FIELD(arg0, s8 *, 0x11D) = -1;
                return;
            }
            if (temp_r4 & 0x20000) {
                M2C_FIELD(arg0, s16 *, 0x12C) = 0;
                M2C_FIELD(arg0, s8 *, 0x11D) = 1;
                return;
            }
            M2C_FIELD(arg0, s16 *, 0x12C) = (s16) (M2C_FIELD(arg0, s16 *, 0x12C) - lbl_80385AFC);
            return;
        }
        M2C_FIELD(arg0, s16 *, 0x12C) = 0;
        M2C_FIELD(arg0, u8 *, 0x12B) = 0U;
        return;
    case 2:
        if (M2C_FIELD(arg1, s32 *, 8) & 0x10000) {
            if (M2C_FIELD(arg1, s32 *, 0x10) & 0x40) {
                M2C_FIELD(arg0, s16 *, 0x12C) = 0;
                M2C_FIELD(arg0, s8 *, 0x11D) = -1;
                return;
            }
            M2C_FIELD(arg0, s16 *, 0x12C) = (s16) (M2C_FIELD(arg0, s16 *, 0x12C) - lbl_80385AFC);
            return;
        }
        M2C_FIELD(arg0, s16 *, 0x12C) = 0;
        M2C_FIELD(arg0, u8 *, 0x12B) = 0U;
        return;
    case 3:
        if (M2C_FIELD(arg1, s32 *, 8) & 0x20000) {
            if (M2C_FIELD(arg1, s32 *, 0x10) & 0x40) {
                M2C_FIELD(arg0, s16 *, 0x12C) = 0;
                M2C_FIELD(arg0, s8 *, 0x11D) = 1;
                return;
            }
            M2C_FIELD(arg0, s16 *, 0x12C) = (s16) (M2C_FIELD(arg0, s16 *, 0x12C) - lbl_80385AFC);
            return;
        }
        M2C_FIELD(arg0, s16 *, 0x12C) = 0;
        M2C_FIELD(arg0, u8 *, 0x12B) = 0U;
        return;
    }
}

void fn_8007E8BC(void *arg0, void *arg1) {
    s16 temp_r0;
    s32 temp_r8;

    M2C_FIELD(arg0, s8 *, 0x10D) = 0;
    M2C_FIELD(arg0, s8 *, 0x10F) = 0;
    temp_r0 = M2C_FIELD(arg1, s16 *, 0x70);
    temp_r8 = temp_r0 - M2C_FIELD(arg0, u8 *, 0x12A);
    if ((s8) M2C_FIELD(arg0, u8 *, 0x200) == 0) {
        M2C_FIELD(arg0, u8 *, 0x10C) = 0U;
        M2C_FIELD(arg0, u8 *, 0x110) = 0U;
        M2C_FIELD(arg0, s8 *, 0x10F) = 0;
        if (M2C_FIELD(arg1, s32 *, 0xC) & 0x02000000) {
            M2C_FIELD(arg0, u8 *, 0x10E) = 1U;
        }
        if (M2C_FIELD(arg1, s32 *, 8) & 0x20) {
            M2C_FIELD(arg0, u8 *, 0x110) = 1U;
            M2C_FIELD(arg0, u8 *, 0x10C) = 1U;
        } else {
            M2C_FIELD(arg0, s8 *, 0x10F) = 1;
            if ((M2C_FIELD(arg1, s32 *, 8) & 0x02000000) && ((s8) M2C_FIELD(arg0, u8 *, 0x10E) != 0)) {
                M2C_FIELD(arg0, s8 *, 0x10D) = 1;
                M2C_FIELD(arg0, u8 *, 0x10C) = 1U;
            }
        }
    } else {
        if ((s8) M2C_FIELD(arg0, u8 *, 0x10E) == 0) {
            if (temp_r8 > 8) {
                M2C_FIELD(arg0, u8 *, 0x10E) = 1U;
                M2C_FIELD(arg0, s8 *, 0x10D) = 1;
                M2C_FIELD(arg0, u8 *, 0x10C) = 1U;
            }
        } else if ((temp_r8 < 0) || (temp_r0 < 8)) {
            M2C_FIELD(arg0, u8 *, 0x10E) = 0U;
            M2C_FIELD(arg0, s8 *, 0x10F) = 1;
            M2C_FIELD(arg0, u8 *, 0x10C) = 0U;
        }
        if (((s8) M2C_FIELD(arg0, u8 *, 0x200) == 6) || ((s8) M2C_FIELD(arg0, u8 *, 0x200) == 6)) {
            if (M2C_FIELD(arg1, s32 *, 8) & 0x02000000) {
                M2C_FIELD(arg0, u8 *, 0x10C) = 1U;
            } else {
                M2C_FIELD(arg0, u8 *, 0x10C) = 0U;
            }
        }
        M2C_FIELD(arg0, u8 *, 0x110) = (u8) M2C_FIELD(arg0, u8 *, 0x10C);
    }
    M2C_FIELD(arg0, u8 *, 0x12A) = (u8) temp_r0;
    M2C_FIELD(arg0, s8 *, 0x129) = temp_r8;
}
