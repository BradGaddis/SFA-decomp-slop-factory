#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_12_rodata_5F8;
__declspec(section ".data") extern const f32 lbl_12_rodata_678;
__declspec(section ".data") extern const f32 lbl_12_rodata_684;
__declspec(section ".data") extern f32 lbl_12_rodata_6A4;
__declspec(section ".data") extern f64 lbl_12_rodata_6A8;
__declspec(section ".data") extern const f32 lbl_12_rodata_6C4;
__declspec(section ".data") extern const f32 lbl_12_rodata_6C8;
__declspec(section ".data") extern f32 lbl_12_rodata_6CC;
__declspec(section ".data") extern const f32 lbl_12_rodata_6D0;
__declspec(section ".data") extern f32 lbl_12_rodata_6D4;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

void fn_12_DEE4(u8 *arg0) {
    u8 sp_frame[176] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame + 0x0))
#define arg_sp10 (*(f32 *)(sp_frame + 0x10))
#define arg_sp14 (*(f32 *)(sp_frame + 0x14))
#define arg_sp18 (*(f32 *)(sp_frame + 0x18))
#define arg_sp20 (*(s32 *)(sp_frame + 0x20))
#define arg_sp24 (*(s32 *)(sp_frame + 0x24))
#define arg_sp28 (*(s32 *)(sp_frame + 0x28))
#define arg_sp30 (*(f32 *)(sp_frame + 0x30))
#define arg_sp34 (*(f32 *)(sp_frame + 0x34))
#define arg_sp38 (*(f32 *)(sp_frame + 0x38))
#define arg_sp40 (*(f32 *)(sp_frame + 0x40))
#define arg_sp44 (*(f32 *)(sp_frame + 0x44))
#define arg_sp48 (*(f32 *)(sp_frame + 0x48))
#define arg_sp50 (*(f32 *)(sp_frame + 0x50))
#define arg_sp54 (*(f32 *)(sp_frame + 0x54))
#define arg_sp58 (*(f32 *)(sp_frame + 0x58))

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

    temp_r3 = M2C_FIELD(arg0, u16 *, 0x100);
    if (!(temp_r3 & 0x4000)) {
        goto block_2;
    }
    M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) & 0xFFFFFFFD);
    goto block_6;
block_2:
    if (!(temp_r3 & 0x100)) {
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
    fn_80106FBC(&arg_sp50);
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
    M2C_FIELD(arg0, f32 *, 0x180) = (f32) lbl_12_rodata_678;
    M2C_FIELD(arg0, f32 *, 0x1F0) = (f32) lbl_12_rodata_684;
    M2C_FIELD(arg0, u8 *, 0x1F8) = 1U;
    M2C_FIELD(arg0, f32 *, 0x15C) = arg_sp50;
    M2C_FIELD(arg0, f32 *, 0x160) = arg_sp54;
    M2C_FIELD(arg0, f32 *, 0x164) = arg_sp58;
    goto block_25;
block_13:
    temp_r3_2 = arg0 + 0x80;
    arg_sp40 = arg_sp50 - M2C_FIELD(arg0, f32 *, 0x15C);
    arg_sp44 = arg_sp54 - M2C_FIELD(arg0, f32 *, 0x160);
    arg_sp48 = arg_sp58 - M2C_FIELD(arg0, f32 *, 0x164);
    fn_8015E874(temp_r3_2, temp_r3_2, &arg_sp40);
    M2C_FIELD(arg0, f32 *, 0x15C) = arg_sp50;
    M2C_FIELD(arg0, f32 *, 0x160) = arg_sp54;
    M2C_FIELD(arg0, f32 *, 0x164) = arg_sp58;
    if (!(M2C_FIELD(arg0, f32 *, 0x1F0) > lbl_12_rodata_678)) {
        goto block_15;
    }
    fn_8001DA20(0U, (u32) &arg_sp30);
    fn_8015E8A8(&arg_sp30, &arg_sp30, arg0 + 0x80);
    fn_8015E904(&arg_sp30, &arg_sp30);
    temp_r3_3 = arg0 + 0x110;
    temp_f3 = M2C_FIELD(arg0, f32 *, 0x110);
    M2C_FIELD(arg0, f32 *, 0x110) = (f32) ((lbl_12_rodata_6C4 * lbl_80385B08 * (arg_sp30 - temp_f3)) + temp_f3);
    temp_f3_2 = M2C_FIELD(arg0, f32 *, 0x114);
    M2C_FIELD(arg0, f32 *, 0x114) = (f32) ((lbl_12_rodata_6C4 * lbl_80385B08 * (arg_sp34 - temp_f3_2)) + temp_f3_2);
    temp_f3_3 = M2C_FIELD(arg0, f32 *, 0x118);
    M2C_FIELD(arg0, f32 *, 0x118) = (f32) ((lbl_12_rodata_6C4 * lbl_80385B08 * (arg_sp38 - temp_f3_3)) + temp_f3_3);
    fn_8015E904(temp_r3_3, temp_r3_3);
    arg_sp20 = M2C_FIELD(&lbl_12_rodata_5F8, s32 *, 0);
    arg_sp24 = M2C_FIELD(&lbl_12_rodata_5F8, s32 *, 4);
    arg_sp28 = M2C_FIELD(&lbl_12_rodata_5F8, s32 *, 8);
    fn_801227AC(arg0, (s32) &arg_sp20, (s32) &lbl_12_rodata_6C8);
    fn_80123F20((s32) (arg0 + 0x90), (s32) (arg0 + 0x110));
    M2C_FIELD(arg0, f32 *, 0x1F0) = (f32) (M2C_FIELD(arg0, f32 *, 0x1F0) - lbl_80385B08);
    goto block_25;
block_15:
    M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_12_rodata_684;
    M2C_FIELD(arg0, u8 *, 0x1F8) = 2U;
    goto block_25;
block_16:
    fn_801243BC(arg0 + 0xE8);
    if (M2C_FIELD(arg0, u16 *, 0x100) & 0x4000) {
        goto block_25;
    }
    fn_8001DA20(0U, (u32) &arg_sp10);
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x11C);
    if (!(temp_f1 > lbl_12_rodata_678)) {
        goto block_24;
    }
    M2C_FIELD(arg0, f32 *, 0x11C) = (f32) (temp_f1 - lbl_80385B08);
    fn_8015E8A8(&arg_sp10, &arg_sp10, arg0 + 0x80);
    fn_8015E904(&arg_sp10, &arg_sp10);
    if (!(fn_8015ECBC(arg0 + 0x110, &arg_sp10) < lbl_12_rodata_6CC)) {
        goto block_21;
    }
    temp_r3_4 = arg0 + 0x110;
    temp_f3_4 = M2C_FIELD(arg0, f32 *, 0x110);
    M2C_FIELD(arg0, f32 *, 0x110) = (f32) ((lbl_80385B08 * lbl_12_rodata_6C4 * (arg_sp10 - temp_f3_4)) + temp_f3_4);
    temp_f3_5 = M2C_FIELD(arg0, f32 *, 0x114);
    M2C_FIELD(arg0, f32 *, 0x114) = (f32) ((lbl_12_rodata_6C4 * lbl_80385B08 * (arg_sp14 - temp_f3_5)) + temp_f3_5);
    temp_f3_6 = M2C_FIELD(arg0, f32 *, 0x118);
    M2C_FIELD(arg0, f32 *, 0x118) = (f32) ((lbl_12_rodata_6C4 * lbl_80385B08 * (arg_sp18 - temp_f3_6)) + temp_f3_6);
    fn_8015E904(temp_r3_4, temp_r3_4);
    M2C_FIELD(arg0, f32 *, 0x180) = (f32) (M2C_FIELD(arg0, f32 *, 0x180) - lbl_80385B08);
    if (!(M2C_FIELD(arg0, f32 *, 0x180) < lbl_12_rodata_6D0)) {
        goto block_23;
    }
    M2C_FIELD(arg0, f32 *, 0x180) = (f32) lbl_12_rodata_6D0;
    goto block_23;
