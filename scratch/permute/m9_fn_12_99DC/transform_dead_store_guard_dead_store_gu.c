#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_12_rodata_360;
__declspec(section ".data") extern M2C_UNK lbl_12_rodata_36C;
__declspec(section ".data") extern const f32 lbl_12_rodata_3B8;
__declspec(section ".data") extern f32 lbl_12_rodata_3D8;
__declspec(section ".data") extern f64 lbl_12_rodata_400;
__declspec(section ".data") extern f32 lbl_12_rodata_480;
__declspec(section ".data") extern f32 lbl_12_rodata_490;
__declspec(section ".data") extern f32 lbl_12_rodata_4B0;
__declspec(section ".data") extern const f32 lbl_12_rodata_4B4;
__declspec(section ".data") extern f32 lbl_12_rodata_4B8;
__declspec(section ".data") extern const f32 lbl_12_rodata_4BC;
__declspec(section ".data") extern const f32 lbl_12_rodata_4C0;
__declspec(section ".data") extern f32 lbl_12_rodata_4C4;
extern M2C_UNK lbl_80223CE8;
extern M2C_UNK lbl_802B2900;
extern const f32 lbl_80385B08;
extern M2C_UNK lbl_80386170;

void fn_12_99DC(u8 *arg0) {
    u8 sp_frame[320] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s32 *)(sp_frame - 0x10))
#define arg_sp14 (*(s32 *)(sp_frame - 0xC))
#define arg_sp18 (*(s32 *)(sp_frame - 0x8))
#define arg_sp1C (*(s32 *)(sp_frame - 0x4))
#define arg_sp20 (*(s32 *)(sp_frame + 0x0))
#define arg_sp24 (*(s32 *)(sp_frame + 0x4))
#define arg_sp28 (*(M2C_UNK *)(sp_frame + 0x8))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x10))
#define arg_sp38 (*(s32 *)(sp_frame + 0x18))
#define arg_sp3C (*(s32 *)(sp_frame + 0x1C))
#define arg_sp40 (*(M2C_UNK *)(sp_frame + 0x20))
#define arg_sp48 (*(s32 *)(sp_frame + 0x28))
#define arg_sp4C (*(s32 *)(sp_frame + 0x2C))
#define arg_sp50 (*(s32 *)(sp_frame + 0x30))
#define arg_sp60 (*(f32 *)(sp_frame + 0x40))
#define arg_sp64 (*(f32 *)(sp_frame + 0x44))
#define arg_sp68 (*(f32 *)(sp_frame + 0x48))
#define arg_sp70 (*(s32 *)(sp_frame + 0x50))
#define arg_sp74 (*(s32 *)(sp_frame + 0x54))
#define arg_sp78 (*(s32 *)(sp_frame + 0x58))
#define arg_sp80 (*(f32 *)(sp_frame + 0x60))
#define arg_sp84 (*(f32 *)(sp_frame + 0x64))
#define arg_sp88 (*(f32 *)(sp_frame + 0x68))
#define arg_sp90 (*(f32 *)(sp_frame + 0x70))
#define arg_sp94 (*(f32 *)(sp_frame + 0x74))
#define arg_sp98 (*(f32 *)(sp_frame + 0x78))
#define arg_spA0 (*(s16 *)(sp_frame + 0x80))
#define arg_spA4 (*(s16 *)(sp_frame + 0x84))
#define arg_spB4 (*(M2C_UNK *)(sp_frame + 0x94))
#define arg_spE0 (*(f32 *)(sp_frame + 0xC0))
#define arg_spE4 (*(f32 *)(sp_frame + 0xC4))
#define arg_spE8 (*(f32 *)(sp_frame + 0xC8))

    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f3_5;
    f32 temp_f3_6;
    f32 temp_f3_7;
    u16 temp_r3;
    u16 temp_r3_6;
    u8 temp_r0;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    u8 *temp_r3_4;
    u8 *temp_r3_5;

    fn_8008E61C(0x579, arg0 + 0x40);
    temp_r3 = M2C_FIELD(arg0, u16 *, 0x100);
    if (!(temp_r3 & 0x4000)) {
        goto block_2;
    }
    M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) & 0xFFFFFFFD);
    goto block_6;
