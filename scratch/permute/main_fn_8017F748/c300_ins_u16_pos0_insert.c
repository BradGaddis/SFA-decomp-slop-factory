#include "types.h"

extern s32 lbl_80385950;
extern s32 lbl_80385958;
extern s32 lbl_80385960;
extern u32 lbl_80386A88;
extern s32 lbl_80386A90;

void fn_8017F748(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7) {
    u16 s0;
    s32 var_r0;
    s32 var_r6;
    u16 temp_r30;
    u16 temp_r31;
    u32 temp_r4;
    u32 temp_r4_2;
    u32 var_r25;
    u32 var_r26;
    void **temp_r3;

    var_r25 = arg4;
    var_r26 = arg5;
    temp_r3 = M2C_FIELD(arg2, void ***, 0x24);
    temp_r31 = M2C_FIELD(arg2, u16 *, 0xC);
    temp_r30 = M2C_FIELD(arg2, u16 *, 0xE);
    if (M2C_FIELD(*temp_r3, u32 (**)(void **), 0x24)(temp_r3) == 0U) {
        if (var_r26 & 0xFF00) {
            temp_r4 = arg1 << 0xF;
            fn_8018687C(arg1, temp_r4, 0U, temp_r4 + 0x40000, 0U);
        } else {
            fn_8018687C(arg1, arg1 << 0xF, 0U, 0U, 0U);
        }
    } else if (((s32) M2C_FIELD(arg2, s32 *, 4) == 6) || (var_r26 & 0xFF00)) {
        temp_r4_2 = arg1 << 0xF;
        fn_8018687C(arg1, temp_r4_2, 0U, temp_r4_2 + 0x80000, 0U);
    } else {
        fn_8018687C(arg1, arg1 << 0xF, 0U, 0U, 0U);
    }
    if (arg3 == 0) {
        var_r6 = M2C_FIELD(arg2, s32 *, 4);
    } else {
        var_r6 = M2C_FIELD(arg2, s32 *, 0x30);
    }
    fn_80186694((s32) arg1, (s32) temp_r31, (s32) temp_r30, var_r6);
    if ((u32) lbl_80386A88 != 0) {
        var_r25 = (var_r25 & 0xFFFE01FF) | lbl_80386A88;
    }
    if ((s32) lbl_80386A90 != 0) {
        var_r0 = (s8) (u8) (var_r25 >> 9U) + lbl_80386A90;
        if (var_r0 < -0x80) {
            var_r0 = -0x80;
        } else if (var_r0 > 0x7F) {
            var_r0 = 0x7F;
        }
        var_r25 = (var_r25 & ~0x1FE00) | ((var_r0 << 9) & 0x1FE00);
    }
    if ((u32) (lbl_80385958 + 0x10000) != 0xFFFF) {
        var_r26 = (var_r26 & 0xFFFFFF00) | lbl_80385958;
    }
    if ((u32) (lbl_80385960 + 0x10000) != 0xFFFF) {
        var_r26 = (var_r26 & 0xFFFF00FF) | lbl_80385960;
    }
    if (((u32) (lbl_80385950 + 0x10000) != 0xFFFF) && ((u32) (var_r25 & 0xE0) == 0xC0)) {
        var_r25 = (var_r25 & 0xFFE7FFFF) | lbl_80385950;
    }
    fn_80188CD8((s32) arg1, (s32) var_r25, (s32) var_r26);
    fn_80186B70(arg0, (u32) temp_r31, 0U, (u32) (u8) arg6, (u32) temp_r30, 0U, (u32) (u8) arg7);
    if (arg3 == 0) {
        fn_80186794((s32) arg1, M2C_FIELD(arg2, s32 *, 0x1C));
    } else {
        fn_80186794((s32) arg1, ((((u32) (temp_r31 * temp_r30) >> 1U) + 0x1F) & 0xFFFFFFE0) + M2C_FIELD(arg2, s32 *, 0x1C));
    }
}