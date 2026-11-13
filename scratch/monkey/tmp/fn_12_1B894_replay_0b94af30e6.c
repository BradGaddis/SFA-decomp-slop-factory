#include "types.h"

extern void fn_12_1BC8C();
extern void fn_12_1BD54();
extern void fn_12_1C610();
__declspec(section ".data") extern s32 lbl_12_rodata_B14;
__declspec(section ".data") extern s32 lbl_12_rodata_B18;
__declspec(section ".data") extern const f32 lbl_12_rodata_B1C;
__declspec(section ".data") extern const f32 lbl_12_rodata_B20;
extern M2C_UNK lbl_802B2900;

extern void fn_801239BC();
u32 fn_12_1B894(s32 arg0, s32 arg1, void *arg2, void *arg3, void *arg4, void *arg5, f32 farg0, f32 farg1) {
    u8 sp_frame[224] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame + 0x10 - 0x20))
#define arg_sp10 (*(s32 *)(sp_frame + 0x10 - 0x10))
#define arg_sp14 (*(s32 *)(sp_frame + 0x10 - 0xC))
#define arg_sp18 (*(s32 *)(sp_frame + 0x10 - 0x8))
#define arg_sp1C (*(s32 *)(sp_frame + 0x10 - 0x4))
#define arg_sp20 (*(s32 *)(sp_frame + 0x10 + 0x0))
#define arg_sp24 (*(s32 *)(sp_frame + 0x10 + 0x4))
#define arg_sp28 (*(s32 *)(sp_frame + 0x10 + 0x8))
#define arg_sp2C (*(s32 *)(sp_frame + 0x10 + 0xC))
#define arg_sp30 (*(s32 *)(sp_frame + 0x10 + 0x10))
#define arg_sp34 (*(s32 *)(sp_frame + 0x10 + 0x14))
#define arg_sp38 (*(s32 *)(sp_frame + 0x10 + 0x18))
#define arg_sp3C (*(s32 *)(sp_frame + 0x10 + 0x1C))
#define arg_sp40 (*(s32 *)(sp_frame + 0x10 + 0x20))
#define arg_sp44 (*(s32 *)(sp_frame + 0x10 + 0x24))
#define arg_sp48 (*(s32 *)(sp_frame + 0x10 + 0x28))
#define arg_sp4C (*(s32 *)(sp_frame + 0x10 + 0x2C))
#define arg_sp50 (*(s32 *)(sp_frame + 0x10 + 0x30))
#define arg_sp54 (*(s32 *)(sp_frame + 0x10 + 0x34))
#define arg_sp58 (*(s32 *)(sp_frame + 0x10 + 0x38))
#define arg_sp5C (*(s32 *)(sp_frame + 0x10 + 0x3C))
#define arg_sp60 (*(f32 *)(sp_frame + 0x10 + 0x40))
#define arg_sp64 (*(f32 *)(sp_frame + 0x10 + 0x44))
#define arg_sp68 (*(f32 *)(sp_frame + 0x10 + 0x48))
#define arg_sp70 (*(f32 *)(sp_frame + 0x10 + 0x50))
#define arg_sp74 (*(f32 *)(sp_frame + 0x10 + 0x54))
#define arg_sp78 (*(f32 *)(sp_frame + 0x10 + 0x58))

    f32 temp_f1;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;
    u32 temp_r3;
    u32 temp_ret;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    u8 *temp_r3_4;

    if ((temp_r3 = (u32) fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x400)) == 0) {
        goto block_2;
    }
    fn_8002010C(temp_r3, 4, 26);
    M2C_FIELD(temp_r3, s16 *, 0xC8) = 0x4100;
    M2C_FIELD(temp_r3, u32 (**)(void *, void *, void *), 0xC4) = (unsigned int (*)(void *, void *, void *)) &fn_801239BC;
    M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_12_1BD54);
    M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *) (&fn_12_1C610);
    M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = (int *) (&fn_12_1BC8C);
    M2C_FIELD(temp_r3, s32 *, 0x150) = arg0;
    M2C_FIELD(temp_r3, u8 ***, 0x154) = (unsigned char **) ((s32) M2C_FIELD(arg0, M2C_UNK *, 0));
    M2C_FIELD(temp_r3, s32 *, 0x158) = arg1;
    M2C_FIELD(temp_r3, u16 *, 0x100) = 0x9080U;
    M2C_FIELD(temp_r3, s32 *, 0xA8) = 0x16BE;
    fn_8001F4C0((void *) temp_r3, 0x3C);
    temp_r3_2 = (unsigned char *) (temp_r3 + 0x190);
    M2C_FIELD(temp_r3, s16 *, 0xE4) = 1;
    temp_f5 = M2C_FIELD(arg2, f32 *, 0);
    temp_f4 = M2C_FIELD(arg2, f32 *, 4);
    M2C_FIELD(temp_r3, f32 *, 0x80) = temp_f5;
    temp_f3 = M2C_FIELD(arg2, f32 *, 8);
    M2C_FIELD(temp_r3, f32 *, 0x84) = temp_f4;
    M2C_FIELD(temp_r3, f32 *, 0x88) = temp_f3;
    M2C_FIELD(temp_r3, s32 *, 0x90) = (s32) M2C_FIELD(arg3, s32 *, 0);
    M2C_FIELD(temp_r3, s32 *, 0x94) = (s32) M2C_FIELD(arg3, s32 *, 4);
    M2C_FIELD(temp_r3, s32 *, 0x98) = (s32) M2C_FIELD(arg3, s32 *, 8);
    M2C_FIELD(temp_r3, f32 *, 0x160) = temp_f5;
    M2C_FIELD(temp_r3, f32 *, 0x164) = temp_f4;
    M2C_FIELD(temp_r3, f32 *, 0x168) = temp_f3;
    M2C_FIELD(temp_r3, f32 *, 0x1B0) = temp_f5;
    M2C_FIELD(temp_r3, f32 *, 0x1B4) = temp_f4;
    M2C_FIELD(temp_r3, f32 *, 0x1B8) = temp_f3;
    M2C_FIELD(temp_r3, f32 *, 0x190) = (f32) M2C_FIELD(arg5, f32 *, 0);
    M2C_FIELD(temp_r3, f32 *, 0x194) = (f32) M2C_FIELD(arg5, f32 *, 4);
    M2C_FIELD(temp_r3, f32 *, 0x198) = (f32) M2C_FIELD(arg5, f32 *, 8);
    fn_8015E904(temp_r3_2, temp_r3_2);
    temp_r3_3 = (unsigned char *) (temp_r3 + 0x180);
    M2C_FIELD(temp_r3, f32 *, 0x180) = (f32) M2C_FIELD(arg4, f32 *, 0);
    M2C_FIELD(temp_r3, f32 *, 0x184) = (f32) M2C_FIELD(arg4, f32 *, 4);
    M2C_FIELD(temp_r3, f32 *, 0x188) = (f32) M2C_FIELD(arg4, f32 *, 8);
    fn_8015E904(temp_r3_3, temp_r3_3);
    fn_8015E8DC(&arg_sp60, temp_r3 + 0x180, farg0);
    fn_8015E874(&arg_sp60, temp_r3 + 0x1B0, &arg_sp60);
    M2C_FIELD(temp_r3, f32 *, 0x1C0) = arg_sp60;
    M2C_FIELD(temp_r3, f32 *, 0x1C4) = arg_sp64;
    M2C_FIELD(temp_r3, f32 *, 0x1C8) = arg_sp68;
    fn_8015EC7C(temp_r3 + 0x1A0, temp_r3 + 0x180, temp_r3 + 0x190);
    temp_r3_4 = (unsigned char *) (temp_r3 + 0x1A0);
    fn_8015E904(temp_r3_4, temp_r3_4);
    fn_8015E8DC(&arg_sp60, temp_r3 + 0x1A0, farg0);
    fn_8015E874(&arg_sp60, temp_r3 + 0x1C0, &arg_sp60);
    M2C_FIELD(temp_r3, f32 *, 0x1D0) = arg_sp60;
    M2C_FIELD(temp_r3, f32 *, 0x1D4) = arg_sp64;
    M2C_FIELD(temp_r3, f32 *, 0x1D8) = arg_sp68;
    M2C_FIELD(temp_r3, f32 *, 0x1E0) = farg1;
    M2C_FIELD(temp_r3, f32 *, 0x1E4) = (f32) lbl_12_rodata_B1C;
    M2C_FIELD(temp_r3, s32 *, 0x224) = -1;
    M2C_FIELD(temp_r3, f32 *, 0x15C) = (f32) lbl_12_rodata_B20;
    M2C_FIELD(temp_r3, f32 *, 0x1DC) = farg0;
    M2C_FIELD(temp_r3, s8 *, 0x240) = 4;
    M2C_FIELD(temp_r3, s8 *, 0x241) = 0;
    arg_sp1C = lbl_12_rodata_B14;
    arg_sp18 = lbl_12_rodata_B18;
    fn_800D335C((u32) &arg_sp58, 0U, temp_r3, 0xA4U, 0U, 0U, 0U, 1U, lbl_12_rodata_B20);
    M2C_FIELD(temp_r3, s32 *, 0x230) = arg_sp58;
    M2C_FIELD(temp_r3, s32 *, 0x234) = arg_sp5C;
    arg_sp50 = M2C_FIELD(temp_r3, s32 *, 0x230);
    arg_sp54 = M2C_FIELD(temp_r3, s32 *, 0x234);
    fn_800D2EF8(&arg_sp50, temp_r3 + 0x40);
    arg_sp48 = M2C_FIELD(temp_r3, s32 *, 0x230);
    arg_sp4C = M2C_FIELD(temp_r3, s32 *, 0x234);
    temp_f1 = lbl_12_rodata_B1C;
    fn_800D32DC(&arg_sp48, 1, temp_f1, temp_f1);
    arg_sp14 = arg_sp1C;
    arg_sp40 = M2C_FIELD(temp_r3, s32 *, 0x230);
    arg_sp44 = M2C_FIELD(temp_r3, s32 *, 0x234);
    fn_800D1834(&arg_sp40, &arg_sp14, 0xFF);
    fn_800D335C((u32) &arg_sp38, 0U, temp_r3, 0x4AU, 0U, 0U, 0U, 1U, lbl_12_rodata_B20);
    M2C_FIELD(temp_r3, s32 *, 0x238) = arg_sp38;
    M2C_FIELD(temp_r3, s32 *, 0x23C) = arg_sp3C;
    arg_sp30 = M2C_FIELD(temp_r3, s32 *, 0x238);
    arg_sp34 = M2C_FIELD(temp_r3, s32 *, 0x23C);
    fn_800D2EF8(&arg_sp30, temp_r3 + 0x40);
    arg_sp28 = M2C_FIELD(temp_r3, s32 *, 0x238);
    arg_sp2C = M2C_FIELD(temp_r3, s32 *, 0x23C);
    temp_f1 = lbl_12_rodata_B1C;
    fn_800D32DC(&arg_sp28, 1, temp_f1, temp_f1);
    arg_sp10 = arg_sp18;
    arg_sp20 = M2C_FIELD(temp_r3, s32 *, 0x238);
    arg_sp24 = M2C_FIELD(temp_r3, s32 *, 0x23C);
    fn_800D1834(&arg_sp20, &arg_sp10, -1);
    fn_80106FBC(&arg_sp70);
    M2C_FIELD(temp_r3, f32 *, 0x170) = arg_sp70;
    M2C_FIELD(temp_r3, f32 *, 0x174) = arg_sp74;
    M2C_FIELD(temp_r3, f32 *, 0x178) = arg_sp78;
block_2:
    return temp_r3;
}
