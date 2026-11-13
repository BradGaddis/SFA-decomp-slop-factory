#include "types.h"


u32 fn_80129128(u32 arg0, u32 arg1) {
    s32 temp_r3;
    u32 temp_r0;
    u32 temp_r0_2;

    temp_r3 = fn_8014FA7C(M2C_FIELD(arg0, s32 *, 0x6C), (s32) arg1);
    if (temp_r3 != -0xA) {
        if (-0xA > temp_r3) {
            if (temp_r3 != -0xE) {
                if (temp_r3 < -0xE) {
                    if (temp_r3 != -0x80) {

                    }
                    goto block_31;
                }
                if (temp_r3 < -0xB) {
                    goto block_31;
                }
                goto block_16;
            }
            goto block_16;
        }
        if (temp_r3 != -1) {
            if (temp_r3 < -1) {
                if (temp_r3 < -2) {
                    if (temp_r3 < -5) {
                        goto block_31;
                    }
block_16:
                    M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
                    temp_r0 = M2C_FIELD(arg0, u32 *, 0x34);
                    if ((s32) temp_r0 < 0xA) {
                        if ((s32) temp_r0 != 1) {
                            if ((s32) temp_r0 < 1) {
                                if ((s32) temp_r0 < 0) {
                                    return (u32) temp_r3;
                                }
                                M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                                return (u32) temp_r3;
                            }
                            M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                            return (u32) temp_r3;
                        }
                        /* Duplicate return node #45. Try simplifying control flow for better match */
                        return (u32) temp_r3;
                    }
                    if ((s32) temp_r0 != 0x1A) {
                        if ((s32) temp_r0 < 0x1A) {
                            if ((s32) temp_r0 < 0x19) {
                                M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                                return (u32) temp_r3;
                            }
                            M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                            return (u32) temp_r3;
                        }
                        /* Duplicate return node #45. Try simplifying control flow for better match */
                        return (u32) temp_r3;
                    }
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    return (u32) temp_r3;
                }
                goto block_31;
            }
            if (temp_r3 < 1) {
                M2C_FIELD(arg0, s32 *, 0x74) = 0;
                M2C_FIELD(arg0, u32 *, 0x34) = arg1;
                return (u32) temp_r3;
            }
            goto block_31;
        }
        M2C_FIELD(arg0, s32 *, 0x74) = 9;
        return M2C_FIELD(arg0, u32 (**)(s32, s32), 0x68)(M2C_FIELD(arg0, s32 *, 0x10), arg0 + 0x6C);
    }
block_31:
    M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
    temp_r0_2 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_2 < 0xA) {
        if ((s32) temp_r0_2 != 1) {
            if ((s32) temp_r0_2 < 1) {
                if ((s32) temp_r0_2 < 0) {
                    return (u32) temp_r3;
                }
                M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                return (u32) temp_r3;
            }
            M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
            return (u32) temp_r3;
        }
        /* Duplicate return node #45. Try simplifying control flow for better match */
        return (u32) temp_r3;
    }
    if ((s32) temp_r0_2 != 0x1A) {
        if ((s32) temp_r0_2 < 0x1A) {
            if ((s32) temp_r0_2 < 0x19) {
                M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                return (u32) temp_r3;
            }
            M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
            return (u32) temp_r3;
        }
        /* Duplicate return node #45. Try simplifying control flow for better match */
        return (u32) temp_r3;
    }
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return (u32) temp_r3;
}