block_2:
    if (!(temp_r3 & ~0xFFFFFEFF)) {
        goto block_5;
    }
    if (!(temp_r3 & 0x1000)) {
        goto block_5;
    }
    M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) | 2);
    goto block_6;
block_5:
    M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) & 0xFFFFFFFD);
block_6:
    fn_80106FBC(&arg_spE0);
    temp_r0 = M2C_FIELD(arg0, u8 *, 0x1F8);
    if ((s32) temp_r0 == 1) {
        goto block_13;
    }
    if ((s32) temp_r0 >= 1) {
        goto block_9;
    }
    goto block_11;
block_9:
    if ((s32) temp_r0 >= 3) {
        goto block_11;
    }
    goto block_16;
block_11:
    fn_80122B14((u32) arg0);
    if (!(M2C_FIELD(arg0, u16 *, 0x100) & 0x800)) {
        goto block_25;
    }
    M2C_FIELD(arg0, f32 *, 0x180) = (f32) lbl_12_rodata_3B8;
    M2C_FIELD(arg0, f32 *, 0x1F0) = (f32) lbl_12_rodata_4B4;
    if (M2C_FIELD(arg0, f32 *, 0x1F0)) M2C_FIELD(arg0, u8 *, 0x1F8) = 1U;
    M2C_FIELD(arg0, f32 *, 0x15C) = arg_spE0;
    M2C_FIELD(arg0, f32 *, 0x160) = arg_spE4;
    M2C_FIELD(arg0, f32 *, 0x164) = arg_spE8;
    goto block_25;
block_13:
    fn_801243BC(arg0 + 0xE8);
    temp_r3_2 = arg0 + 0x80;
    arg_sp90 = arg_spE0 - M2C_FIELD(arg0, f32 *, 0x15C);
    arg_sp94 = arg_spE4 - M2C_FIELD(arg0, f32 *, 0x160);
    arg_sp98 = arg_spE8 - M2C_FIELD(arg0, f32 *, 0x164);
    fn_8015E874(temp_r3_2, temp_r3_2, &arg_sp90);
    M2C_FIELD(arg0, f32 *, 0x15C) = arg_spE0;
    M2C_FIELD(arg0, f32 *, 0x160) = arg_spE4;
    M2C_FIELD(arg0, f32 *, 0x164) = arg_spE8;
    M2C_FIELD(arg0, u32 *, 0x1F4) = fn_80031934(M2C_FIELD(arg0, u32 *, 0x1F4), 0U, 0x2F8U, 0U);
    if (!(M2C_FIELD(arg0, f32 *, 0x1F0) > lbl_12_rodata_3B8)) {
        goto block_15;
    }
    fn_8001DA20(0U, (u32) &arg_sp80);
    fn_8015E8A8(&arg_sp80, &arg_sp80, arg0 + 0x80);
    fn_8015E904(&arg_sp80, &arg_sp80);
    temp_r3_3 = arg0 + 0x110;
    temp_f3 = M2C_FIELD(arg0, f32 *, 0x110);
    M2C_FIELD(arg0, f32 *, 0x110) = (f32) ((lbl_12_rodata_4B4 * lbl_80385B08 * (arg_sp80 - temp_f3)) + temp_f3);
    temp_f3_2 = M2C_FIELD(arg0, f32 *, 0x114);
    M2C_FIELD(arg0, f32 *, 0x114) = (f32) ((lbl_12_rodata_4B4 * lbl_80385B08 * (arg_sp84 - temp_f3_2)) + temp_f3_2);
    temp_f3_3 = M2C_FIELD(arg0, f32 *, 0x118);
    M2C_FIELD(arg0, f32 *, 0x118) = (f32) ((lbl_12_rodata_4B4 * lbl_80385B08 * (arg_sp88 - temp_f3_3)) + temp_f3_3);
    fn_8015E904(temp_r3_3, temp_r3_3);
    arg_sp70 = M2C_FIELD(&lbl_12_rodata_360, s32 *, 0);
    arg_sp74 = M2C_FIELD(&lbl_12_rodata_360, s32 *, 4);
    arg_sp78 = M2C_FIELD(&lbl_12_rodata_360, s32 *, 8);
    fn_8012270C(arg0, &arg_sp70);
    fn_80123F20((s32) (arg0 + 0x90), (s32) (arg0 + 0x110));
    M2C_FIELD(arg0, f32 *, 0x1F0) = (f32) (M2C_FIELD(arg0, f32 *, 0x1F0) - lbl_80385B08);
    goto block_25;
