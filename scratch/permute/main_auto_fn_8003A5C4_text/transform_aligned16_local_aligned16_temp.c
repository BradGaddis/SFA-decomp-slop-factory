#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8020A3D8;
__declspec(section ".data") extern M2C_UNK lbl_8020A418;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;
extern const f32 lbl_80387438;
extern const f32 lbl_8038743C;
extern const f32 lbl_80387448;
extern const f32 lbl_8038744C;
extern f32 lbl_80387450;
extern const f32 lbl_80387454;
extern const f32 lbl_80387458;
extern f32 lbl_8038745C;
extern f32 lbl_80387460;
extern const f32 lbl_80387464;
extern f32 lbl_80387468;
extern const f32 lbl_8038746C;
extern const f32 lbl_80387470;

u32 fn_8003A5C4(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    u8 sp_frame[112] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s32 *)(sp_frame - 0x10))
#define arg_sp14 (*(s8 *)(sp_frame - 0xC))
#define arg_sp18 (*(s32 *)(sp_frame - 0x8))
#define arg_sp1C (*(s32 *)(sp_frame - 0x4))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(s32 *)(sp_frame + 0x4))
#define arg_sp28 (*(s32 *)(sp_frame + 0x8))
#define arg_sp30 (*(s32 *)(sp_frame + 0x10))
#define arg_sp34 (*(s32 *)(sp_frame + 0x14))
#define arg_sp38 (*(s32 *)(sp_frame + 0x18))
#define arg_sp3C (*(s32 *)(sp_frame + 0x1C))
#define arg_sp40 (*(s32 *)(sp_frame + 0x20))
#define arg_sp44 (*(s32 *)(sp_frame + 0x24))
#define arg_sp48 (*(s32 *)(sp_frame + 0x28))
#define arg_sp4C (*(s32 *)(sp_frame + 0x2C))
#define arg_sp50 (*(s32 *)(sp_frame + 0x30))
#define arg_sp54 (*(s32 *)(sp_frame + 0x34))
#define arg_sp58 (*(s32 *)(sp_frame + 0x38))
#define arg_sp5C (*(s32 *)(sp_frame + 0x3C))
#define arg_sp60 (*(s32 *)(sp_frame + 0x40))
#define arg_sp64 (*(s32 *)(sp_frame + 0x44))
#define arg_sp68 (*(s32 *)(sp_frame + 0x48))
#define arg_sp6C (*(s32 *)(sp_frame + 0x4C))

    f32 *var_r21;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    f32 __attribute__((aligned(16))) temp_f4;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 var_f31;
    s16 temp_r3;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 var_r20;
    u32 *var_r4;

    var_r4 = M2C_FIELD(arg0, u32 **, 0xF8);
    if (var_r4 == NULL) {
        goto block_3;
    }
    if ((u32) *var_r4 != (u32) M2C_FIELD(arg0, u32 *, 0xFC)) {
        goto block_3;
    }
    goto block_4;
block_3:
    var_r4 = NULL;
block_4:
    if (var_r4 != NULL) {
        goto block_6;
    }
    return fn_8003CFD0((u32) &lbl_802B2900, arg0);
block_6:
    temp_f1 = M2C_FIELD(arg0, f32 *, 0xF0);
    if (!(temp_f1 > lbl_80387438)) {
        goto block_8;
    }
    M2C_FIELD(arg0, f32 *, 0xF0) = (f32) (temp_f1 - lbl_80385B08);
block_8:
    M2C_FIELD(arg0, f32 *, 0xEC) = (f32) -((lbl_8038744C * lbl_80385B08) - M2C_FIELD(arg0, f32 *, 0xEC));
    if (!(M2C_FIELD(arg0, f32 *, 0xEC) <= lbl_80387438)) {
        goto block_10;
    }
    return fn_8003CFD0((u32) &lbl_802B2900, arg0);
