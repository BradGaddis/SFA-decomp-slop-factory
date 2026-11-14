#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2D20;
extern "C" f32 lbl_80385B08;
extern "C" void *lbl_80386350;
extern "C" const f32 lbl_80389E80;
extern "C" f32 lbl_80389E84;
extern "C" const f32 lbl_80389E88;
extern "C" const f32 lbl_80389EE4;
extern "C" const f32 lbl_80389EEC;
extern "C" const f32 lbl_80389EF4;
extern "C" const f32 lbl_80389EF8;
extern "C" const f32 lbl_80389EFC;
extern "C" const f32 lbl_80389F00;
extern "C" const f32 lbl_80389F04;
extern "C" f32 lbl_80389F08;
extern "C" const f32 lbl_80389F0C;
extern "C" const f32 lbl_80389F10;
extern "C" const f32 lbl_80389F14;
extern "C" const f32 lbl_80389F18;
extern "C" const f32 lbl_80389F1C;
extern "C" const f32 lbl_80389F20;
extern "C" f32 lbl_80389F24;

extern "C" void fn_80104118(void *arg0, f32 *arg1, f32 *arg2, s32 *arg3) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f4;
    s16 var_r0;
    s32 temp_cr0_lt;
    u8 temp_r7;
    u8 temp_r8;

    var_r0 = M2C_FIELD(&lbl_802A2D20, s16 *, 0x14);
    if ((void *) lbl_80386350 != NULL) {
        if (var_r0 > 0x3E7) {
            var_r0 = 0x3E7;
        }
        if (var_r0 >= 0x64) {
            M2C_FIELD(arg0, f32 *, 0x20) = (f32) lbl_80389E88;
            M2C_FIELD(arg0, f32 *, 0x24) = (f32) lbl_80389EF8;
            M2C_FIELD(arg0, f32 *, 0x28) = (f32) lbl_80389EFC;
            *arg2 = lbl_80389F00;
            *arg1 = lbl_80389F00;
        } else keep the source, add -opt nocse so 0xA is reloaded per chain {
            M2C_FIELD(arg0, f32 *, 0x20) = (f32) lbl_80389E88;
            M2C_FIELD(arg0, f32 *, 0x24) = (f32) lbl_80389F04;
            M2C_FIELD(arg0, f32 *, 0x28) = (f32) lbl_80389EE4;
            *arg2 = lbl_80389E88;
            *arg1 = lbl_80389E88;
        } else {
            M2C_FIELD(arg0, f32 *, 0x2C) = (f32) lbl_80389E88;
            M2C_FIELD(arg0, f32 *, 0x28) = (f32) lbl_80389E88;
            M2C_FIELD(arg0, f32 *, 0x24) = (f32) lbl_80389E88;
            M2C_FIELD(arg0, f32 *, 0x20) = (f32) lbl_80389E88;
            *arg2 = lbl_80389F08;
            *arg1 = lbl_80389F08;
        }
        temp_r8 = M2C_FIELD(lbl_80386350, u8 *, 0x148);
        if (temp_r8 == 0) {
            temp_cr0_lt = var_r0 < 2;
            if (temp_cr0_lt == 0) {
                if ((temp_cr0_lt == 0) && (M2C_ERROR(/* unknown instruction: cror eq, lt, eq */), ((M2C_FIELD(&lbl_802A2D20, f32 *, 0x10) == lbl_80389E88) != 0))) {
                    if ((u8) M2C_FIELD(lbl_80386350, u8 *, 0x149) == 0) {
                        M2C_FIELD(lbl_80386350, s32 *, 0x178) = (s32) var_r0;
                        M2C_FIELD(lbl_80386350, u8 *, 0x148) = 3U;
                        M2C_FIELD(lbl_80386350, u8 *, 0x149) = 1U;
                        M2C_FIELD(lbl_80386350, f32 *, 0x14C) = (f32) lbl_80389F0C;
                        M2C_FIELD(lbl_80386350, u8 *, 0x14B) = 0U;
                        M2C_FIELD(lbl_80386350, f32 *, 0x150) = (f32) lbl_80389EEC;
                        M2C_FIELD(lbl_80386350, f32 *, 0x170) = (f32) *arg1;
                        M2C_FIELD(lbl_80386350, f32 *, 0x174) = (f32) *arg2;
                        M2C_FIELD(lbl_80386350, f32 *, 0x160) = (f32) M2C_FIELD(arg0, f32 *, 0x20);
                        M2C_FIELD(lbl_80386350, f32 *, 0x164) = (f32) M2C_FIELD(arg0, f32 *, 0x24);
                        M2C_FIELD(lbl_80386350, f32 *, 0x168) = (f32) M2C_FIELD(arg0, f32 *, 0x28);
                        M2C_FIELD(lbl_80386350, f32 *, 0x16C) = (f32) M2C_FIELD(arg0, f32 *, 0x2C);
                    }
                } else if ((var_r0 % 50) == 0) {
                    if ((u8) M2C_FIELD(lbl_80386350, u8 *, 0x149) == 0) {
                        M2C_FIELD(lbl_80386350, s32 *, 0x178) = (s32) var_r0;
                        M2C_FIELD(lbl_80386350, u8 *, 0x148) = 2U;
                        M2C_FIELD(lbl_80386350, u8 *, 0x149) = 1U;
                        M2C_FIELD(lbl_80386350, f32 *, 0x14C) = (f32) lbl_80389EF4;
                        M2C_FIELD(lbl_80386350, f32 *, 0x16C) = (f32) M2C_FIELD(arg0, f32 *, 0x2C);
                        if (var_r0 < 0x63) {
                            M2C_FIELD(lbl_80386350, f32 *, 0x154) = (f32) lbl_80389E88;
                        } else {
                            M2C_FIELD(lbl_80386350, f32 *, 0x154) = (f32) lbl_80389F00;
                        }
                    }
                } else if ((var_r0 % 10) == 0) {
                    if ((u8) M2C_FIELD(lbl_80386350, u8 *, 0x149) == 0) {
                        M2C_FIELD(lbl_80386350, s32 *, 0x178) = (s32) var_r0;
                        M2C_FIELD(lbl_80386350, u8 *, 0x148) = 1U;
                        M2C_FIELD(lbl_80386350, u8 *, 0x149) = 1U;
                        M2C_FIELD(lbl_80386350, f32 *, 0x14C) = (f32) lbl_80389EF4;
                        M2C_FIELD(lbl_80386350, f32 *, 0x16C) = (f32) M2C_FIELD(arg0, f32 *, 0x2C);
                        if (var_r0 < 0x63) {
                            M2C_FIELD(lbl_80386350, f32 *, 0x154) = (f32) lbl_80389E88;
                        } else {
                            M2C_FIELD(lbl_80386350, f32 *, 0x154) = (f32) lbl_80389F00;
                        }
                    }
                } else {
                    M2C_FIELD(lbl_80386350, u8 *, 0x149) = 0U;
                }
            }
        } else if ((temp_r8 == 3) && (M2C_FIELD(&lbl_802A2D20, f32 *, 0x10) > lbl_80389E88)) {
            M2C_FIELD(lbl_80386350, u8 *, 0x148) = 0U;
            M2C_FIELD(lbl_80386350, u8 *, 0x14B) = 1U;
            M2C_FIELD(arg0, f32 *, 0x2C) = (f32) (M2C_FIELD(lbl_80386350, f32 *, 0x16C) * (f32) M2C_FIELD(lbl_80386350, u8 *, 0x14B));
        }
        temp_r7 = M2C_FIELD(lbl_80386350, u8 *, 0x148);
        if ((s32) temp_r7 != 2) {
            if ((s32) temp_r7 < 2) {
                if ((s32) temp_r7 != 0) {
                    if ((s32) temp_r7 < 0) {
                        return;
                    }
                    M2C_FIELD(lbl_80386350, f32 *, 0x14C) = (f32) (M2C_FIELD(lbl_80386350, f32 *, 0x14C) - lbl_80385B08);
                    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                    if (M2C_FIELD(lbl_80386350, f32 *, 0x14C) == lbl_80389E84) {
                        M2C_FIELD(lbl_80386350, f32 *, 0x14C) = (f32) lbl_80389E84;
                        M2C_FIELD(lbl_80386350, u8 *, 0x148) = 0U;
                        M2C_FIELD(arg0, f32 *, 0x2C) = (f32) M2C_FIELD(lbl_80386350, f32 *, 0x16C);
                    }
                    *arg3 = M2C_FIELD(lbl_80386350, s32 *, 0x178);
                    temp_f3 = M2C_FIELD(lbl_80386350, f32 *, 0x154);
                    temp_f0 = ((lbl_80389F14 - temp_f3) * M2C_FIELD(lbl_80386350, f32 *, 0x14C)) + temp_f3;
                    *arg2 = temp_f0;
                    *arg1 = temp_f0;
                    M2C_FIELD(arg0, f32 *, 0x2C) = (f32) (M2C_FIELD(lbl_80386350, f32 *, 0x16C) * ((lbl_80389EF4 - M2C_FIELD(lbl_80386350, f32 *, 0x14C)) / lbl_80389EF4));
                    M2C_FIELD(arg0, s32 *, 0xC) = 0;
                    return;
                }
                if (var_r0 >= 2) {
                    *arg3 = (s32) var_r0;
                } else {
                    *arg3 = -1;
                }
                M2C_FIELD(arg0, f32 *, 0) = (f32) lbl_80389F10;
                M2C_FIELD(arg0, s32 *, 0xC) = 0;
                return;
            }
            if ((s32) temp_r7 != 4) {
                if ((s32) temp_r7 < 4) {
                    if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1)) {
                        M2C_FIELD(lbl_80386350, f32 *, 0x14C) = (f32) (M2C_FIELD(lbl_80386350, f32 *, 0x14C) - lbl_80385B08);
                        M2C_FIELD(lbl_80386350, f32 *, 0x150) = (f32) (M2C_FIELD(lbl_80386350, f32 *, 0x150) - lbl_80385B08);
                        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                        if (M2C_FIELD(lbl_80386350, f32 *, 0x14C) == lbl_80389E84) {
                            M2C_FIELD(lbl_80386350, f32 *, 0x14C) = (f32) lbl_80389F20;
                            M2C_FIELD(lbl_80386350, u8 *, 0x148) = 4U;
                            *arg3 = -1;
                            return;
                        }
                        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                        if (M2C_FIELD(lbl_80386350, f32 *, 0x150) == lbl_80389E84) {
                            if ((u8) M2C_FIELD(lbl_80386350, u8 *, 0x14B) != 0) {
                                M2C_FIELD(lbl_80386350, f32 *, 0x150) = (f32) lbl_80389EEC;
                                M2C_FIELD(lbl_80386350, u8 *, 0x14B) = 0U;
                            } else {
                                M2C_FIELD(lbl_80386350, f32 *, 0x150) = (f32) lbl_80389EE4;
                                M2C_FIELD(lbl_80386350, u8 *, 0x14B) = 1U;
                            }
                        }
                        goto block_53;
                    }
block_53:
                    *arg3 = M2C_FIELD(lbl_80386350, s32 *, 0x178);
                    *arg1 = M2C_FIELD(lbl_80386350, f32 *, 0x170);
                    *arg2 = M2C_FIELD(lbl_80386350, f32 *, 0x174);
                    M2C_FIELD(arg0, f32 *, 0x20) = (f32) M2C_FIELD(lbl_80386350, f32 *, 0x160);
                    M2C_FIELD(arg0, f32 *, 0x24) = (f32) M2C_FIELD(lbl_80386350, f32 *, 0x164);
                    M2C_FIELD(arg0, f32 *, 0x28) = (f32) M2C_FIELD(lbl_80386350, f32 *, 0x168);
                    M2C_FIELD(arg0, f32 *, 0x2C) = (f32) (M2C_FIELD(lbl_80386350, f32 *, 0x16C) * (f32) M2C_FIELD(lbl_80386350, u8 *, 0x14B));
                }
            } else {
                M2C_FIELD(lbl_80386350, f32 *, 0x14C) = (f32) (M2C_FIELD(lbl_80386350, f32 *, 0x14C) - lbl_80385B08);
                temp_f2 = M2C_FIELD(lbl_80386350, f32 *, 0x14C);
                M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                if (temp_f2 == lbl_80389E84) {
                    M2C_FIELD(lbl_80386350, f32 *, 0x14C) = (f32) lbl_80389E84;
                    M2C_FIELD(lbl_80386350, u8 *, 0x148) = 0U;
                    M2C_FIELD(arg0, f32 *, 0) = (f32) lbl_80389F10;
                    *arg3 = -1;
                    M2C_FIELD(lbl_80386350, s32 *, 0x178) = -1;
                    return;
                }
                M2C_FIELD(arg0, f32 *, 0) = (f32) (M2C_FIELD(arg0, f32 *, 0) - temp_f2);
                M2C_FIELD(arg0, f32 *, 0x20) = (f32) lbl_80389E80;
                M2C_FIELD(arg0, f32 *, 0x24) = (f32) lbl_80389F24;
                M2C_FIELD(arg0, f32 *, 0x28) = (f32) lbl_80389F24;
                M2C_FIELD(arg0, f32 *, 0x2C) = (f32) (M2C_FIELD(lbl_80386350, f32 *, 0x14C) * lbl_80389E80);
                *arg3 = M2C_FIELD(lbl_80386350, s32 *, 0x178);
            }
        } else {
            M2C_FIELD(lbl_80386350, f32 *, 0x14C) = (f32) (M2C_FIELD(lbl_80386350, f32 *, 0x14C) - lbl_80385B08);
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            if (M2C_FIELD(lbl_80386350, f32 *, 0x14C) == lbl_80389E84) {
                M2C_FIELD(lbl_80386350, f32 *, 0x14C) = (f32) lbl_80389E84;
                M2C_FIELD(lbl_80386350, u8 *, 0x148) = 0U;
                M2C_FIELD(arg0, f32 *, 0x2C) = (f32) M2C_FIELD(lbl_80386350, f32 *, 0x16C);
            }
            temp_f4 = M2C_FIELD(lbl_80386350, f32 *, 0x154);
            temp_f0_2 = ((lbl_80389F18 - temp_f4) * M2C_FIELD(lbl_80386350, f32 *, 0x14C)) + temp_f4;
            *arg2 = temp_f0_2;
            *arg1 = temp_f0_2;
            *arg3 = M2C_FIELD(lbl_80386350, s32 *, 0x178);
            temp_f0_3 = (lbl_80389EF4 - M2C_FIELD(lbl_80386350, f32 *, 0x14C)) / lbl_80389EF4;
            M2C_FIELD(arg0, f32 *, 0x2C) = (f32) (M2C_FIELD(lbl_80386350, f32 *, 0x16C) * (temp_f0_3 * temp_f0_3));
            M2C_FIELD(arg0, s32 *, 0xC) = (s32) (lbl_80389F1C * (M2C_FIELD(lbl_80386350, f32 *, 0x14C) / lbl_80389EF4));
        }
    }
}