block_15:
    M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_12_rodata_4B8;
    M2C_FIELD(arg0, u8 *, 0x1F8) = 2U;
    goto block_25;
block_16:
    fn_801243BC(arg0 + 0xE8);
    M2C_FIELD(arg0, u32 *, 0x1F4) = fn_80031934(M2C_FIELD(arg0, u32 *, 0x1F4), 0x2800U, 0xDCU, 0U);
    if (M2C_FIELD(arg0, u16 *, 0x100) & 0x4000) {
        goto block_25;
    }
    fn_8001DA20(0U, (u32) &arg_sp60);
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x11C);
    if (!(temp_f1 > lbl_12_rodata_3B8)) {
        goto block_24;
    }
    M2C_FIELD(arg0, f32 *, 0x11C) = (f32) (temp_f1 - lbl_80385B08);
    fn_8015E8A8(&arg_sp60, &arg_sp60, arg0 + 0x80);
    fn_8015E904(&arg_sp60, &arg_sp60);
    if (!(fn_8015ECBC(arg0 + 0x110, &arg_sp60) < lbl_12_rodata_4B0)) {
        goto block_21;
    }
    temp_r3_4 = arg0 + 0x110;
    temp_f3_4 = M2C_FIELD(arg0, f32 *, 0x110);
    M2C_FIELD(arg0, f32 *, 0x110) = (f32) ((lbl_12_rodata_4B4 * lbl_80385B08 * (arg_sp60 - temp_f3_4)) + temp_f3_4);
    temp_f3_5 = M2C_FIELD(arg0, f32 *, 0x114);
    M2C_FIELD(arg0, f32 *, 0x114) = (f32) ((lbl_12_rodata_4B4 * lbl_80385B08 * (arg_sp64 - temp_f3_5)) + temp_f3_5);
    temp_f3_6 = M2C_FIELD(arg0, f32 *, 0x118);
    M2C_FIELD(arg0, f32 *, 0x118) = (f32) ((lbl_12_rodata_4B4 * lbl_80385B08 * (arg_sp68 - temp_f3_6)) + temp_f3_6);
    fn_8015E904(temp_r3_4, temp_r3_4);
    M2C_FIELD(arg0, f32 *, 0x180) = (f32) (M2C_FIELD(arg0, f32 *, 0x180) - lbl_80385B08);
    if (!(M2C_FIELD(arg0, f32 *, 0x180) < lbl_12_rodata_4BC)) {
        goto block_23;
    }
    M2C_FIELD(arg0, f32 *, 0x180) = (f32) lbl_12_rodata_4BC;
    goto block_23;
block_21:
    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x180);
    if (!(temp_f1_2 < lbl_12_rodata_4C0)) {
        goto block_23;
    }
    M2C_FIELD(arg0, f32 *, 0x180) = (f32) (temp_f1_2 + lbl_80385B08);
block_23:
    fn_8015E8DC(&arg_sp60, arg0 + 0x110, M2C_ERROR(/* Read from unset register $r5 */));
    temp_r3_5 = arg0 + 0x80;
    fn_8015E874(temp_r3_5, temp_r3_5, &arg_sp60);
    fn_80123F20((s32) (arg0 + 0x90), (s32) (arg0 + 0x110));
    temp_f3_7 = lbl_12_rodata_480 * lbl_80385B08;
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x180);
    M2C_FIELD(arg0, s16 *, 0x1E0) = (s16) ((temp_f3_7 * temp_f2) + (f32) M2C_FIELD(arg0, s16 *, 0x1E0));
    fn_8008C92C((u32) (arg0 + 0x80), (u32) (arg0 + 0x1A0), (u32) (arg0 + 0x1B8), (u32) (arg0 + 0x190), (u32) arg0, 6U, 0U, (f32) lbl_12_rodata_400, temp_f2, temp_f3_7, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
    goto block_25;
block_24:
    M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) | 0x6000);
