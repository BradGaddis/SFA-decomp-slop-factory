#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80171A34(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_80299A38;
extern "C" M2C_UNK lbl_80385BBC;
extern "C" f32 lbl_80385BC8;
extern "C" const f32 lbl_80386CEC;
extern "C" const f32 lbl_80386CF0;
extern "C" f32 lbl_80386CF4;
extern "C" f64 lbl_80386CF8;
extern "C" const f32 lbl_80386D08;
extern "C" const f32 lbl_80386D0C;
extern "C" const f32 lbl_80386D10;

extern "C" u32 fn_80015B38(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0, f32 farg1) {
    f64 __m2c_bw1;
    f64 __m2c_bw2;
    f64 __m2c_bw3;
    f64 __m2c_bw4;
    f64 __m2c_bw5;
    f64 __m2c_bw6;
    f64 __m2c_bw7;
    f64 __m2c_bw8;
    f64 __m2c_bw9;
    u8 *sp;
    u8 sp_frame[48] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))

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

    var_r3 = arg0;
    temp_r11 = -0x90 - ((s32) sp & 0xF);
    temp_r1 = sp + temp_r11;
    M2C_FIELD(0xFFFF40B0 + (s32) temp_r1, M2C_UNK *, 0) = (int) (arg_sp0);
    M2C_FIELD(temp_r1, u32 *, 0xC) = (u32) (arg1 ^ 0x80000000);
    M2C_FIELD(temp_r1, s32 *, 8) = 0x43300000;
    var_r10 = temp_r1 + 0xFFFF40C8;
    var_r8 = (short *) ((u8 *)&lbl_80299A38 + (var_r3 << 0xA));
    temp_r5 = var_r3 * 2;
    var_r7 = 0;
    __m2c_bw1 = (M2C_FIELD(temp_r1, s32 *, 8));
    temp_f0 = ((f32) (*( f64 *)(void *)&__m2c_bw1) - (f32) lbl_80386CF8) * lbl_80385BC8;
    goto loop_2;
block_1:
    var_r7 += 1;
    var_r8 += 4;
loop_2:
    M2C_FIELD(temp_r1, s32 *, 8) = 0x43300000;
    M2C_FIELD(temp_r1, u32 *, 0xC) = (u32) (*var_r8 ^ 0x80000000);
    __m2c_bw2 = (M2C_FIELD(temp_r1, s32 *, 8));
    if (!(((f32) (*( f64 *)(void *)&__m2c_bw2) - (f32) lbl_80386CF8) <= temp_f0)) {
        goto block_4;
    }
    if (var_r7 < (s16) *((u8 *)&lbl_80385BBC + temp_r5)) {
        goto block_1;
    }
block_4:
    if (var_r7 >= (s16) *((u8 *)&lbl_80385BBC + temp_r5)) {
        goto block_15;
    }
    var_r3 ^= 0x80000000;
    M2C_FIELD(temp_r1, u32 *, 0xC) = var_r3;
    var_r9 = 0;
    var_r4 = 0;
    M2C_FIELD(temp_r1, s32 *, 8) = 0x43300000;
    __m2c_bw3 = (M2C_FIELD(temp_r1, s32 *, 8));
    temp_f30 = (lbl_80386CF4 * ((f32) (*( f64 *)(void *)&__m2c_bw3) - (f32) lbl_80386CF8)) + farg0;
    goto loop_12;
