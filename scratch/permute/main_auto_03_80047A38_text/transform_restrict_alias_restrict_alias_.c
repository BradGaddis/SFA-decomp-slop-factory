#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2D20;
extern f32 lbl_80385B08;
extern const f32 lbl_803876A8;
extern const f32 lbl_803876C4;
extern const f32 lbl_803876E0;
extern f32 lbl_80387710;
extern f32 lbl_80387714;
extern const f32 lbl_80387718;
extern const f32 lbl_8038771C;
extern const f32 lbl_80387720;
extern const f32 lbl_80387724;
extern f32 lbl_80387728;
extern f32 lbl_8038772C;
extern f32 lbl_80387730;
extern const f32 lbl_80387734;
extern const f32 lbl_80387738;
extern const f32 lbl_8038773C;
extern const f32 lbl_80387740;
extern const f32 lbl_80387744;
extern f32 lbl_80387748;
extern f32 lbl_8038774C;

void fn_80047A38(void * __restrict arg0) {
    void *self = arg0;
    f32 temp_f0;

    M2C_FIELD(self, s8 *, 0x12C) = 1;
    M2C_FIELD(self, s8 *, 0x12D) = 1;
    M2C_FIELD(self, s8 *, 0x12E) = 1;
    M2C_FIELD(self, s8 *, 0x12F) = 0;
    M2C_FIELD(self, s8 *, 0x130) = 0;
    M2C_FIELD(self, s8 *, 0x131) = 0;
    M2C_FIELD(self, f32 *, 0x13C) = (f32) lbl_803876A8;
    temp_f0 = lbl_803876C4 * lbl_80385B08;
    M2C_FIELD(self, f32 *, 0x148) = temp_f0;
    M2C_FIELD(self, f32 *, 0x144) = temp_f0;
    M2C_FIELD(self, f32 *, 0x14C) = (f32) lbl_803876A8;
    M2C_FIELD(self, f32 *, 0x150) = (f32) lbl_803876A8;
}

f32 fn_80047A80(void *self) {
    return M2C_FIELD(self, f32 *, 0x110) / lbl_80387710;
}

void fn_80047A90(void *self) {
    u8 temp_r0;

    M2C_FIELD(self, f32 *, 0x110) = (f32) lbl_803876A8;
    temp_r0 = M2C_FIELD(self, u8 *, 0x100);
    if ((s32) temp_r0 != 1) {
        if ((s32) temp_r0 < 1) {
            if ((s32) temp_r0 < 0) {
                return;
            }
            if ((u8) M2C_FIELD(self, u8 *, 0x154) == 2) {
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E) == 1) || ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E) == 5)) {
                    M2C_FIELD(self, f32 *, 0x114) = (f32) lbl_803876E0;
                    M2C_FIELD(self, f32 *, 0x118) = (f32) lbl_80387714;
                    M2C_FIELD(self, f32 *, 0x11C) = (f32) lbl_80387718;
                } else {
                    M2C_FIELD(self, f32 *, 0x114) = (f32) lbl_8038771C;
                    M2C_FIELD(self, f32 *, 0x118) = (f32) lbl_80387720;
                    M2C_FIELD(self, f32 *, 0x11C) = (f32) lbl_80387724;
                }
            } else if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E) == 1) || ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E) == 5)) {
                M2C_FIELD(self, f32 *, 0x114) = (f32) lbl_80387728;
                M2C_FIELD(self, f32 *, 0x118) = (f32) lbl_8038772C;
                M2C_FIELD(self, f32 *, 0x11C) = (f32) lbl_80387730;
            } else {
                M2C_FIELD(self, f32 *, 0x114) = (f32) lbl_803876A8;
                M2C_FIELD(self, f32 *, 0x118) = (f32) lbl_80387734;
                M2C_FIELD(self, f32 *, 0x11C) = (f32) lbl_80387738;
            }
            M2C_FIELD(self, f32 *, 0x120) = (f32) lbl_8038773C;
            M2C_FIELD(self, f32 *, 0x124) = (f32) lbl_80387740;
            return;
        }
        if ((s32) temp_r0 < 3) {
            M2C_FIELD(self, f32 *, 0x114) = (f32) lbl_803876A8;
            M2C_FIELD(self, f32 *, 0x118) = (f32) lbl_803876A8;
            M2C_FIELD(self, f32 *, 0x11C) = (f32) lbl_803876A8;
            M2C_FIELD(self, f32 *, 0x120) = (f32) lbl_803876A8;
            M2C_FIELD(self, f32 *, 0x124) = (f32) lbl_803876A8;
            return;
        }
        return;
    }
    if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 3) || ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 4) || ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0x12) || ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0x1F)) {
        M2C_FIELD(self, f32 *, 0x114) = (f32) lbl_803876A8;
        M2C_FIELD(self, f32 *, 0x118) = (f32) lbl_803876A8;
        M2C_FIELD(self, f32 *, 0x11C) = (f32) lbl_803876A8;
        M2C_FIELD(self, f32 *, 0x120) = (f32) lbl_803876A8;
        M2C_FIELD(self, f32 *, 0x124) = (f32) lbl_803876A8;
        return;
    }
    M2C_FIELD(self, f32 *, 0x114) = (f32) lbl_80387744;
    M2C_FIELD(self, f32 *, 0x118) = (f32) lbl_80387748;
    M2C_FIELD(self, f32 *, 0x11C) = (f32) lbl_8038774C;
    M2C_FIELD(self, f32 *, 0x120) = (f32) lbl_8038773C;
    M2C_FIELD(self, f32 *, 0x124) = (f32) lbl_80387740;
}