block_21:
    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x180);
    if (!(temp_f1_2 < lbl_12_rodata_6D4)) {
        goto block_23;
    }
    M2C_FIELD(arg0, f32 *, 0x180) = (f32) (temp_f1_2 + lbl_80385B08);
block_23:
    fn_8015E8DC(&arg_sp10, arg0 + 0x110, M2C_ERROR(/* Read from unset register $r5 */));
    temp_r3_5 = arg0 + 0x80;
    fn_8015E874(temp_r3_5, temp_r3_5, &arg_sp10);
    fn_80123F20((s32) (arg0 + 0x90), (s32) (arg0 + 0x110));
    temp_f3_7 = lbl_12_rodata_6A4 * lbl_80385B08;
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x180);
    M2C_FIELD(arg0, s16 *, 0x1E0) = (s16) ((temp_f3_7 * temp_f2) + (f32) M2C_FIELD(arg0, s16 *, 0x1E0));
    fn_8008C92C((u32) (arg0 + 0x80), (u32) (arg0 + 0x1A0), (u32) (arg0 + 0x1B8), (u32) (arg0 + 0x190), (u32) arg0, 6U, 0U, (f32) lbl_12_rodata_6A8, temp_f2, temp_f3_7, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
    goto block_25;
block_24:
    M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) | 0x6000);
block_25:
    if ((s32) M2C_FIELD(arg0, u8 *, 0xFE) != 1) {
        goto block_30;
    }
    if (M2C_FIELD(arg0, u16 *, 0x100) & 0x4000) {
        goto block_30;
    }
    if (fn_80124060((s32) arg0, (s32) (arg0 + 0x80), 0x3F, M2C_ERROR(/* Read from unset register $r6 */)) == 0) {
        goto block_30;
    }
    if ((u8) M2C_FIELD(arg0, u8 *, 0x1F8) != 2) {
        goto block_30;
    }
    M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) | 0x6000);
block_30:
    temp_r3_6 = M2C_FIELD(arg0, u16 *, 0x100);
    if (!(temp_r3_6 & 0x4000)) {
        goto block_34;
    }
    if (!(temp_r3_6 & 0x2000)) {
        goto block_33;
    }
    fn_80123D9C((u32) (arg0 + 0x80), M2C_FIELD(arg0, u32 *, 0xA8), 0x39U, 0x230U);
    fn_80121C0C((u32) (arg0 + 0x80), (u32) (arg0 + 0x110), 2U);
    M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) & 0xFFFFDFFF);
    return;
block_33:
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
block_34:
    return;
}
