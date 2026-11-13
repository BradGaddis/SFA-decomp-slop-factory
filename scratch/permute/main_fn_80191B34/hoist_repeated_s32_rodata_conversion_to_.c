#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80295F00;
__declspec(section ".data") extern M2C_UNK lbl_80296500;
__declspec(section ".data") extern M2C_UNK lbl_80333EE8;
extern s32 lbl_80386B00;
extern s32 lbl_80386B40;

void fn_80191B34(u32 arg0, u32 arg1, s32 arg_sp8, s32 arg_spC) {
    s32 temp_r0;
    s32 temp_r0_10;
    s32 temp_r0_11;
    s32 temp_r0_12;
    s32 temp_r0_13;
    s32 temp_r0_14;
    s32 temp_r0_15;
    s32 temp_r0_16;
    s32 temp_r0_17;
    s32 temp_r0_18;
    s32 temp_r0_19;
    s32 temp_r0_20;
    s32 temp_r0_21;
    s32 temp_r0_22;
    s32 temp_r0_23;
    s32 temp_r0_24;
    s32 temp_r0_25;
    s32 temp_r0_26;
    s32 temp_r0_27;
    s32 temp_r0_28;
    s32 temp_r0_29;
    s32 temp_r0_2;
    s32 temp_r0_30;
    s32 temp_r0_31;
    s32 temp_r0_32;
    s32 temp_r0_33;
    s32 temp_r0_34;
    s32 temp_r0_35;
    s32 temp_r0_36;
    s32 temp_r0_37;
    s32 temp_r0_38;
    s32 temp_r0_39;
    s32 temp_r0_3;
    s32 temp_r0_40;
    s32 temp_r0_41;
    s32 temp_r0_42;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r0_6;
    s32 temp_r0_7;
    s32 temp_r0_8;
    s32 temp_r0_9;
    s32 temp_r3;
    u16 temp_r0_43;
    u16 temp_r0_44;
    u16 temp_r0_45;
    u16 temp_r0_46;
    u16 temp_r0_47;
    u16 temp_r0_48;
    u16 temp_r0_49;
    u16 temp_r0_50;
    u16 temp_r0_51;
    u16 var_r0;
    u16 var_r0_10;
    u16 var_r0_11;
    u16 var_r0_12;
    u16 var_r0_13;
    u16 var_r0_14;
    u16 var_r0_15;
    u16 var_r0_16;
    u16 var_r0_17;
    u16 var_r0_18;
    u16 var_r0_19;
    u16 var_r0_20;
    u16 var_r0_21;
    u16 var_r0_22;
    u16 var_r0_23;
    u16 var_r0_24;
    u16 var_r0_25;
    u16 var_r0_26;
    u16 var_r0_27;
    u16 var_r0_28;
    u16 var_r0_29;
    u16 var_r0_2;
    u16 var_r0_30;
    u16 var_r0_31;
    u16 var_r0_32;
    u16 var_r0_33;
    u16 var_r0_34;
    u16 var_r0_35;
    u16 var_r0_36;
    u16 var_r0_37;
    u16 var_r0_38;
    u16 var_r0_39;
    u16 var_r0_3;
    u16 var_r0_40;
    u16 var_r0_41;
    u16 var_r0_42;
    u16 var_r0_43;
    u16 var_r0_4;
    u16 var_r0_5;
    u16 var_r0_6;
    u16 var_r0_7;
    u16 var_r0_8;
    u16 var_r0_9;
    u16 var_r30;
    u32 temp_r4;
    u32 temp_r5;
    void *temp_r31;

    temp_r4 = M2C_FIELD(arg0, s32 *, 0x18) * 0x68;
    temp_r31 = (u8 *)&lbl_80333EE8 + temp_r4;
    M2C_FIELD(temp_r31, u32 *, 0) = arg0;
    M2C_FIELD(temp_r31, s32 *, 4) = (s32) (arg1 & 7);
    M2C_FIELD(temp_r31, s32 *, 8) = (s32) M2C_ERROR(/* Read from unset register $r5 */);
    M2C_FIELD(temp_r31, s32 *, 0xC) = (s32) M2C_ERROR(/* Read from unset register $r6 */);
    M2C_FIELD(temp_r31, s32 *, 0x10) = (s32) M2C_ERROR(/* Read from unset register $r7 */);
    M2C_FIELD(temp_r31, s32 *, 0x14) = (s32) M2C_ERROR(/* Read from unset register $r8 */);
    M2C_FIELD(temp_r31, s32 *, 0x18) = (s32) M2C_ERROR(/* Read from unset register $r9 */);
    M2C_FIELD(temp_r31, s32 *, 0x1C) = (s32) M2C_ERROR(/* Read from unset register $r10 */);
    M2C_FIELD(temp_r31, s32 *, 0x20) = arg_sp8;
    M2C_FIELD(temp_r31, s32 *, 0x24) = arg_spC;
    fn_801918BC((u32) temp_r31, temp_r4, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */));
    if (M2C_FIELD(temp_r31, s32 *, 4) & 4) {
        M2C_FIELD(temp_r31, u16 *, 0x40) = 0U;
    } else {
        temp_r5 = (M2C_FIELD(temp_r31, s32 *, 8) * 0xFF) / 904;
        if ((s32) temp_r5 < -0xFF) {
            var_r0 = 0;
        } else if ((s32) temp_r5 >= 0) {
            var_r0 = 0x7F00;
        } else {
            var_r0 = (*(((u8 *)&lbl_80295F00 + (M2C_FIELD(temp_r31, s32 *, 0x20) << 8)) - temp_r5) << 7) & 0xFF80;
        }
        M2C_FIELD(temp_r31, u16 *, 0x40) = var_r0;
    }
    var_r30 = 0;
    if ((s32) lbl_80386B40 != 3) {
        if ((s32) lbl_80386B40 < 3) {
            if ((s32) lbl_80386B40 != 0) {
                if (a = (s32) lbl_80386B40;   /* once, before the first call that uses it */ < 0) {

                } else {
                    temp_r0 = M2C_FIELD(temp_r31, s32 *, 0x1C) + (M2C_FIELD(temp_r31, s32 *, 0x28) + M2C_FIELD(temp_r31, s32 *, 0x30) + lbl_80386B00);
                    if (temp_r0 <= -0x388) {
                        var_r0_2 = 0;
                    } else if (temp_r0 >= -0x14) {
                        var_r0_2 = 0x65AC;
                    } else {
                        var_r0_2 = M2C_FIELD(((u8 *)&lbl_80296500 + (temp_r0 * 2)), u16 *, 0x710);
                    }
                    M2C_FIELD(temp_r31, u16 *, 0x44) = var_r0_2;
                    temp_r0_2 = M2C_FIELD(temp_r31, s32 *, 0x1C) + (M2C_FIELD(temp_r31, s32 *, 0x2C) + M2C_FIELD(temp_r31, s32 *, 0x30) + lbl_80386B00);
                    if (temp_r0_2 <= -0x388) {
                        var_r0_3 = 0;
                    } else if (temp_r0_2 >= -0x14) {
                        var_r0_3 = 0x65AC;
                    } else {
                        var_r0_3 = M2C_FIELD(((u8 *)&lbl_80296500 + (temp_r0_2 * 2)), u16 *, 0x710);
                    }
                    M2C_FIELD(temp_r31, u16 *, 0x48) = var_r0_3;
                    temp_r0_3 = M2C_FIELD(temp_r31, s32 *, 0x1C) + (M2C_FIELD(temp_r31, s32 *, 0x34) - 0x1E + lbl_80386B00);
                    if (temp_r0_3 <= -0x388) {
                        var_r0_4 = 0;
                    } else if (temp_r0_3 >= -0x14) {
                        var_r0_4 = 0x65AC;
                    } else {
                        var_r0_4 = M2C_FIELD(((u8 *)&lbl_80296500 + (temp_r0_3 * 2)), u16 *, 0x710);
                    }
                    M2C_FIELD(temp_r31, u16 *, 0x4C) = var_r0_4;
                    if (M2C_FIELD(temp_r31, s32 *, 4) & 1) {
                        temp_r0_4 = M2C_FIELD(temp_r31, s32 *, 0xC) + (M2C_FIELD(temp_r31, s32 *, 0x28) + M2C_FIELD(temp_r31, s32 *, 0x30) + lbl_80386B00);
                        if (temp_r0_4 <= -0x388) {
                            var_r0_5 = 0;
                        } else if (temp_r0_4 >= -0x3C) {
                            var_r0_5 = 0x4026;
                        } else {
                            var_r0_5 = M2C_FIELD(((u8 *)&lbl_80296500 + (temp_r0_4 * 2)), u16 *, 0x710);
                        }
                        M2C_FIELD(temp_r31, u16 *, 0x50) = var_r0_5;
                        temp_r0_5 = M2C_FIELD(temp_r31, s32 *, 0xC) + (M2C_FIELD(temp_r31, s32 *, 0x2C) + M2C_FIELD(temp_r31, s32 *, 0x30) + lbl_80386B00);
                        if (temp_r0_5 <= -0x388) {
                            var_r0_6 = 0;
                        } else if (temp_r0_5 >= -0x3C) {
                            var_r0_6 = 0x4026;
                        } else {
                            var_r0_6 = M2C_FIELD(((u8 *)&lbl_80296500 + (temp_r0_5 * 2)), u16 *, 0x710);
                        }
                        M2C_FIELD(temp_r31, u16 *, 0x54) = var_r0_6;
                        temp_r0_6 = M2C_FIELD(temp_r31, s32 *, 0xC) + (M2C_FIELD(temp_r31, s32 *, 0x34) - 0x1E + lbl_80386B00);
                        if (temp_r0_6 <= -0x388) {
                            var_r0_7 = 0;
                        } else if (temp_r0_6 >= -0x3C) {
                            var_r0_7 = 0x4026;
                        } else {
                            var_r0_7 = M2C_FIELD(((u8 *)&lbl_80296500 + (temp_r0_6 * 2)), u16 *, 0x710);
                        }
                        M2C_FIELD(temp_r31, u16 *, 0x58) = var_r0_7;
                    } else {
                        temp_r0_7 = M2C_FIELD(temp_r31, s32 *, 0x1C) + (M2C_FIELD(temp_r31, s32 *, 0xC) + M2C_FIELD(temp_r31, s32 *, 0x28) + M2C_FIELD(temp_r31, s32 *, 0x30) + lbl_80386B00);
                        if (temp_r0_7 <= -0x388) {
                            var_r0_8 = 0;
                        } else if (temp_r0_7 >= -0x3C) {
                            var_r0_8 = 0x4026;
                        } else {
                            var_r0_8 = M2C_FIELD(((u8 *)&lbl_80296500 + (temp_r0_7 * 2)), u16 *, 0x710);
                        }
                        M2C_FIELD(temp_r31, u16 *, 0x50) = var_r0_8;
                        temp_r0_8 = M2C_FIELD(temp_r31, s32 *, 0x1C) + (M2C_FIELD(temp_r31, s32 *, 0xC) + M2C_FIELD(temp_r31, s32 *, 0x2C) + M2C_FIELD(temp_r31, s32 *, 0x30) + lbl_80386B00);
                        if (temp_r0_8 <= -0x388) {
                            var_r0_9 = 0;
                        } else if (temp_r0_8 >= -0x3C) {
                            var_r0_9 = 0x4026;
                        } else {
                            var_r0_9 = M2C_FIELD(((u8 *)&lbl_80296500 + (temp_r0_8 * 2)), u16 *, 0x710);
                        }
                        M2C_FIELD(temp_r31, u16 *, 0x54) = var_r0_9;
                        temp_r0_9 = M2C_FIELD(temp_r31, s32 *, 0x1C) + ((M2C_FIELD(temp_r31, s32 *, 0xC) + M2C_FIELD(temp_r31, s32 *, 0x34)) - 0x1E + lbl_80386B00);
                        if (temp_r0_9 <= -0x388) {
                            var_r0_10 = 0;
                        } else if (temp_r0_9 >= -0x3C) {
                            var_r0_10 = 0x4026;
                        } else {
                            var_r0_10 = M2C_FIELD(((u8 *)&lbl_80296500 + (temp_r0_9 * 2)), u16 *, 0x710);
                        }
                        M2C_FIELD(temp_r31, u16 *, 0x58) = var_r0_10;
                    }
                    if (M2C_FIELD(temp_r31, s32 *, 4) & 2) {
                        temp_r0_10 = M2C_FIELD(temp_r31, s32 *, 0x10) + (M2C_FIELD(temp_r31, s32 *, 0x28) + M2C_FIELD(temp_r31, s32 *, 0x30) + lbl_80386B00);
                        if (temp_r0_10 <= -0x388) {
                            var_r0_11 = 0;
                        } else if (temp_r0_10 >= -0x3C) {
                            var_r0_11 = 0x4026;
                        } else {
                            var_r0_11 = M2C_FIELD(((u8 *)&lbl_80296500 + (temp_r0_10 * 2)), u16 *, 0x710);
                        }
                        M2C_FIELD(temp_r31, u16 *, 0x5C) = var_r0_11;
                        temp_r0_11 = M2C_FIELD(temp_r31, s32 *, 0x10) + (M2C_FIELD(temp_r31, s32 *, 0x2C) + M2C_FIELD(temp_r31, s32 *, 0x30) + lbl_80386B00);
                        if (temp_r0_11 <= -0x388) {
                            var_r0_12 = 0;
                        } else if (temp_r0_11 >= -0x3C) {
                            var_r0_12 = 0x4026;
                        } else {
                            var_r0_12 = M2C_FIELD(((u8 *)&lbl_80296500 + (temp_r0_11 * 2)), u16 *, 0x710);
                        }
                        M2C_FIELD(temp_r31, u16 *, 0x60) = var_r0_12;
                        temp_r0_12 = M2C_FIELD(temp_r31, s32 *, 0x10) + (M2C_FIELD(temp_r31, s32 *, 0x34) - 0x1E + lbl_80386B00);
                        if (temp_r0_12 <= -0x388) {
                            var_r0_13 = 0;
                        } else if (temp_r0_12 >= -0x3C) {
                            var_r0_13 = 0x4026;
                        } else {
                            var_r0_13 = M2C_FIELD(((u8 *)&lbl_80296500 + (temp_r0_12 * 2)), u16 *, 0x710);
                        }
                        M2C_FIELD(temp_r31, u16 *, 0x64) = var_r0_13;
                    } else {
                        temp_r0_13 = M2C_FIELD(temp_r31, s32 *, 0x1C) + (M2C_FIELD(temp_r31, s32 *, 0x10) + M2C_FIELD(temp_r31, s32 *, 0x28) + M2C_FIELD(temp_r31, s32 *, 0x30) + lbl_80386B00);
                        if (temp_r0_13 <= -0x388) {
                            var_r0_14 = 0;
                        } else if (temp_r0_13 >= -0x3C) {
                            var_r0_14 = 0x4026;
                        } else {
                            var_r0_14 = M2C_FIELD(((u8 *)&lbl_80296500 + (temp_r0_13 * 2)), u16 *, 0x710);
                        }
                        M2C_FIELD(temp_r31, u16 *, 0x5C) = var_r0_14;
                        temp_r0_14 = M2C_FIELD(temp_r31, s32 *, 0x1C) + (M2C_FIELD(temp_r31, s32 *, 0x10) + M2C_FIELD(temp_r31, s32 *, 0x2C) + M2C_FIELD(temp_r31, s32 *, 0x30) + lbl_80386B00);
                        if (temp_r0_14 <= -0x388) {
                            var_r0_15 = 0;
                        } else if (temp_r0_14 >= -0x3C) {
                            var_r0_15 = 0x4026;
                        } else {
                            var_r0_15 = M2C_FIELD(((u8 *)&lbl_80296500 + (temp_r0_14 * 2)), u16 *, 0x710);
                        }
                        M2C_FIELD(temp_r31, u16 *, 0x60) = var_r0_15;
                        temp_r0_15 = M2C_FIELD(temp_r31, s32 *, 0x1C) + ((M2C_FIELD(temp_r31, s32 *, 0x10) + M2C_FIELD(temp_r31, s32 *, 0x34)) - 0x1E + lbl_80386B00);
                        if (temp_r0_15 <= -0x388) {
                            var_r0_16 = 0;
                        } else if (temp_r0_15 >= -0x3C) {
                            var_r0_16 = 0x4026;
                        } else {
                            var_r0_16 = M2C_FIELD(((u8 *)&lbl_80296500 + (temp_r0_15 * 2)), u16 *, 0x710);
                        }
                        M2C_FIELD(temp_r31, u16 *, 0x64) = var_r0_16;
                    }
                }
            } else {
                temp_r0_16 = M2C_FIELD(temp_r31, s32 *, 0x1C) + (M2C_FIELD(temp_r31, s32 *, 0x30) + lbl_80386B00);
                if (temp_r0_16 <= -0x388) {
                    var_r0_17 = 0;
                } else if (temp_r0_16 >= -0x14) {
                    var_r0_17 = 0x65AC;
                } else {
                    var_r0_17 = M2C_FIELD(((u8 *)&lbl_80296500 + (temp_r0_16 * 2)), u16 *, 0x710);
                }
                M2C_FIELD(temp_r31, u16 *, 0x44) = var_r0_17;
                temp_r0_17 = M2C_FIELD(temp_r31, s32 *, 0x1C) + (M2C_FIELD(temp_r31, s32 *, 0x30) + lbl_80386B00);
                if (temp_r0_17 <= -0x388) {
                    var_r0_18 = 0;
                } else if (temp_r0_17 >= -0x14) {
                    var_r0_18 = 0x65AC;
                } else {
                    var_r0_18 = M2C_FIELD(((u8 *)&lbl_80296500 + (temp_r0_17 * 2)), u16 *, 0x710);
                }
                M2C_FIELD(temp_r31, u16 *, 0x48) = var_r0_18;
                temp_r0_18 = M2C_FIELD(temp_r31, s32 *, 0x1C) + (M2C_FIELD(temp_r31, s32 *, 0x34) - 0x1E + lbl_80386B00);
                if (temp_r0_18 <= -0x388) {
                    var_r0_19 = 0;
                } else if (temp_r0_18 >= -0x14) {
                    var_r0_19 = 0x65AC;
                } else {
                    var_r0_19 = M2C_FIELD(((u8 *)&lbl_80296500 + (temp_r0_18 * 2)), u16 *, 0x710);
                }
                M2C_FIELD(temp_r31, u16 *, 0x4C) = var_r0_19;
                if (M2C_FIELD(temp_r31, s32 *, 4) & 1) {
                    temp_r0_19 = M2C_FIELD(temp_r31, s32 *, 0xC) + (M2C_FIELD(temp_r31, s32 *, 0x30) + lbl_80386B00);
                    if (temp_r0_19 <= -0x388) {
                        var_r0_20 = 0;
                    } else if (temp_r0_19 >= -0x3C) {
                        var_r0_20 = 0x4026;
                    } else {
                        var_r0_20 = M2C_FIELD(((u8 *)&lbl_80296500 + (temp_r0_19 * 2)), u16 *, 0x710);
                    }
                    M2C_FIELD(temp_r31, u16 *, 0x50) = var_r0_20;
                    temp_r0_20 = M2C_FIELD(temp_r31, s32 *, 0xC) + (M2C_FIELD(temp_r31, s32 *, 0x30) + lbl_80386B00);
                    if (temp_r0_20 <= -0x388) {
                        var_r0_21 = 0;
                    } else if (temp_r0_20 >= -0x3C) {
                        var_r0_21 = 0x4026;
                    } else {
                        var_r0_21 = M2C_FIELD(((u8 *)&lbl_80296500 + (temp_r0_20 * 2)), u16 *, 0x710);
                    }
                    M2C_FIELD(temp_r31, u16 *, 0x54) = var_r0_21;
                    temp_r0_21 = M2C_FIELD(temp_r31, s32 *, 0xC) + (M2C_FIELD(temp_r31, s32 *, 0x34) - 0x1E + lbl_80386B00);
                    if (temp_r0_21 <= -0x388) {
                        var_r0_22 = 0;
                    } else if (temp_r0_21 >= -0x3C) {
                        var_r0_22 = 0x4026;
                    } else {
                        var_r0_22 = M2C_FIELD(((u8 *)&lbl_80296500 + (temp_r0_21 * 2)), u16 *, 0x710);
                    }
                    M2C_FIELD(temp_r31, u16 *, 0x58) = var_r0_22;
                } else {
                    temp_r0_22 = M2C_FIELD(temp_r31, s32 *, 0x1C) + (M2C_FIELD(temp_r31, s32 *, 0xC) + M2C_FIELD(temp_r31, s32 *, 0x30) + lbl_80386B00);
                    if (temp_r0_22 <= -0x388) {
                        var_r0_23 = 0;
                    } else if (temp_r0_22 >= -0x3C) {
                        var_r0_23 = 0x4026;
                    } else {
                        var_r0_23 = M2C_FIELD(((u8 *)&lbl_80296500 + (temp_r0_22 * 2)), u16 *, 0x710);
                    }
                    M2C_FIELD(temp_r31, u16 *, 0x50) = var_r0_23;
                    temp_r0_23 = M2C_FIELD(temp_r31, s32 *, 0x1C) + (M2C_FIELD(temp_r31, s32 *, 0xC) + M2C_FIELD(temp_r31, s32 *, 0x30) + lbl_80386B00);
                    if (temp_r0_23 <= -0x388) {
                        var_r0_24 = 0;
                    } else if (temp_r0_23 >= -0x3C) {
                        var_r0_24 = 0x4026;
                    } else {
                        var_r0_24 = M2C_FIELD(((u8 *)&lbl_80296500 + (temp_r0_23 * 2)), u16 *, 0x710);
                    }
                    M2C_FIELD(temp_r31, u16 *, 0x54) = var_r0_24;
                    temp_r0_24 = M2C_FIELD(temp_r31, s32 *, 0x1C) + ((M2C_FIELD(temp_r31, s32 *, 0xC) + M2C_FIELD(temp_r31, s32 *, 0x34)) - 0x1E + lbl_80386B00);
                    if (temp_r0_24 <= -0x388) {
                        var_r0_25 = 0;
                    } else if (temp_r0_24 >= -0x3C) {
                        var_r0_25 = 0x4026;
                    } else {
                        var_r0_25 = M2C_FIELD(((u8 *)&lbl_80296500 + (temp_r0_24 * 2)), u16 *, 0x710);
                    }
                    M2C_FIELD(temp_r31, u16 *, 0x58) = var_r0_25;
                }
                if (M2C_FIELD(temp_r31, s32 *, 4) & 2) {
                    temp_r0_25 = M2C_FIELD(temp_r31, s32 *, 0x10) + (M2C_FIELD(temp_r31, s32 *, 0x30) + lbl_80386B00);
                    if (temp_r0_25 <= -0x388) {
                        var_r0_26 = 0;
                    } else if (temp_r0_25 >= -0x3C) {
                        var_r0_26 = 0x4026;
                    } else {
                        var_r0_26 = M2C_FIELD(((u8 *)&lbl_80296500 + (temp_r0_25 * 2)), u16 *, 0x710);
                    }
                    M2C_FIELD(temp_r31, u16 *, 0x5C) = var_r0_26;
                    temp_r0_26 = M2C_FIELD(temp_r31, s32 *, 0x10) + (M2C_FIELD(temp_r31, s32 *, 0x30) + lbl_80386B00);
                    if (temp_r0_26 <= -0x388) {
                        var_r0_27 = 0;
                    } else if (temp_r0_26 >= -0x3C) {
                        var_r0_27 = 0x4026;
                    } else {
                        var_r0_27 = M2C_FIELD(((u8 *)&lbl_80296500 + (temp_r0_26 * 2)), u16 *, 0x710);
                    }
                    M2C_FIELD(temp_r31, u16 *, 0x60) = var_r0_27;
                    temp_r0_27 = M2C_FIELD(temp_r31, s32 *, 0x10) + (M2C_FIELD(temp_r31, s32 *, 0x34) - 0x1E + lbl_80386B00);
                    if (temp_r0_27 <= -0x388) {
                        var_r0_28 = 0;
                    } else if (temp_r0_27 >= -0x3C) {
                        var_r0_28 = 0x4026;
                    } else {
                        var_r0_28 = M2C_FIELD(((u8 *)&lbl_80296500 + (temp_r0_27 * 2)), u16 *, 0x710);
                    }
                    M2C_FIELD(temp_r31, u16 *, 0x64) = var_r0_28;
                } else {
                    temp_r0_28 = M2C_FIELD(temp_r31, s32 *, 0x1C) + (M2C_FIELD(temp_r31, s32 *, 0x10) + M2C_FIELD(temp_r31, s32 *, 0x30) + lbl_80386B00);
                    if (temp_r0_28 <= -0x388) {
                        var_r0_29 = 0;
                    } else if (temp_r0_28 >= -0x3C) {
                        var_r0_29 = 0x4026;
                    } else {
                        var_r0_29 = M2C_FIELD(((u8 *)&lbl_80296500 + (temp_r0_28 * 2)), u16 *, 0x710);
                    }
                    M2C_FIELD(temp_r31, u16 *, 0x5C) = var_r0_29;
                    temp_r0_29 = M2C_FIELD(temp_r31, s32 *, 0x1C) + (M2C_FIELD(temp_r31, s32 *, 0x10) + M2C_FIELD(temp_r31, s32 *, 0x30) + lbl_80386B00);
                    if (temp_r0_29 <= -0x388) {
                        var_r0_30 = 0;
                    } else if (temp_r0_29 >= -0x3C) {
                        var_r0_30 = 0x4026;
                    } else {
                        var_r0_30 = M2C_FIELD(((u8 *)&lbl_80296500 + (temp_r0_29 * 2)), u16 *, 0x710);
                    }
                    M2C_FIELD(temp_r31, u16 *, 0x60) = var_r0_30;
                    temp_r0_30 = M2C_FIELD(temp_r31, s32 *, 0x1C) + ((M2C_FIELD(temp_r31, s32 *, 0x10) + M2C_FIELD(temp_r31, s32 *, 0x34)) - 0x1E + lbl_80386B00);
                    if (temp_r0_30 <= -0x388) {
                        var_r0_31 = 0;
                    } else if (temp_r0_30 >= -0x3C) {
                        var_r0_31 = 0x4026;
                    } else {
                        var_r0_31 = M2C_FIELD(((u8 *)&lbl_80296500 + (temp_r0_30 * 2)), u16 *, 0x710);
                    }
                    M2C_FIELD(temp_r31, u16 *, 0x64) = var_r0_31;
                }
            }
        }
    } else {
        temp_r0_31 = M2C_FIELD(temp_r31, s32 *, 0x1C) + (M2C_FIELD(temp_r31, s32 *, 0x28) + M2C_FIELD(temp_r31, s32 *, 0x30) + lbl_80386B00);
        if (temp_r0_31 <= -0x388) {
            var_r0_32 = 0;
        } else if (temp_r0_31 >= -0x14) {
            var_r0_32 = 0x65AC;
        } else {
            var_r0_32 = M2C_FIELD(((u8 *)&lbl_80296500 + (temp_r0_31 * 2)), u16 *, 0x710);
        }
        M2C_FIELD(temp_r31, u16 *, 0x44) = var_r0_32;
        temp_r0_32 = M2C_FIELD(temp_r31, s32 *, 0x1C) + (M2C_FIELD(temp_r31, s32 *, 0x2C) + M2C_FIELD(temp_r31, s32 *, 0x30) + lbl_80386B00);
        if (temp_r0_32 <= -0x388) {
            var_r0_33 = 0;
        } else if (temp_r0_32 >= -0x14) {
            var_r0_33 = 0x65AC;
        } else {
            var_r0_33 = M2C_FIELD(((u8 *)&lbl_80296500 + (temp_r0_32 * 2)), u16 *, 0x710);
        }
        M2C_FIELD(temp_r31, u16 *, 0x48) = var_r0_33;
        temp_r0_33 = M2C_FIELD(temp_r31, s32 *, 0x1C) + (M2C_FIELD(temp_r31, s32 *, 0x38) + M2C_FIELD(temp_r31, s32 *, 0x34) + lbl_80386B00);
        if (temp_r0_33 <= -0x388) {
            var_r0_34 = 0;
        } else if (temp_r0_33 >= -0x14) {
            var_r0_34 = 0x65AC;
        } else {
            var_r0_34 = M2C_FIELD(((u8 *)&lbl_80296500 + (temp_r0_33 * 2)), u16 *, 0x710);
        }
        M2C_FIELD(temp_r31, u16 *, 0x5C) = var_r0_34;
        temp_r0_34 = M2C_FIELD(temp_r31, s32 *, 0x1C) + (M2C_FIELD(temp_r31, s32 *, 0x3C) + M2C_FIELD(temp_r31, s32 *, 0x34) + lbl_80386B00);
        if (temp_r0_34 <= -0x388) {
            var_r0_35 = 0;
        } else if (temp_r0_34 >= -0x14) {
            var_r0_35 = 0x65AC;
        } else {
            var_r0_35 = M2C_FIELD(((u8 *)&lbl_80296500 + (temp_r0_34 * 2)), u16 *, 0x710);
        }
        M2C_FIELD(temp_r31, u16 *, 0x60) = var_r0_35;
        if (M2C_FIELD(temp_r31, s32 *, 4) & 1) {
            temp_r0_35 = M2C_FIELD(temp_r31, s32 *, 0xC) + (M2C_FIELD(temp_r31, s32 *, 0x28) + M2C_FIELD(temp_r31, s32 *, 0x30) + lbl_80386B00);
            if (temp_r0_35 <= -0x388) {
                var_r0_36 = 0;
            } else if (temp_r0_35 >= -0x3C) {
                var_r0_36 = 0x4026;
            } else {
                var_r0_36 = M2C_FIELD(((u8 *)&lbl_80296500 + (temp_r0_35 * 2)), u16 *, 0x710);
            }
            M2C_FIELD(temp_r31, u16 *, 0x50) = var_r0_36;
            temp_r0_36 = M2C_FIELD(temp_r31, s32 *, 0xC) + (M2C_FIELD(temp_r31, s32 *, 0x2C) + M2C_FIELD(temp_r31, s32 *, 0x30) + lbl_80386B00);
            if (temp_r0_36 <= -0x388) {
                var_r0_37 = 0;
            } else if (temp_r0_36 >= -0x3C) {
                var_r0_37 = 0x4026;
            } else {
                var_r0_37 = M2C_FIELD(((u8 *)&lbl_80296500 + (temp_r0_36 * 2)), u16 *, 0x710);
            }
            M2C_FIELD(temp_r31, u16 *, 0x54) = var_r0_37;
            temp_r0_37 = M2C_FIELD(temp_r31, s32 *, 0xC) + (M2C_FIELD(temp_r31, s32 *, 0x38) + M2C_FIELD(temp_r31, s32 *, 0x34) + lbl_80386B00);
            if (temp_r0_37 <= -0x388) {
                var_r0_38 = 0;
            } else if (temp_r0_37 >= -0x3C) {
                var_r0_38 = 0x4026;
            } else {
                var_r0_38 = M2C_FIELD(((u8 *)&lbl_80296500 + (temp_r0_37 * 2)), u16 *, 0x710);
            }
            M2C_FIELD(temp_r31, u16 *, 0x58) = var_r0_38;
            temp_r0_38 = M2C_FIELD(temp_r31, s32 *, 0xC) + (M2C_FIELD(temp_r31, s32 *, 0x3C) + M2C_FIELD(temp_r31, s32 *, 0x34) + lbl_80386B00);
            if (temp_r0_38 <= -0x388) {
                var_r0_39 = 0;
            } else if (temp_r0_38 >= -0x3C) {
                var_r0_39 = 0x4026;
            } else {
                var_r0_39 = M2C_FIELD(((u8 *)&lbl_80296500 + (temp_r0_38 * 2)), u16 *, 0x710);
            }
            M2C_FIELD(temp_r31, u16 *, 0x64) = var_r0_39;
        } else {
            temp_r0_39 = M2C_FIELD(temp_r31, s32 *, 0x1C) + (M2C_FIELD(temp_r31, s32 *, 0xC) + M2C_FIELD(temp_r31, s32 *, 0x28) + M2C_FIELD(temp_r31, s32 *, 0x30) + lbl_80386B00);
            if (temp_r0_39 <= -0x388) {
                var_r0_40 = 0;
            } else if (temp_r0_39 >= -0x3C) {
                var_r0_40 = 0x4026;
            } else {
                var_r0_40 = M2C_FIELD(((u8 *)&lbl_80296500 + (temp_r0_39 * 2)), u16 *, 0x710);
            }
            M2C_FIELD(temp_r31, u16 *, 0x50) = var_r0_40;
            temp_r0_40 = M2C_FIELD(temp_r31, s32 *, 0x1C) + (M2C_FIELD(temp_r31, s32 *, 0xC) + M2C_FIELD(temp_r31, s32 *, 0x2C) + M2C_FIELD(temp_r31, s32 *, 0x30) + lbl_80386B00);
            if (temp_r0_40 <= -0x388) {
                var_r0_41 = 0;
            } else if (temp_r0_40 >= -0x3C) {
                var_r0_41 = 0x4026;
            } else {
                var_r0_41 = M2C_FIELD(((u8 *)&lbl_80296500 + (temp_r0_40 * 2)), u16 *, 0x710);
            }
            M2C_FIELD(temp_r31, u16 *, 0x54) = var_r0_41;
            temp_r0_41 = M2C_FIELD(temp_r31, s32 *, 0x1C) + (M2C_FIELD(temp_r31, s32 *, 0xC) + M2C_FIELD(temp_r31, s32 *, 0x38) + M2C_FIELD(temp_r31, s32 *, 0x34) + lbl_80386B00);
            if (temp_r0_41 <= -0x388) {
                var_r0_42 = 0;
            } else if (temp_r0_41 >= -0x3C) {
                var_r0_42 = 0x4026;
            } else {
                var_r0_42 = M2C_FIELD(((u8 *)&lbl_80296500 + (temp_r0_41 * 2)), u16 *, 0x710);
            }
            M2C_FIELD(temp_r31, u16 *, 0x58) = var_r0_42;
            temp_r0_42 = M2C_FIELD(temp_r31, s32 *, 0x1C) + (M2C_FIELD(temp_r31, s32 *, 0xC) + M2C_FIELD(temp_r31, s32 *, 0x3C) + M2C_FIELD(temp_r31, s32 *, 0x34) + lbl_80386B00);
            if (temp_r0_42 <= -0x388) {
                var_r0_43 = 0;
            } else if (temp_r0_42 >= -0x3C) {
                var_r0_43 = 0x4026;
            } else {
                var_r0_43 = M2C_FIELD(((u8 *)&lbl_80296500 + (temp_r0_42 * 2)), u16 *, 0x710);
            }
            M2C_FIELD(temp_r31, u16 *, 0x64) = var_r0_43;
        }
        var_r30 = 0x4000;
    }
    temp_r3 = OSDisableInterrupts();
    M2C_FIELD(arg0, u16 *, 0x19C) = (u16) M2C_FIELD(temp_r31, u16 *, 0x40);
    M2C_FIELD(arg0, s16 *, 0x19E) = 0;
    temp_r0_43 = M2C_FIELD(temp_r31, u16 *, 0x44);
    M2C_FIELD(arg0, u16 *, 0x14A) = temp_r0_43;
    if (temp_r0_43 != 0) {
        var_r30 |= 1;
    }
    M2C_FIELD(arg0, s16 *, 0x14C) = 0;
    temp_r0_44 = M2C_FIELD(temp_r31, u16 *, 0x48);
    M2C_FIELD(arg0, u16 *, 0x14E) = temp_r0_44;
    if (temp_r0_44 != 0) {
        var_r30 |= 2;
    }
    M2C_FIELD(arg0, s16 *, 0x150) = 0;
    temp_r0_45 = M2C_FIELD(temp_r31, u16 *, 0x50);
    M2C_FIELD(arg0, u16 *, 0x152) = temp_r0_45;
    if (temp_r0_45 != 0) {
        var_r30 |= 0x10;
    }
    M2C_FIELD(arg0, s16 *, 0x154) = 0;
    temp_r0_46 = M2C_FIELD(temp_r31, u16 *, 0x54);
    M2C_FIELD(arg0, u16 *, 0x156) = temp_r0_46;
    if (temp_r0_46 != 0) {
        var_r30 |= 0x20;
    }
    M2C_FIELD(arg0, s16 *, 0x158) = 0;
    temp_r0_47 = M2C_FIELD(temp_r31, u16 *, 0x5C);
    M2C_FIELD(arg0, u16 *, 0x15A) = temp_r0_47;
    if (temp_r0_47 != 0) {
        var_r30 |= 0x200;
    }
    M2C_FIELD(arg0, s16 *, 0x15C) = 0;
    temp_r0_48 = M2C_FIELD(temp_r31, u16 *, 0x60);
    M2C_FIELD(arg0, u16 *, 0x15E) = temp_r0_48;
    if (temp_r0_48 != 0) {
        var_r30 |= 0x400;
    }
    M2C_FIELD(arg0, s16 *, 0x160) = 0;
    temp_r0_49 = M2C_FIELD(temp_r31, u16 *, 0x64);
    M2C_FIELD(arg0, u16 *, 0x162) = temp_r0_49;
    if (temp_r0_49 != 0) {
        var_r30 |= 0x1000;
    }
    M2C_FIELD(arg0, s16 *, 0x164) = 0;
    temp_r0_50 = M2C_FIELD(temp_r31, u16 *, 0x4C);
    M2C_FIELD(arg0, u16 *, 0x166) = temp_r0_50;
    if (temp_r0_50 != 0) {
        var_r30 |= 4;
    }
    M2C_FIELD(arg0, s16 *, 0x168) = 0;
    temp_r0_51 = M2C_FIELD(temp_r31, u16 *, 0x58);
    M2C_FIELD(arg0, u16 *, 0x16A) = temp_r0_51;
    if (temp_r0_51 != 0) {
        var_r30 |= 0x80;
    }
    M2C_FIELD(arg0, s16 *, 0x16C) = 0;
    M2C_FIELD(arg0, u16 *, 0x144) = var_r30;
    M2C_FIELD(arg0, s32 *, 0x1C) = (s32) (M2C_FIELD(arg0, s32 *, 0x1C) | 0x212);
    OSRestoreInterrupts(temp_r3);
}