block_10:
    var_r21 = &arg_sp20;
    var_r20 = 0;
    arg_sp30 = M2C_FIELD(&lbl_8020A3D8, s32 *, 0);
    arg_sp34 = M2C_FIELD(&lbl_8020A3D8, s32 *, 4);
    arg_sp38 = M2C_FIELD(&lbl_8020A3D8, s32 *, 8);
    arg_sp3C = M2C_FIELD(&lbl_8020A3D8, s32 *, 0xC);
    arg_sp40 = M2C_FIELD(&lbl_8020A3D8, s32 *, 0x10);
    arg_sp44 = M2C_FIELD(&lbl_8020A3D8, s32 *, 0x14);
    arg_sp48 = M2C_FIELD(&lbl_8020A3D8, s32 *, 0x18);
    arg_sp4C = M2C_FIELD(&lbl_8020A3D8, s32 *, 0x1C);
    arg_sp50 = M2C_FIELD(&lbl_8020A3D8, s32 *, 0x20);
    arg_sp54 = M2C_FIELD(&lbl_8020A3D8, s32 *, 0x24);
    arg_sp58 = M2C_FIELD(&lbl_8020A3D8, s32 *, 0x28);
    arg_sp5C = M2C_FIELD(&lbl_8020A3D8, s32 *, 0x2C);
    arg_sp60 = M2C_FIELD(&lbl_8020A3D8, s32 *, 0x30);
    arg_sp64 = M2C_FIELD(&lbl_8020A3D8, s32 *, 0x34);
    arg_sp68 = M2C_FIELD(&lbl_8020A3D8, s32 *, 0x38);
    arg_sp6C = M2C_FIELD(&lbl_8020A3D8, s32 *, 0x3C);
    arg_sp20 = M2C_FIELD(&lbl_8020A418, f32 *, 0);
    arg_sp24 = M2C_FIELD(&lbl_8020A418, s32 *, 4);
    arg_sp28 = M2C_FIELD(&lbl_8020A418, s32 *, 8);
    goto loop_12;
block_11:
    var_r21 += 4;
    var_r20 += 1;
loop_12:
    if (var_r20 >= 2) {
        goto block_14;
    }
    if (M2C_FIELD(arg0, f32 *, 0xEC) < *var_r21) {
        goto block_11;
    }
block_14:
    temp_f0 = M2C_FIELD(arg0, f32 *, 0xEC);
    temp_f7 = temp_f0 - (&arg_sp20)[var_r20];
    if (!(temp_f7 > lbl_80387450)) {
        goto block_16;
    }
    temp_r0 = var_r20 * 0x10;
    arg_sp14 = (s8) (lbl_80387454 * *(&arg_sp30 + temp_r0));
    arg_sp14 = (s8) (lbl_80387454 * *(&arg_sp34 + temp_r0));
    arg_sp14 = (s8) (lbl_80387454 * *(&arg_sp38 + temp_r0));
    goto block_17;
block_16:
    temp_f7_2 = temp_f7 / lbl_80387450;
    temp_r0_2 = var_r20 * 0x10;
    temp_f4 = *(&arg_sp40 + temp_r0_2);
    temp_f5 = *(&arg_sp44 + temp_r0_2);
    temp_f6 = *(&arg_sp48 + temp_r0_2);
    arg_sp14 = (s8) (lbl_80387454 * ((temp_f7_2 * (*(&arg_sp30 + temp_r0_2) - temp_f4)) + temp_f4));
    arg_sp14 = (s8) (lbl_80387454 * ((temp_f7_2 * (*(&arg_sp34 + temp_r0_2) - temp_f5)) + temp_f5));
    arg_sp14 = (s8) (lbl_80387454 * ((temp_f7_2 * (*(&arg_sp38 + temp_r0_2) - temp_f6)) + temp_f6));
block_17:
    var_f31 = lbl_80387448;
    if (!(temp_f0 <= lbl_80387460)) {
        goto block_19;
    }
    var_f31 = -((lbl_80387458 * ((lbl_80387448 - fn_8015EFD0((s32) (lbl_8038745C * (lbl_80387460 - temp_f0)))) * lbl_80387464)) - var_f31);
block_19:
    temp_f2 = M2C_FIELD(arg0, f32 *, 0xEC);
    if (!(temp_f2 > lbl_8038746C)) {
        goto block_21;
    }
    var_f31 *= (lbl_80387468 - temp_f2) / lbl_8038743C;
block_21:
    if (!(temp_f2 <= lbl_8038743C)) {
        goto block_23;
    }
    var_f31 *= temp_f2 / lbl_8038743C;
block_23:
    arg_sp14 = (s8) (lbl_80387470 * var_f31);
    arg_sp10 = (s32) arg_sp14;
    arg_sp18 = M2C_FIELD(arg0, s32 *, 0xE4);
    arg_sp1C = M2C_FIELD(arg0, s32 *, 0xE8);
    fn_800D1834(&arg_sp18, &arg_sp10, -1);
    temp_r3 = M2C_FIELD(arg0, s16 *, 0x106);
    if (temp_r3 <= 0) {
        goto block_25;
    }
    M2C_FIELD(arg0, s16 *, 0x106) = (s16) (temp_r3 - 1);
block_25:
    return (u32) temp_r3;
}
