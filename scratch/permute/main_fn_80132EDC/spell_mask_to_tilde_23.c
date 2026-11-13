#include "types.h"

u32 fn_80132EDC(u32 arg0, u32 arg1) {
    s32 temp_r0;
    s32 var_r5_2;
    s32 var_r5_3;
    s32 var_r5_4;
    s32 var_r6_2;
    s32 var_r7;
    u16 var_r5;
    u16 var_r6;
    u32 var_r3;

    var_r3 = arg0;
    temp_r0 = CLZ(var_r3);
    if (temp_r0 < 0xC) {
        if (temp_r0 != 8) {
            if (temp_r0 < 8) {
                if (temp_r0 < 5) {
                    if (temp_r0 < 0) {
                        return var_r3;
                    }
                    var_r5 = 0;
                    if ((u32) (arg1 & 0x80000000) == 0) {
                        var_r5 = 1;
                    }
                    if ((u32) (arg1 & 0x40000000) == 0) {
                        var_r5 |= 2;
                    }
                    if ((u32) (arg1 & 0x20000000) == 0) {
                        var_r5 |= 4;
                    }
                    if ((u32) (arg1 & 0x10000000) == 0) {
                        var_r5 |= 8;
                    }
                    if ((u32) (arg1 & 0x08000000) == 0) {
                        var_r5 |= 0x10;
                    }
                    M2C_FIELD((void *)0xCC004000, u16 *, 0x1C) = var_r5;
                    return var_r3 & 0x07FFFFFF;
                }
                var_r6 = *(u16 *)0xCC00500A & 0xFFFFFE07;
                if ((u32) (arg1 & 0x04000000) == 0) {
                    var_r6 |= 0x10;
                }
                if ((u32) (arg1 & 0x02000000) == 0) {
                    var_r6 |= 0x40;
                }
                if ((u32) (arg1 & 0x01000000) == 0) {
                    var_r6 |= 0x100;
                }
                *(u16 *)0xCC00500A = var_r6;
                return var_r3 & 0xF8FFFFFF;
            }
            var_r5_2 = *(s32 *)0xCC006800 & ~0x2C0F;
            if ((u32) (arg1 & 0x400000) == 0) {
                var_r5_2 |= 1;
            }
            if ((u32) (arg1 & 0x200000) == 0) {
                var_r5_2 |= 4;
            }
            if ((u32) (arg1 & 0x100000) == 0) {
                var_r5_2 |= 0x400;
            }
            *(void *)0xCC006800 = (void)(var_r5_2);
            return var_r3 & 0xFF8FFFFF;
        }
        var_r5_3 = *(s32 *)0xCC006C00 & ~0x2C;
        if ((u32) (arg1 & 0x800000) == 0) {
            var_r5_3 |= 4;
        }
        *(void *)0xCC006C00 = (void)(var_r5_3);
        return var_r3 & 0xFF7FFFFF;
    }
    if (temp_r0 < 0x11) {
        if (temp_r0 < 0xF) {
            var_r7 = *(s32 *)0xCC006814 & ~0xC0F;
            if ((u32) (arg1 & 0x80000) == 0) {
                var_r7 |= 1;
            }
            if ((u32) (arg1 & 0x40000) == 0) {
                var_r7 |= 4;
            }
            if ((u32) (arg1 & 0x20000) == 0) {
                var_r7 |= 0x400;
            }
            *(s32 *)0xCC006814 = var_r7;
            return var_r3 & 0xFFF1FFFF;
        }
        var_r6_2 = *(s32 *)0xCC006828 & 0xFFFFFFF0;
        if ((u32) (arg1 & 0x10000) == 0) {
            var_r6_2 |= 1;
        }
        if ((u32) (arg1 & ~0xFFFF7FFF) == 0) {
            var_r6_2 |= 4;
        }
        *(s32 *)0xCC006828 = var_r6_2;
        return var_r3 & 0xFFFE7FFF;
    }
    if (temp_r0 < 0x1B) {
        var_r5_4 = 0xF0;
        if ((u32) (arg1 & 0x4000) == 0) {
            var_r5_4 = 0xF0 | 0x800;
        }
        if ((u32) (arg1 & 0x800) == 0) {
            var_r5_4 |= 8;
        }
        if ((u32) (arg1 & 0x400) == 0) {
            var_r5_4 |= 4;
        }
        if ((u32) (arg1 & 0x200) == 0) {
            var_r5_4 |= 2;
        }
        if ((u32) (arg1 & 0x100) == 0) {
            var_r5_4 |= 1;
        }
        if ((u32) (arg1 & 0x80) == 0) {
            var_r5_4 |= 0x100;
        }
        if ((u32) (arg1 & 0x40) == 0) {
            var_r5_4 |= 0x1000;
        }
        if ((u32) (arg1 & 0x2000) == 0) {
            var_r5_4 |= 0x200;
        }
        if ((u32) (arg1 & 0x1000) == 0) {
            var_r5_4 |= 0x400;
        }
        if ((u32) (arg1 & 0x20) == 0) {
            var_r5_4 |= 0x2000;
        }
        M2C_FIELD((void *)0xCC003000, s32 *, 4) = var_r5_4;
        var_r3 &= 0xFFFF801F;
    }
    return var_r3;
}
