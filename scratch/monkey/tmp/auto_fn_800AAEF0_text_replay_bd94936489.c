#include "types.h"

extern M2C_UNK fn_80011CCC();          /* extern */
extern M2C_UNK memcpy();            /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8029A8B0;
extern s32 lbl_80385194;
extern const f32 lbl_80388E88;
extern const f32 lbl_80388E8C;
extern f32 lbl_80388E90;
extern f32 lbl_80388E94;
extern const f32 lbl_80388EEC;
extern const f32 lbl_80388EF0;
extern const f32 lbl_80388EF4;
extern const f32 lbl_80388EF8;
extern f32 lbl_80388EFC;

u32 fn_800AAEF0(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    f32 __m2c_bw4;
    u8 sp_frame[144] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s16 *)(sp_frame - 0x10))
#define arg_sp14 (*(u16 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp1C (*(f32 *)(sp_frame - 0x4))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x10))
#define arg_sp70 (*(M2C_UNK *)(sp_frame + 0x50))

    s32 var_r0;
    s32 var_r0_2;
    s32 var_r30;
    s32 var_r30_2;
    s32 var_r3_2;
    s32 var_r3_3;
    u32 temp_ret;
    u32 var_r3;
    u8 *temp_r30;

    if ((s16) M2C_FIELD(&lbl_8029A8B0, s16 *, 0x56) >= -0x32) {
        goto block_2;
    }
    var_r3_2 = M2C_FIELD(&lbl_8029A8B0, s16 *, 0x56) + 0x32;
    goto block_3;
block_2:
    var_r3_2 = (M2C_FIELD(&lbl_8029A8B0, s16 *, 0x56) - 0x32) & ((((u32) M2C_FIELD(&lbl_8029A8B0, s16 *, 0x56) >> 0x1FU) - 0) - !M2C_CARRY);
block_3:
    M2C_FIELD(arg0, s32 *, 0x234) = (s32) -((lbl_80388EEC * (f32) var_r3_2) - (f32) M2C_FIELD(arg0, s32 *, 0x234));
    if ((s16) M2C_FIELD(&lbl_8029A8B0, s16 *, 0x58) >= -0x32) {
        goto block_5;
    }
    var_r3_3 = M2C_FIELD(&lbl_8029A8B0, s16 *, 0x58) + 0x32;
    goto block_6;
block_5:
    var_r3_3 = (M2C_FIELD(&lbl_8029A8B0, s16 *, 0x58) - 0x32) & ((((u32) M2C_FIELD(&lbl_8029A8B0, s16 *, 0x58) >> 0x1FU) - 0) - !M2C_CARRY);
block_6:
    M2C_FIELD(arg0, s32 *, 0x230) = (s32) -((lbl_80388EEC * (f32) var_r3_3) - (f32) M2C_FIELD(arg0, s32 *, 0x230));
    if ((s16) M2C_FIELD(&lbl_8029A8B0, s16 *, 0x70) >= -0x32) {
        goto block_8;
    }
    var_r0 = M2C_FIELD(&lbl_8029A8B0, s16 *, 0x70) + 0x32;
    goto block_9;
block_8:
    var_r0 = (M2C_FIELD(&lbl_8029A8B0, s16 *, 0x70) - 0x32) & ((((u32) M2C_FIELD(&lbl_8029A8B0, s16 *, 0x70) >> 0x1FU) - 0) - !M2C_CARRY);
block_9:
    M2C_FIELD(arg0, f32 *, 0x204) = (f32) -((lbl_80388EF0 * (f32) var_r0) - M2C_FIELD(arg0, f32 *, 0x204));
    if ((s16) M2C_FIELD(&lbl_8029A8B0, s16 *, 0x6E) >= -0x32) {
        goto block_11;
    }
    var_r0_2 = M2C_FIELD(&lbl_8029A8B0, s16 *, 0x6E) + 0x32;
    goto block_12;
block_11:
    var_r0_2 = (M2C_FIELD(&lbl_8029A8B0, s16 *, 0x6E) - 0x32) & ((((u32) M2C_FIELD(&lbl_8029A8B0, s16 *, 0x6E) >> 0x1FU) - 0) - !M2C_CARRY);
block_12:
    M2C_FIELD(arg0, f32 *, 0x204) = (f32) ((lbl_80388EF0 * (f32) var_r0_2) + M2C_FIELD(arg0, f32 *, 0x204));
    if ((s16) M2C_FIELD(&lbl_8029A8B0, s16 *, 0x5A) >= -0x32) {
        goto block_14;
    }
    var_r30 = M2C_FIELD(&lbl_8029A8B0, s16 *, 0x5A) + 0x32;
    goto block_15;
block_14:
    var_r30 = (M2C_FIELD(&lbl_8029A8B0, s16 *, 0x5A) - 0x32) & ((((u32) M2C_FIELD(&lbl_8029A8B0, s16 *, 0x5A) >> 0x1FU) - 0) - !M2C_CARRY);
