#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80171A34(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_80299A38;
extern "C" M2C_UNK lbl_80385BBC;
extern "C" f32 lbl_80385BC8;
extern "C" const f32 lbl_80386CEC;
extern "C" const f32 lbl_80386CF0;
extern "C" const f32 lbl_80386CF4;
extern "C" f64 lbl_80386CF8;
extern "C" const f32 lbl_80386D08;
extern "C" const f32 lbl_80386D0C;
extern "C" const f32 lbl_80386D10;

extern "C" u32 fn_80015B38(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0, f32 farg1, void * __restrict arg_sp0) {
    void *self = arg_sp0;
    f32 temp_f0;
    f32 temp_f10;
    f32 temp_f12;
    f32 temp_f13;
    f32 temp_f1;
    f32 temp_f28;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f5;
    f32 var_f1;
    f32 var_f28;
    s16 *var_r8;
    s16 temp_r25;
    s32 temp_r11;
    s32 temp_r26;
    s32 temp_r27;
    s32 temp_r5;
    s32 var_r4;
    s32 var_r7;
    s32 var_r9;
    u32 var_r3;
    u8 *temp_r1;
    u8 *var_r10;

    u8 *sp;
    u32 saved_reg_f28;
    u32 saved_reg_f29;
    u32 saved_reg_f30;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    var_r3 = arg0;
    temp_r11 = -0x90 - ((s32) sp & 0xF);
    temp_r1 = sp + temp_r11;
    *(sp + temp_r11) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(sp, f64 *, -0x30) = (f64) saved_reg_f29;
    M2C_FIELD(sp, f64 *, -0x40) = (f64) saved_reg_f28;
    M2C_FIELD(0xFFFF40B0 + (s32) temp_r1, M2C_UNK *, 0) = (int) (self);
    M2C_FIELD(temp_r1, u32 *, 0xC) = (u32) (arg1 ^ 0x80000000);
    M2C_FIELD(temp_r1, s32 *, 8) = 0x43300000;
    var_r10 = temp_r1 + 0xFFFF40C8;
    var_r8 = (short *) ((u8 *)&lbl_80299A38 + (var_r3 << 0xA));
    temp_r5 = var_r3 * 2;
    var_r7 = 0;
    temp_f0 = ((f32) M2C_BITWISE(f64, M2C_FIELD(temp_r1, s32 *, 8)) - (f32) lbl_80386CF8) * lbl_80385BC8;
loop_2:
    M2C_FIELD(temp_r1, s32 *, 8) = 0x43300000;
    M2C_FIELD(temp_r1, u32 *, 0xC) = (u32) (*var_r8 ^ 0x80000000);
    ((s32)0);
    if ((((f32) M2C_BITWISE(f64, M2C_FIELD(temp_r1, s32 *, 8)) - (f32) lbl_80386CF8) == temp_f0) && (var_r7 < (s16) *((u8 *)&lbl_80385BBC + temp_r5))) {
        var_r7 += 1;
        var_r8 += 4;
        goto loop_2;
    }
    if (var_r7 < (s16) *((u8 *)&temp_r5 + lbl_80385BBC)) {
        var_r3 ^= 0x80000000;
        M2C_FIELD(temp_r1, u32 *, 0xC) = var_r3;
        var_r9 = 0;
        var_r4 = 0;
        M2C_FIELD(temp_r1, s32 *, 8) = 0x43300000;
        temp_f30 = (lbl_80386CF4 * ((f32) M2C_BITWISE(f64, M2C_FIELD(temp_r1, s32 *, 8)) - (f32) lbl_80386CF8)) + farg0;
loop_12:
        if (var_r9 == 0) {
            temp_r25 = M2C_FIELD(var_r8, s16 *, 2);
            temp_r27 = temp_r25 >> 8;
            temp_r26 = temp_r25 >> 4;
            M2C_FIELD(temp_r1, s32 *, 0x10) = 0x43300000;
            M2C_FIELD(temp_r1, s32 *, 0x18) = 0x43300000;
            M2C_FIELD(temp_r1, s32 *, 0x14) = (s32) (((temp_r26 & 0xF0) + (temp_r27 & 0xF)) ^ 0x80000000);
            M2C_FIELD(temp_r1, s32 *, 0x1C) = (s32) (((temp_r25 & 0xF0) + (temp_r26 & 0xF)) ^ 0x80000000);
            M2C_FIELD(temp_r1, s32 *, 0x24) = (s32) ((((temp_r25 * 0x10) & 0xF0) + (temp_r25 & 0xF)) ^ 0x80000000);
            temp_f12 = ((f32) M2C_BITWISE(f64, M2C_FIELD(temp_r1, s32 *, 0x10)) - (f32) lbl_80386CF8) / lbl_80386CF0;
            M2C_FIELD(temp_r1, s32 *, 0x20) = 0x43300000;
            M2C_FIELD(temp_r1, u32 *, 0xC) = (u32) (((temp_r27 & 0xF0) + (((u32) temp_r25 >> 0xCU) & 0xF)) ^ 0x80000000);
            M2C_FIELD(temp_r1, s32 *, 8) = 0x43300000;
            M2C_FIELD(var_r10, f32 *, 0x10) = temp_f12;
            temp_f13 = ((f32) M2C_BITWISE(f64, M2C_FIELD(temp_r1, s32 *, 0x18)) - (f32) lbl_80386CF8) / lbl_80386CF0;
            M2C_FIELD(temp_r1, s32 *, 0x24) = (s32) (M2C_FIELD(var_r8, s16 *, -4) ^ 0x80000000);
            M2C_FIELD(temp_r1, s32 *, 0x20) = 0x43300000;
            M2C_FIELD(temp_r1, s32 *, 0x1C) = (s32) (M2C_FIELD(var_r8, s16 *, 0) ^ 0x80000000);
            M2C_FIELD(temp_r1, s32 *, 0x18) = 0x43300000;
            temp_f31 = ((f32) M2C_BITWISE(f64, M2C_FIELD(temp_r1, s32 *, 0x20)) - (f32) lbl_80386CF8) / lbl_80386CF0;
            M2C_FIELD(var_r10, f32 *, 0x14) = temp_f13;
            temp_f10 = ((f32) M2C_BITWISE(f64, M2C_FIELD(temp_r1, s32 *, 8)) - (f32) lbl_80386CF8) / lbl_80386CF0;
            M2C_FIELD(var_r10, f32 *, 0x18) = temp_f31;
            M2C_FIELD(var_r10, f32 *, 0x1C) = temp_f10;
            M2C_FIELD(var_r10, f32 *, 8) = (f32) lbl_80386CEC;
            temp_f5 = ((f32) M2C_BITWISE(f64, M2C_FIELD(temp_r1, s32 *, 0x20)) - (f32) lbl_80386CF8) - temp_f0;
            M2C_FIELD(var_r10, f32 *, 0x20) = (f32) lbl_80386D08;
            var_f28 = ((f32) M2C_BITWISE(f64, M2C_FIELD(temp_r1, s32 *, 0x18)) - (f32) lbl_80386CF8) - temp_f0;
            M2C_FIELD(var_r10, f32 *, 0x24) = (f32) lbl_80386D0C;
            var_f1 = temp_f5;
            M2C_FIELD(var_r10, f32 *, 0x40) = temp_f12;
            M2C_FIELD(var_r10, f32 *, 0x44) = temp_f13;
            M2C_FIELD(var_r10, f32 *, 0x48) = temp_f31;
            M2C_FIELD(var_r10, f32 *, 0x4C) = temp_f10;
            M2C_FIELD(var_r10, f32 *, 0x38) = (f32) lbl_80386CEC;
            M2C_FIELD(var_r10, f32 *, 0x50) = (f32) lbl_80386D08;
            M2C_FIELD(var_r10, f32 *, 0x54) = (f32) lbl_80386D0C;
            M2C_FIELD(var_r10, f32 *, 0x70) = temp_f12;
            M2C_FIELD(var_r10, f32 *, 0x74) = temp_f13;
            M2C_FIELD(var_r10, f32 *, 0x78) = temp_f31;
            M2C_FIELD(var_r10, f32 *, 0x7C) = temp_f10;
            M2C_FIELD(var_r10, f32 *, 0x68) = (f32) lbl_80386CEC;
            M2C_FIELD(var_r10, f32 *, 0x80) = (f32) lbl_80386D08;
            M2C_FIELD(var_r10, f32 *, 0x84) = (f32) lbl_80386D0C;
            M2C_FIELD(var_r10, f32 *, 0xA0) = temp_f12;
            M2C_FIELD(var_r10, f32 *, 0xA4) = temp_f13;
            M2C_FIELD(var_r10, f32 *, 0xA8) = temp_f31;
            M2C_FIELD(var_r10, f32 *, 0xAC) = temp_f10;
            M2C_FIELD(var_r10, f32 *, 0x98) = (f32) lbl_80386CEC;
            M2C_FIELD(var_r10, f32 *, 0xB0) = (f32) lbl_80386D08;
            M2C_FIELD(var_r10, f32 *, 0xB4) = (f32) lbl_80386D0C;
            if (temp_f5 < lbl_80386D10) {
                var_f1 = lbl_80386D10;
            }
            ((s32)0);
            if (var_f28 == lbl_80385BC8) {
                var_f28 = lbl_80385BC8;
                var_r9 = 1;
            }
            temp_f1 = var_f1 + farg1;
            M2C_FIELD(var_r10, f32 *, 0) = temp_f30;
            temp_f28 = var_f28 + farg1;
            var_r3 = (u32) *((u8 *)&lbl_80385BBC + temp_r5);
            var_r7 += 1;
            var_r4 += 4;
            M2C_FIELD(var_r10, f32 *, 4) = temp_f1;
            var_r8 += 4;
            M2C_FIELD(var_r10, f32 *, 0x30) = (f32) ((lbl_80386CF4 + temp_f30) - lbl_80386CEC);
            M2C_FIELD(var_r10, f32 *, 0x34) = temp_f1;
            M2C_FIELD(var_r10, f32 *, 0x60) = temp_f30;
            M2C_FIELD(var_r10, f32 *, 0x64) = temp_f28;
            M2C_FIELD(var_r10, f32 *, 0x90) = (f32) M2C_FIELD(var_r10, f32 *, 0x30);
            M2C_FIELD(var_r10, f32 *, 0x94) = temp_f28;
            var_r10 += 0xC0;
            if (var_r7 >= (s32) var_r3) {
                var_r9 = 1;
            }
            goto loop_12;
        }
        if (var_r4 >= 4) {
            var_r3 = fn_80171A34((u32) (temp_r1 + 0xFFFF40C8), (u32) var_r4, 0x100005E2U, 0x01000204U);
        }
    }
    return var_r3;
}
