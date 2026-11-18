#include "types.h"

extern M2C_UNK fn_12_5648();                /* extern */
__declspec(section ".data") extern const f32 lbl_12_rodata_234;
__declspec(section ".data") extern const f32 lbl_12_rodata_238;
__declspec(section ".data") extern const f32 lbl_12_rodata_240;
__declspec(section ".data") extern const f32 lbl_12_rodata_2AC;
__declspec(section ".data") extern const f32 lbl_12_rodata_2CC;
__declspec(section ".data") extern const f32 lbl_12_rodata_2D0;
__declspec(section ".data") extern const f32 lbl_12_rodata_2D8;
__declspec(section ".data") extern const f32 lbl_12_rodata_2DC;
__declspec(section ".data") extern const f32 lbl_12_rodata_2E4;
__declspec(section ".data") extern const f32 lbl_12_rodata_2F0;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

void fn_12_4CC4(void *arg0) {
    u8 sp_frame[316] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s16 *)(sp_frame - 0x10))
#define arg_sp14 (*(u16 *)(sp_frame - 0xC))
#define arg_sp18 (*(s16 *)(sp_frame - 0x8))
#define arg_sp1C (*(u16 *)(sp_frame - 0x4))
#define arg_sp20 (*(s16 *)(sp_frame + 0x0))
#define arg_sp24 (*(u16 *)(sp_frame + 0x4))
#define arg_sp28 (*(s16 *)(sp_frame + 0x8))
#define arg_sp2C (*(u16 *)(sp_frame + 0xC))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp3C (*(f32 *)(sp_frame + 0x1C))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp4C (*(f32 *)(sp_frame + 0x2C))
#define arg_sp50 (*(f32 *)(sp_frame + 0x30))
#define arg_sp54 (*(f32 *)(sp_frame + 0x34))
#define arg_sp58 (*(f32 *)(sp_frame + 0x38))
#define arg_sp5C (*(f32 *)(sp_frame + 0x3C))
#define arg_sp60 (*(f32 *)(sp_frame + 0x40))
#define arg_sp64 (*(f32 *)(sp_frame + 0x44))
#define arg_sp68 (*(f32 *)(sp_frame + 0x48))
#define arg_sp70 (*(M2C_UNK *)(sp_frame + 0x50))
#define arg_sp94 (*(M2C_UNK *)(sp_frame + 0x74))
#define arg_spB8 (*(M2C_UNK *)(sp_frame + 0x98))
#define arg_spDC (*(M2C_UNK *)(sp_frame + 0xBC))

    s32 temp_r3;
    s32 temp_r3_2;
    s32 __attribute__((aligned(16))) var_r29;
    u32 *temp_r4;
    u8 temp_r4_2;
    u8 *var_r30;

    temp_r4 = M2C_FIELD(arg0, u32 **, 0x10);
    if ((u32) M2C_FIELD((u32) arg0, u32 *, 0x368) != (u32) temp_r4) {
        goto block_2;
    }
    if ((u32) M2C_FIELD(arg0, u32 *, 0x36C) == (u32) *temp_r4) {
        goto block_5;
    }
block_2:
    if ((u16) M2C_FIELD(arg0, u16 *, 8) == 0) {
        goto block_4;
    }
    fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
block_4:
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
    return;
block_5:
    var_r30 = arg0;
    var_r29 = 0;
    goto loop_13;
block_6:
    if (!(((u8) M2C_FIELD(var_r30, u8 *, 0xB1) >> 2U) & 1)) {
        goto block_10;
    }
    temp_r3 = M2C_FIELD(var_r30, s32 *, 0x34);
    if ((temp_r3 < 0) != 0) {
        goto block_12;
    }
    if ((s8) temp_r4_2 == (s8) M2C_FIELD(arg0, u8 *, 0x379)) {
        goto block_12;
    }
    fn_800679D4((u32) temp_r3, (u32) (s8) temp_r4_2, ((s32)0));
    goto block_12;