block_6:
    temp_r25 = M2C_FIELD(var_r8, s16 *, 2);
    temp_r27 = temp_r25 >> 8;
    temp_r26 = temp_r25 >> 4;
    M2C_FIELD(temp_r1, s32 *, 0x10) = 0x43300000;
    M2C_FIELD(temp_r1, s32 *, 0x18) = 0x43300000;
    if (M2C_FIELD(temp_r1, s32 *, 0x18)) M2C_FIELD(temp_r1, s32 *, 0x14) = (s32) (((temp_r26 & 0xF0) + (temp_r27 & 0xF)) ^ 0x80000000);
    M2C_FIELD(temp_r1, s32 *, 0x1C) = (s32) (((temp_r25 & 0xF0) + (temp_r26 & 0xF)) ^ 0x80000000);
    M2C_FIELD(temp_r1, s32 *, 0x24) = (s32) ((((temp_r25 * 0x10) & 0xF0) + (temp_r25 & 0xF)) ^ 0x80000000);
    __m2c_bw4 = (M2C_FIELD(temp_r1, s32 *, 0x10));
    temp_f12 = ((f32) (*( f64 *)(void *)&__m2c_bw4) - (f32) lbl_80386CF8) / lbl_80386CF0;
    M2C_FIELD(temp_r1, s32 *, 0x20) = 0x43300000;
    M2C_FIELD(temp_r1, u32 *, 0xC) = (u32) (((temp_r27 & 0xF0) + (((u32) temp_r25 >> 0xCU) & 0xF)) ^ 0x80000000);
    M2C_FIELD(temp_r1, s32 *, 8) = 0x43300000;
    M2C_FIELD(var_r10, f32 *, 0x10) = temp_f12;
    __m2c_bw5 = (M2C_FIELD(temp_r1, s32 *, 0x18));
    temp_f13 = ((f32) (*( f64 *)(void *)&__m2c_bw5) - (f32) lbl_80386CF8) / lbl_80386CF0;
    M2C_FIELD(temp_r1, s32 *, 0x24) = (s32) (M2C_FIELD(var_r8, s16 *, -4) ^ 0x80000000);
    M2C_FIELD(temp_r1, s32 *, 0x20) = 0x43300000;
    M2C_FIELD(temp_r1, s32 *, 0x1C) = (s32) (M2C_FIELD(var_r8, s16 *, 0) ^ 0x80000000);
    M2C_FIELD(temp_r1, s32 *, 0x18) = 0x43300000;
    __m2c_bw6 = (M2C_FIELD(temp_r1, s32 *, 0x20));
    temp_f31 = ((f32) (*( f64 *)(void *)&__m2c_bw6) - (f32) lbl_80386CF8) / lbl_80386CF0;
    M2C_FIELD(var_r10, f32 *, 0x14) = temp_f13;
    __m2c_bw7 = (M2C_FIELD(temp_r1, s32 *, 8));
    temp_f10 = ((f32) (*( f64 *)(void *)&__m2c_bw7) - (f32) lbl_80386CF8) / lbl_80386CF0;
    M2C_FIELD(var_r10, f32 *, 0x18) = temp_f31;
    M2C_FIELD(var_r10, f32 *, 0x1C) = temp_f10;
    M2C_FIELD(var_r10, f32 *, 8) = (f32) lbl_80386CEC;
    __m2c_bw8 = (M2C_FIELD(temp_r1, s32 *, 0x20));
    temp_f5 = ((f32) (*( f64 *)(void *)&__m2c_bw8) - (f32) lbl_80386CF8) - temp_f0;
    M2C_FIELD(var_r10, f32 *, 0x20) = (f32) lbl_80386D08;
    __m2c_bw9 = (M2C_FIELD(temp_r1, s32 *, 0x18));
    var_f28 = ((f32) (*( f64 *)(void *)&__m2c_bw9) - (f32) lbl_80386CF8) - temp_f0;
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
    if (!(temp_f5 < lbl_80386D10)) {
        goto block_8;
    }
    var_f1 = lbl_80386D10;
block_8:
    if (!(var_f28 >= lbl_80385BC8)) {
        goto block_10;
    }
    var_f28 = lbl_80385BC8;
    var_r9 = 1;
block_10:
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
    if (var_r7 < (s32) var_r3) {
        goto loop_12;
    }
    var_r9 = 1;
loop_12:
    if (var_r9 == 0) {
        goto block_6;
    }
    if ((var_r4 < 4) != 0) {
        goto block_15;
    }
    var_r3 = fn_80171A34((u32) (temp_r1 + 0xFFFF40C8), (u32) var_r4, 0x100005E2U, 0x01000204U);
block_15:
    return var_r3;
}
