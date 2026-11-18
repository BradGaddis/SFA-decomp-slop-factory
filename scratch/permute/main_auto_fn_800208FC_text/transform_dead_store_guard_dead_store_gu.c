#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80223480;
extern f32 lbl_80385CB8;
extern u8 lbl_80385CBC;
extern const f32 lbl_80386F4C;
extern const f32 lbl_80386F50;
extern f32 lbl_80386F54;
extern f32 lbl_80386F58;
extern const f32 lbl_80386F60;

u32 fn_800208FC(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    f32 __m2c_bw1;
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x40))
#define arg_sp10 (*(s32 *)(sp_frame - 0x30))
#define arg_sp14 (*(s32 *)(sp_frame - 0x2C))
#define arg_sp20 (*(f32 *)(sp_frame - 0x20))
#define arg_sp24 (*(f32 *)(sp_frame - 0x1C))
#define arg_sp28 (*(f32 *)(sp_frame - 0x18))
#define arg_sp30 (*(M2C_UNK *)(sp_frame - 0x10))

    f32 temp_f1;
    f32 temp_f30;
    f32 __attribute__((aligned(16))) var_f1;
    f32 var_f30;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r4;
    s32 temp_r5;
    u16 var_r28;
    u32 temp_ret;

    fn_8015E8A8(&arg_sp30, (void *) arg1, arg0 + 0x80);
    __m2c_bw1 = (fn_80020510());
    temp_f1 = (*( f32 *)(void *)&__m2c_bw1);
    fn_800319F0((u32) &arg_sp14, (u32) &arg_sp10, (u32) &arg_sp30, temp_f1);
    temp_r3 = M2C_FIELD(arg2, s32 *, 0x38);
    if (arg_sp14 > temp_r3) {
        arg_sp14 = temp_r3;
    }
    temp_r3_2 = M2C_FIELD(arg2, s32 *, 0x3C);
    if (arg_sp14 < temp_r3_2) {
        arg_sp14 = temp_r3_2;
    }
    M2C_FIELD(arg0, u32 *, 0x90) = fn_80031934(M2C_FIELD(arg0, u32 *, 0x90), (u32) arg_sp14, (u32) M2C_FIELD(arg2, s16 *, 0x40), 0U);
    temp_r4 = M2C_FIELD(arg0, s32 *, 0x94);
    var_r28 = arg_sp10 - temp_r4;
    if ((s32) var_r28 >= 0x8000) {
        var_r28 += 0xFFFF0000;
    }
    if ((s8) lbl_80385CBC == 0) {
        lbl_80385CBC = 1;
        lbl_80385CB8 = lbl_80386F4C;
    }
    temp_f30 = lbl_80386F54 - (f32) fabs((f32) var_r28 / lbl_80386F50);
    if ((temp_f1 / lbl_80385CB8) > lbl_80386F58) {

    }
    M2C_FIELD(arg2, f32 *, 0x10) = fn_800317AC(0x96, temp_r4);
    temp_r5 = M2C_FIELD(arg2, s32 *, 0x30);
    var_f30 = ((f32) fabs(temp_f30) * (f32) (M2C_FIELD(arg2, s32 *, 0x34) - temp_r5)) + (f32) temp_r5;
    if ((s32) var_r28 < 0) {
        var_f30 = -var_f30;
    }
    M2C_FIELD(arg0, u32 *, 0x98) = fn_80031934(M2C_FIELD(arg0, u32 *, 0x98), (u32) (s32) (lbl_80386F60 * var_f30), 0x1AEU, 0U);
    M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) + (s32) var_f30);
    fn_8015D1C4();
    temp_ret = fn_8015D484((u32) M2C_FIELD(arg0, s32 *, 0x94));
    fn_8015D2A4(M2C_FIELD(arg0, u32 *, 0x90), (u32) (u64) temp_ret, (*( f32 *)(void *)&(temp_ret)));
    fn_8015EAE8(arg2 + 0x20, &lbl_80223480);
    fn_8015E8DC(&arg_sp20, arg2 + 0x20);
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + arg_sp20);
    if (M2C_FIELD(arg0, f32 *, 0x80)) M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg_sp24);
    var_f1 = M2C_FIELD(arg0, f32 *, 0x88);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (var_f1 + arg_sp28);
    if (arg3 != 0) {
        M2C_FIELD(arg3, f32 *, 0) = temp_f1;
        var_f1 = fn_8015ECBC(&arg_sp30, arg2 + 0x20);
        M2C_FIELD(arg3, f32 *, 4) = var_f1;
    }
    return (*( u32 *)(void *)&(var_f1));
}