block_10:
    temp_r3_2 = M2C_FIELD(var_r30, s32 *, 0x34);
    if (temp_r3_2 < 0) {
        goto block_12;
    }
    fn_80067A14((u32) temp_r3_2, (u32) temp_r4_2, ((s32)0));
block_12:
    var_r29 += 1;
    var_r30 += 0xC0;
loop_13:
    temp_r4_2 = M2C_FIELD(arg0, u8 *, 0x378);
    if (var_r29 < (s8) temp_r4_2) {
        goto block_6;
    }
    fn_12_5648(arg0, 1);
    if ((s8) M2C_FIELD(arg0, u8 *, 0x378) != (s8) M2C_FIELD(arg0, u8 *, 0x379)) {
        goto block_16;
    }
    *((s32 *) &arg_sp64) = lbl_12_rodata_240;
    *((s32 *) &arg_sp60) = lbl_12_rodata_234;
    *((s32 *) &arg_sp68) = lbl_12_rodata_234;
    arg_sp28 = (s16) M2C_FIELD(arg0, s32 *, 0x90);
    arg_sp28 = (s16) M2C_FIELD(arg0, s32 *, 0x94);
    arg_sp2C = (s16) M2C_FIELD(arg0, s32 *, 0x98);
    fn_8001295C((s32) &arg_spDC, (s32) &arg_sp28, 4);
    arg_sp54 = arg_sp60;
    arg_sp58 = arg_sp64;
    arg_sp5C = arg_sp68;
    fn_800131C4(&arg_sp54, &arg_sp54, &arg_spDC);
    arg_sp60 = arg_sp54;
    arg_sp64 = arg_sp58;
    arg_sp68 = arg_sp5C;
    fn_8015E8DC(&arg_sp60, &arg_sp60, ((s32)0));
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + arg_sp60);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg_sp64);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + arg_sp68);
    M2C_FIELD(arg0, s32 *, 0x90) = (s32) -((lbl_12_rodata_2DC * lbl_80385B08) - (f32) M2C_FIELD(arg0, s32 *, 0x90));
    M2C_FIELD(arg0, s32 *, 0x94) = (s32) -((lbl_12_rodata_2D8 * lbl_80385B08) - (f32) M2C_FIELD(arg0, s32 *, 0x94));
    arg_sp60 = lbl_12_rodata_2F0;
    arg_sp64 = lbl_12_rodata_240;
    arg_sp68 = lbl_12_rodata_234;
    arg_sp20 = (s16) M2C_FIELD(arg0, s32 *, 0x150);
    arg_sp20 = (s16) M2C_FIELD(arg0, s32 *, 0x154);
    arg_sp24 = (s16) M2C_FIELD(arg0, s32 *, 0x158);
    fn_8001295C((s32) &arg_spB8, (s32) &arg_sp20, 4);
    *((s32 *) &arg_sp48) = arg_sp60;
    arg_sp4C = arg_sp64;
    arg_sp50 = arg_sp68;
    fn_800131C4(&arg_sp48, &arg_sp48, &arg_spB8);
    arg_sp60 = arg_sp48;
    arg_sp64 = arg_sp4C;
    arg_sp68 = arg_sp50;
    fn_8015E8DC(&arg_sp60, &arg_sp60, ((s32)0));
    M2C_FIELD(arg0, f32 *, 0x140) = (f32) (M2C_FIELD(arg0, f32 *, 0x140) + arg_sp60);
    M2C_FIELD(arg0, f32 *, 0x144) = (f32) (M2C_FIELD(arg0, f32 *, 0x144) + arg_sp64);
    M2C_FIELD(arg0, f32 *, 0x148) = (f32) (M2C_FIELD(arg0, f32 *, 0x148) + arg_sp68);
    M2C_FIELD(arg0, s32 *, 0x150) = (s32) ((lbl_12_rodata_2DC * lbl_80385B08) + (f32) M2C_FIELD(arg0, s32 *, 0x150));
    M2C_FIELD(arg0, s32 *, 0x154) = (s32) ((lbl_12_rodata_2D8 * lbl_80385B08) + (f32) M2C_FIELD(arg0, s32 *, 0x154));
    arg_sp60 = lbl_12_rodata_238;
    arg_sp64 = lbl_12_rodata_240;
    arg_sp68 = lbl_12_rodata_234;
    arg_sp18 = (s16) M2C_FIELD(arg0, s32 *, 0x210);
    arg_sp18 = (s16) M2C_FIELD(arg0, s32 *, 0x214);
    arg_sp1C = (s16) M2C_FIELD(arg0, s32 *, 0x218);
    fn_8001295C((s32) &arg_sp94, (s32) &arg_sp18, 4);
    arg_sp3C = arg_sp60;
    *((s32 *) &arg_sp40) = arg_sp64;
    arg_sp44 = arg_sp68;
    fn_800131C4(&arg_sp3C, &arg_sp3C, &arg_sp94);
    arg_sp60 = arg_sp3C;
    arg_sp64 = arg_sp40;
    arg_sp68 = arg_sp44;
    fn_8015E8DC(&arg_sp60, &arg_sp60, ((s32)0));
    M2C_FIELD(arg0, f32 *, 0x200) = (f32) (M2C_FIELD(arg0, f32 *, 0x200) + arg_sp60);
    M2C_FIELD(arg0, f32 *, 0x204) = (f32) (M2C_FIELD(arg0, f32 *, 0x204) + arg_sp64);
    M2C_FIELD(arg0, f32 *, 0x208) = (f32) (M2C_FIELD(arg0, f32 *, 0x208) + arg_sp68);
    M2C_FIELD(arg0, s32 *, 0x210) = (s32) ((lbl_12_rodata_2E4 * lbl_80385B08) + (f32) M2C_FIELD(arg0, s32 *, 0x210));
    M2C_FIELD(arg0, s32 *, 0x214) = (s32) ((lbl_12_rodata_2CC * lbl_80385B08) + (f32) M2C_FIELD(arg0, s32 *, 0x214));
    arg_sp60 = lbl_12_rodata_2AC;
    arg_sp64 = lbl_12_rodata_240;
    arg_sp68 = lbl_12_rodata_234;
    arg_sp10 = (s16) M2C_FIELD(arg0, s32 *, 0x2D0);
    arg_sp10 = (s16) M2C_FIELD(arg0, s32 *, 0x2D4);
    arg_sp14 = (s16) M2C_FIELD(arg0, s32 *, 0x2D8);
    fn_8001295C((s32) &arg_sp70, (s32) &arg_sp10, 4);
    arg_sp30 = arg_sp60;
    arg_sp34 = arg_sp64;
    arg_sp38 = arg_sp68;
    fn_800131C4(&arg_sp30, &arg_sp30, &arg_sp70);
    arg_sp60 = arg_sp30;
    arg_sp64 = arg_sp34;
    arg_sp68 = arg_sp38;
    fn_8015E8DC(&arg_sp60, &arg_sp60, ((s32)0));
    M2C_FIELD(arg0, f32 *, 0x2C0) = (f32) (M2C_FIELD(arg0, f32 *, 0x2C0) + arg_sp60);
    M2C_FIELD(arg0, f32 *, 0x2C4) = (f32) (M2C_FIELD(arg0, f32 *, 0x2C4) + arg_sp64);
    M2C_FIELD(arg0, f32 *, 0x2C8) = (f32) (M2C_FIELD(arg0, f32 *, 0x2C8) + arg_sp68);
    M2C_FIELD(arg0, s32 *, 0x2D0) = (s32) -((lbl_12_rodata_2DC * lbl_80385B08) - (f32) M2C_FIELD(arg0, s32 *, 0x2D0));
    M2C_FIELD(arg0, s32 *, 0x2D4) = (s32) -((lbl_12_rodata_2D0 * lbl_80385B08) - (f32) M2C_FIELD(arg0, s32 *, 0x2D4));
block_16:
    return;
}