void fn_80047C0C(void *self, u16 *arg1) {
    *arg1 = M2C_FIELD(self, u16 *, 0x10C);
}

void fn_80047C18(void *self, s32 arg1) {
    M2C_FIELD(self, s32 *, 0x34) = arg1;
    M2C_FIELD(self, s32 *, 0x2AC) = 0;
}

void fn_80047C28(void *self) {
    M2C_FIELD(&lbl_802A2D20, s8 *, 3) = (s8) M2C_FIELD(self, s32 *, 0x208);
    M2C_FIELD(&lbl_802A2D20, u8 *, 4) = (u8) M2C_FIELD(self, u8 *, 0xE7);
    M2C_FIELD(&lbl_802A2D20, s16 *, 6) = (s16) M2C_FIELD(self, s16 *, 0x264);
    M2C_FIELD(&lbl_802A2D20, s16 *, 8) = (s16) M2C_FIELD(self, s16 *, 0x266);
    M2C_FIELD(&lbl_802A2D20, s16 *, 0xA) = (s16) M2C_FIELD(self, s16 *, 0x268);
    M2C_FIELD(&lbl_802A2D20, s8 *, 2) = 1;
}

void fn_80047C64(void *self) {
    s16 temp_r4;
    s16 temp_r4_2;
    s16 var_r0_2;
    s16 var_r4;
    s16 var_r5;
    s16 var_r6;
    s16 var_r6_2;
    s16 var_r6_3;
    u8 temp_r5;
    u8 var_r0;
    void *temp_r7;

    if ((u8) M2C_FIELD(&lbl_802A2D20, u8 *, 2) != 0) {
        var_r0 = 9;
        M2C_FIELD(self, s32 *, 0x208) = (s32) M2C_FIELD(&lbl_802A2D20, u8 *, 3);
        if ((s32) M2C_FIELD(&lbl_802A2D20, u8 *, 4) <= 9) {
            var_r0 = M2C_FIELD(&lbl_802A2D20, u8 *, 4);
        }
        M2C_FIELD(self, u8 *, 0xE7) = var_r0;
        temp_r7 = M2C_FIELD(self, void **, 0xF0);
        if (temp_r7 != NULL) {
            temp_r5 = M2C_FIELD(self, u8 *, 0xE7);
            M2C_FIELD(temp_r7, u8 *, 0xE7) = temp_r5;
            M2C_FIELD(((u8 *)&lbl_802A2B60 + (M2C_FIELD(self, u8 *, 0xE6) * 0x48)), u8 *, 0xB) = temp_r5;
        }
        var_r5 = 0;
        M2C_FIELD(self, s16 *, 0x264) = (s16) M2C_FIELD(&lbl_802A2D20, s16 *, 6);
        M2C_FIELD(self, s16 *, 0x266) = (s16) M2C_FIELD(&lbl_802A2D20, s16 *, 8);
        M2C_FIELD(self, s16 *, 0x268) = (s16) M2C_FIELD(&lbl_802A2D20, s16 *, 0xA);
        if ((u8) M2C_FIELD(self, u8 *, 0x261) != 0) {
            var_r5 = 1;
        } else if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) >= 6U) {
            if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
                var_r5 = 1;
            } else if ((u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0xA8) == 0) {
                var_r5 = 1;
            }
        }
        temp_r4 = M2C_FIELD(self, s16 *, 0x264);
        var_r6 = M2C_FIELD(self, s16 *, 0x26A);
        if ((s32) (temp_r4 & ~(temp_r4 >> 0x1F)) > var_r6) {

        } else {
            var_r6 = temp_r4 & ~(temp_r4 >> 0x1F);
        }
        M2C_FIELD(self, s16 *, 0x264) = var_r6;
        temp_r4_2 = M2C_FIELD(self, s16 *, 0x266);
        var_r6_2 = M2C_FIELD(self, s16 *, 0x26C);
        if ((s32) (temp_r4_2 & ~(temp_r4_2 >> 0x1F)) > var_r6_2) {

        } else {
            var_r6_2 = temp_r4_2 & ~(temp_r4_2 >> 0x1F);
        }
        M2C_FIELD(self, s16 *, 0x266) = var_r6_2;
        var_r4 = M2C_FIELD(self, s16 *, 0x268);
        var_r0_2 = var_r4;
        if (var_r5 > var_r4) {
            var_r0_2 = var_r5;
        }
        var_r6_3 = M2C_FIELD(self, s16 *, 0x26E);
        if (var_r0_2 > var_r6_3) {

        } else {
            if (var_r5 > var_r4) {
                var_r4 = var_r5;
            }
            var_r6_3 = var_r4;
        }
        M2C_FIELD(self, s16 *, 0x268) = var_r6_3;
        M2C_FIELD(self, s16 *, 0xEA) = (s16) M2C_FIELD(self, s16 *, 0x268);
        M2C_FIELD(self, s16 *, 0xEC) = (s16) M2C_FIELD(self, s16 *, 0x26E);
        M2C_FIELD(self, s8 *, 0x159) = (s8) (M2C_FIELD(self, s16 *, 0x264) <= 0);
        M2C_FIELD(self, s8 *, 0x15A) = (s8) (M2C_FIELD(self, s16 *, 0x266) <= 0);
    }
}
