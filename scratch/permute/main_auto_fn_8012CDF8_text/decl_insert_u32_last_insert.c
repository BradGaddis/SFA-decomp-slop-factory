#include "types.h"


u32 fn_8012CDF8(u32 arg0, u32 arg1) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r3;
    u32 b0;

    temp_r3 = fn_8014FA7C(M2C_FIELD(arg0, s32 *, 0x6C), (s32) arg1);
    if (temp_r3 == -5) {
        goto block_43;
    }
    if (temp_r3 >= -5) {
        goto block_8;
    }
    if (temp_r3 == -0xD) {
        goto block_57;
    }
    if (temp_r3 >= -0xD) {
        goto block_6;
    }
    if (temp_r3 == -0x80) {
        goto block_72;
    }
    goto block_72;
block_6:
    if (temp_r3 >= -6) {
        goto block_71;
    }
    goto block_72;
block_8:
    if (temp_r3 == -1) {
        goto block_86;
    }
    if (temp_r3 >= -1) {
        goto block_13;
    }
    if (temp_r3 == -3) {
        goto block_29;
    }
    if (temp_r3 >= -3) {
        goto block_15;
    }
    goto block_72;
block_13:
    if (temp_r3 >= 1) {
        goto block_72;
    }
    goto block_71;
block_15:
    M2C_FIELD(arg0, s32 *, 0x74) = 3;
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x34);
    if (0xA <= temp_r0) {
        goto block_20;
    }
    if (temp_r0 == 1) {
        goto block_86;
    }
    if (temp_r0 >= 1) {
        goto block_25;
    }
    if (temp_r0 >= 0) {
        goto block_24;
    }
    goto block_86;
block_20:
    if (temp_r0 == 0x1A) {
        goto block_28;
    }
    if (temp_r0 >= 0x1A) {
        goto block_86;
    }
    if (temp_r0 >= 0x19) {
        goto block_27;
    }
    goto block_26;
block_24:
    M2C_FIELD(arg0, s32 *, 0x34) = 0x1B;
    goto block_86;
block_25:
    M2C_FIELD(arg0, s32 *, 0x34) = 0x1A;
    goto block_86;
block_26:
    M2C_FIELD(arg0, s32 *, 0x34) = 0x19;
    goto block_86;
block_27:
    M2C_FIELD(arg0, s32 *, 0x34) = 0x1A;
    goto block_86;
block_28:
    M2C_FIELD(arg0, s32 *, 0x34) = 0x1B;
    goto block_86;
block_29:
    M2C_FIELD(arg0, s32 *, 0x74) = 1;
    temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x34);
    if (temp_r0_2 >= 0xA) {
        goto block_34;
    }
    if (temp_r0_2 == 1) {
        goto block_86;
    }
    if (temp_r0_2 >= 1) {
        goto block_39;
    }
    if (temp_r0_2 >= 0) {
        goto block_38;
    }
    goto block_86;
block_34:
    if (temp_r0_2 == 0x1A) {
        goto block_42;
    }
    if (temp_r0_2 >= 0x1A) {
        goto block_86;
    }
    if (temp_r0_2 >= 0x19) {
        goto block_41;
    }
    goto block_40;
block_38:
    M2C_FIELD(arg0, s32 *, 0x34) = 0x1B;
    goto block_86;
block_39:
    M2C_FIELD(arg0, s32 *, 0x34) = 0x1A;
    goto block_86;
block_40:
    M2C_FIELD(arg0, s32 *, 0x34) = 0x19;
    goto block_86;
block_41:
    M2C_FIELD(arg0, s32 *, 0x34) = 0x1A;
    goto block_86;
block_42:
    M2C_FIELD(arg0, s32 *, 0x34) = 0x1B;
    goto block_86;