block_15:
    if (var_r30 == 0) {
        goto block_17;
    }
    M2C_FIELD(arg0, f32 *, 0x200) = (f32) ((lbl_80388EF4 * ((f32) var_r30 * fn_8015EFD0(M2C_FIELD(arg0, s32 *, 0x234)))) + M2C_FIELD(arg0, f32 *, 0x200));
    M2C_FIELD(arg0, f32 *, 0x208) = (f32) -((lbl_80388EF4 * ((f32) var_r30 * fn_8015F068(M2C_FIELD(arg0, s32 *, 0x234)))) - M2C_FIELD(arg0, f32 *, 0x208));
block_17:
    if ((s16) M2C_FIELD(&lbl_8029A8B0, s16 *, 0x5C) >= -0x32) {
        goto block_19;
    }
    var_r30_2 = M2C_FIELD(&lbl_8029A8B0, s16 *, 0x5C) + 0x32;
    goto block_20;
block_19:
    var_r30_2 = (M2C_FIELD(&lbl_8029A8B0, s16 *, 0x5C) - 0x32) & ((((u32) M2C_FIELD(&lbl_8029A8B0, s16 *, 0x5C) >> 0x1FU) - 0) - !M2C_CARRY);
block_20:
    if (var_r30_2 == 0) {
        goto block_22;
    }
    M2C_FIELD(arg0, f32 *, 0x200) = (f32) -((lbl_80388EF4 * ((f32) var_r30_2 * fn_8015F068(M2C_FIELD(arg0, s32 *, 0x234)))) - M2C_FIELD(arg0, f32 *, 0x200));
    M2C_FIELD(arg0, f32 *, 0x208) = (f32) -((lbl_80388EF4 * ((f32) var_r30_2 * fn_8015EFD0(M2C_FIELD(arg0, s32 *, 0x234)))) - M2C_FIELD(arg0, f32 *, 0x208));
block_22:
    fn_8017703C(lbl_80388E88, lbl_80388E88, lbl_80388E90, lbl_80388E94, lbl_80388E88, lbl_80388E8C);
    fn_8015CD34();
    fn_8015D1C4();
    fn_8015D840();
    __m2c_bw2 = (fn_8015D660(M2C_FIELD(arg0, u32 *, 0x238)));
    __m2c_bw1 = (fn_8015D484((u32) M2C_FIELD(arg0, s32 *, 0x234), (*( f32 *)(void *)&__m2c_bw2)));
    fn_8015D2A4((u32) M2C_FIELD(arg0, s32 *, 0x230), (*( f32 *)(void *)&__m2c_bw1));
    fn_8015E974(arg0 + 0x210, arg0 + 0x100);
    fn_8015D1C4();
    __m2c_bw4 = (fn_8015D660(M2C_FIELD(arg0, u32 *, 0x238)));
    __m2c_bw3 = (fn_8015D484((u32) M2C_FIELD(arg0, s32 *, 0x234), (*( f32 *)(void *)&__m2c_bw4)));
    fn_8015D2A4((u32) M2C_FIELD(arg0, s32 *, 0x230), (*( f32 *)(void *)&__m2c_bw3));
    fn_8015E974(arg0 + 0x220, arg0 + 0x110);
    fn_8015CD98();
    fn_801800C4(arg0 + 0x200, arg0 + 0x210, arg0 + 0x220);
    temp_r30 = (unsigned char *) (fn_8003E944(0) + 0x40);
    arg_sp18 = M2C_FIELD(arg0, f32 *, 0x200);
    arg_sp1C = M2C_FIELD(arg0, f32 *, 0x204);
    arg_sp20 = M2C_FIELD(arg0, f32 *, 0x208);
    arg_sp10 = (s16) M2C_FIELD(arg0, s32 *, 0x230);
    arg_sp10 = (s16) M2C_FIELD(arg0, s32 *, 0x234);
    arg_sp14 = (s16) M2C_FIELD(arg0, u32 *, 0x238);
    fn_800138A0((u32) &arg_sp70, (u32) &arg_sp10, 0U, (u32) &arg_sp18);
    fn_80011CCC(&arg_sp30, &arg_sp70);
    memcpy(temp_r30 + 0x50, &arg_sp30, 0x40);
    M2C_FIELD(temp_r30, f32 *, 0x1C) = (f32) M2C_FIELD(arg0, s32 *, 0xF8);
    M2C_FIELD(temp_r30, f32 *, 0x3C) = (f32) ((lbl_80388EF8 * (f32) M2C_FIELD(arg0, s32 *, 0xF8)) / lbl_80388EFC);
    M2C_FIELD(temp_r30, f32 *, 0x2C) = (f32) lbl_80388E88;
    M2C_FIELD(temp_r30, f32 *, 0x30) = (f32) lbl_80388E88;
    M2C_FIELD(temp_r30, f32 *, 0x34) = (f32) lbl_80388E90;
    M2C_FIELD(temp_r30, f32 *, 0x38) = (f32) lbl_80388E94;
    temp_ret = fn_800182F0((u32) temp_r30, 0U);
    var_r3 = temp_ret;
    lbl_80385194 = 1;
    if (M2C_FIELD(arg0, s32 *, 0x250) & 0x200) {
        goto block_24;
    }
    var_r3 = fn_8008ADC0(0U, (*( f32 *)(void *)&(temp_ret)));
block_24:
    return var_r3;
}