block_25:
    if ((s32) M2C_FIELD(arg0, u8 *, 0xFE) != 1) {
        goto block_34;
    }
    if (M2C_FIELD(arg0, u16 *, 0x100) & 0x4000) {
        goto block_34;
    }
    if (fn_80124060((s32) arg0, (s32) (arg0 + 0x80), 0x3F, M2C_ERROR(/* Read from unset register $r6 */)) == 0) {
        goto block_30;
    }
    if ((u8) M2C_FIELD(arg0, u8 *, 0x1F8) != 2) {
        goto block_30;
    }
    M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) | 0x6000);
block_30:
    if ((u8) M2C_FIELD(arg0, u8 *, 0x1F9) == 0) {
        goto block_34;
    }
    fn_80065284((u32) (arg0 + 0x80), (u32) &arg_spA0, (u32) arg0, 0x10U, M2C_FIELD(&lbl_80223CE8, f32 *, 0xE98));
    if (arg_spA0 < 0) {
        goto block_34;
    }
    if (arg_spA4 != 4) {
        goto block_34;
    }
    arg_sp48 = M2C_FIELD(&lbl_12_rodata_36C, s32 *, 0);
    arg_sp4C = M2C_FIELD(&lbl_12_rodata_36C, s32 *, 4);
    arg_sp50 = M2C_FIELD(&lbl_12_rodata_36C, s32 *, 8);
    fn_800D335C((u32) &arg_sp40, (u32) &lbl_80386170, 0U, 0x20FU, (u32) &arg_spB4, 0U, 0U, 1U, lbl_12_rodata_490);
    arg_sp38 = M2C_FIELD(&lbl_80386170, s32 *, 0);
    arg_sp3C = M2C_FIELD(&lbl_80386170, s32 *, 4);
    fn_800D2718(&arg_sp38, (s32) &lbl_12_rodata_4C4);
    fn_800D335C((u32) &arg_sp30, (u32) &lbl_80386170, 0U, 0x171U, (u32) &arg_spB4, 0U, 0U, 1U, lbl_12_rodata_3D8);
    fn_800D335C((u32) &arg_sp28, (u32) &lbl_80386170, (u32) arg0, 0x171U, (u32) &arg_sp48, 0U, 0U, 1U, lbl_12_rodata_490);
    arg_sp20 = M2C_FIELD(&lbl_80386170, s32 *, 0);
    arg_sp24 = M2C_FIELD(&lbl_80386170, s32 *, 4);
    fn_800D2D78(&arg_sp20, (s32) (arg0 + 0x80));
    arg_sp18 = M2C_FIELD(&lbl_80386170, s32 *, 0);
    arg_sp1C = M2C_FIELD(&lbl_80386170, s32 *, 4);
    fn_800D2718(&arg_sp18, (s32) &lbl_12_rodata_4C4);
    arg_sp10 = M2C_FIELD(&lbl_80386170, s32 *, 0);
    arg_sp14 = M2C_FIELD(&lbl_80386170, s32 *, 4);
    fn_800D23DC(&arg_sp10);
    M2C_FIELD(arg0, u8 *, 0x1F9) = 0U;
block_34:
    temp_r3_6 = M2C_FIELD(arg0, u16 *, 0x100);
    if (!(temp_r3_6 & 0x4000)) {
        goto block_38;
    }
    if (!(temp_r3_6 & 0x2000)) {
        goto block_37;
    }
    fn_80123D9C((u32) (arg0 + 0x80), M2C_FIELD(arg0, u32 *, 0xA8), 0x46U, 0x222U);
    fn_80121C0C((u32) (arg0 + 0x80), (u32) (arg0 + 0x110), 0U);
    M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) & 0xFFFFDFFF);
    return;
block_37:
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
block_38:
    return;
}