block_43:
    M2C_FIELD(arg0, s32 *, 0x74) = 4;
    temp_r0_3 = M2C_FIELD(arg0, s32 *, 0x34);
    if (temp_r0_3 >= 0xA) {
        goto block_48;
    }
    if (temp_r0_3 == 1) {
        goto block_86;
    }
    if (temp_r0_3 >= 1) {
        goto block_53;
    }
    if (temp_r0_3 >= 0) {
        goto block_52;
    }
    goto block_86;
block_48:
    if (temp_r0_3 == 0x1A) {
        goto block_56;
    }
    if (temp_r0_3 >= 0x1A) {
        goto block_86;
    }
    if (temp_r0_3 >= 0x19) {
        goto block_55;
    }
    goto block_54;
block_52:
    M2C_FIELD(arg0, s32 *, 0x34) = 0x1B;
    goto block_86;
block_53:
    M2C_FIELD(arg0, s32 *, 0x34) = 0x1A;
    goto block_86;
block_54:
    M2C_FIELD(arg0, s32 *, 0x34) = 0x19;
    goto block_86;
block_55:
    M2C_FIELD(arg0, s32 *, 0x34) = 0x1A;
    goto block_86;
block_56:
    M2C_FIELD(arg0, s32 *, 0x34) = 0x1B;
    goto block_86;
block_57:
    M2C_FIELD(arg0, s32 *, 0x74) = 5;
    temp_r0_4 = M2C_FIELD(arg0, s32 *, 0x34);
    if (0xA <= temp_r0_4) {
        goto block_62;
    }
    if (temp_r0_4 == 1) {
        goto block_86;
    }
    if (temp_r0_4 >= 1) {
        goto block_67;
    }
    if (temp_r0_4 >= 0) {
        goto block_66;
    }
    goto block_86;
block_62:
    if (temp_r0_4 == 0x1A) {
        goto block_70;
    }
    if (temp_r0_4 >= 0x1A) {
        goto block_86;
    }
    if (temp_r0_4 >= 0x19) {
        goto block_69;
    }
    goto block_68;
block_66:
    M2C_FIELD(arg0, s32 *, 0x34) = 0x1B;
    goto block_86;
block_67:
    M2C_FIELD(arg0, s32 *, 0x34) = 0x1A;
    goto block_86;
block_68:
    M2C_FIELD(arg0, s32 *, 0x34) = 0x19;
    goto block_86;
block_69:
    M2C_FIELD(arg0, s32 *, 0x34) = 0x1A;
    goto block_86;
block_70:
    M2C_FIELD(arg0, s32 *, 0x34) = 0x1B;
    goto block_86;
block_71:
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) arg1;
    goto block_86;
block_72:
    M2C_FIELD(arg0, s32 *, 0x74) = 1;
    temp_r0_5 = M2C_FIELD(arg0, s32 *, 0x34);
    if (temp_r0_5 >= 0xA) {
        goto block_77;
    }
    if (temp_r0_5 == 1) {
        goto block_86;
    }
    if (temp_r0_5 >= 1) {
        goto block_82;
    }
    if (temp_r0_5 >= 0) {
        goto block_81;
    }
    goto block_86;
block_77:
    if (temp_r0_5 == 0x1A) {
        goto block_85;
    }
    if (temp_r0_5 >= 0x1A) {
        goto block_86;
    }
    if (temp_r0_5 >= 0x19) {
        goto block_84;
    }
    goto block_83;
block_81:
    M2C_FIELD(arg0, s32 *, 0x34) = 0x1B;
    goto block_86;
block_82:
    M2C_FIELD(arg0, s32 *, 0x34) = 0x1A;
    goto block_86;
block_83:
    M2C_FIELD(arg0, s32 *, 0x34) = 0x19;
    goto block_86;
block_84:
    M2C_FIELD(arg0, s32 *, 0x34) = 0x1A;
    goto block_86;
block_85:
    M2C_FIELD(arg0, s32 *, 0x34) = 0x1B;
block_86:
    return (u32) temp_r3;
}
