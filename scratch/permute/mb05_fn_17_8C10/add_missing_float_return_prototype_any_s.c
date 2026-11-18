#include "types.h"

extern f32 fn_80011CCC();                 /* extern */
extern M2C_UNK memset();        /* extern */
__declspec(section ".data") extern M2C_UNK lbl_17_bss_270;
__declspec(section ".data") extern f32 lbl_17_rodata_10C;
__declspec(section ".data") extern f32 lbl_17_rodata_110;
__declspec(section ".data") extern f32 lbl_17_rodata_19C;
__declspec(section ".data") extern const f32 lbl_17_rodata_1D8;
__declspec(section ".data") extern f32 lbl_17_rodata_1DC;
__declspec(section ".data") extern f64 lbl_17_rodata_1E0;
__declspec(section ".data") extern f64 lbl_17_rodata_1E8;
__declspec(section ".data") extern M2C_UNK lbl_17_rodata_70;
__declspec(section ".data") extern M2C_UNK lbl_17_rodata_7C;
__declspec(section ".data") extern M2C_UNK lbl_17_rodata_88;
__declspec(section ".data") extern M2C_UNK lbl_17_rodata_94;
__declspec(section ".data") extern f32 lbl_17_rodata_C0;
extern M2C_UNK lbl_802A2B60;
extern volatile f32 lbl_80385AA8;
extern s32 lbl_80385AFC;
extern M2C_UNK lbl_80386170;

extern f32 fn_8015EFD0();
extern f32 fn_8015F068();
void fn_17_8C10(u8 *arg0) {
    u8 sp_frame[196] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x10))
#define arg_sp10 (*(f32 *)(sp_frame + 0x0))
#define arg_sp14 (*(s32 *)(sp_frame + 0x4))
#define arg_sp18 (*(s32 *)(sp_frame + 0x8))
#define arg_sp1C (*(M2C_UNK *)(sp_frame + 0xC))
#define arg_sp24 (*(s32 *)(sp_frame + 0x14))
#define arg_sp28 (*(s32 *)(sp_frame + 0x18))
#define arg_sp2C (*(M2C_UNK *)(sp_frame + 0x1C))
#define arg_sp34 (*(s32 *)(sp_frame + 0x24))
#define arg_sp38 (*(s32 *)(sp_frame + 0x28))
#define arg_sp3C (*(M2C_UNK *)(sp_frame + 0x2C))
#define arg_sp44 (*(s32 *)(sp_frame + 0x34))
#define arg_sp48 (*(s32 *)(sp_frame + 0x38))
#define arg_sp4C (*(s32 *)(sp_frame + 0x3C))
#define arg_sp50 (*(s32 *)(sp_frame + 0x40))
#define arg_sp54 (*(M2C_UNK *)(sp_frame + 0x44))
#define arg_sp5C (*(s32 *)(sp_frame + 0x4C))
#define arg_sp60 (*(s32 *)(sp_frame + 0x50))
#define arg_sp64 (*(s32 *)(sp_frame + 0x54))
#define arg_sp68 (*(s32 *)(sp_frame + 0x58))
#define arg_sp6C (*(s32 *)(sp_frame + 0x5C))
#define arg_sp70 (*(s32 *)(sp_frame + 0x60))
#define arg_sp74 (*(s32 *)(sp_frame + 0x64))
#define arg_sp78 (*(s32 *)(sp_frame + 0x68))
#define arg_sp7C (*(s32 *)(sp_frame + 0x6C))
#define arg_sp80 (*(s32 *)(sp_frame + 0x70))
#define arg_sp84 (*(s32 *)(sp_frame + 0x74))
#define arg_sp88 (*(s32 *)(sp_frame + 0x78))
#define arg_sp8C (*(s32 *)(sp_frame + 0x7C))
#define arg_sp90 (*(s32 *)(sp_frame + 0x80))
#define arg_sp94 (*(f32 *)(sp_frame + 0x84))
#define arg_sp98 (*(f32 *)(sp_frame + 0x88))
#define arg_sp9C (*(f32 *)(sp_frame + 0x8C))
#define arg_spA0 (*(M2C_UNK *)(sp_frame + 0x90))

    f32 temp_f1;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f30;
    f32 temp_f31;
    f32 var_f2;
    f64 temp_f3;
    f64 temp_f3_2;
    f64 temp_f3_3;
    s16 var_r30;
    s16 var_r6;
    s32 temp_r30;
    s32 temp_r3;
    s32 temp_r5;
    s32 var_r0;
    u8 *temp_r4;

    if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1) {
        goto block_38;
    }
    fn_8003D75C(arg0);
    fn_800148BC(fn_80011CCC(&arg_spA0, arg0 + 0x1C8), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    if (M2C_FIELD(arg0, s16 *, 0xDE) <= 0) {
        goto block_11;
    }
    if (!(M2C_FIELD(arg0, f32 *, 0x384) > lbl_17_rodata_C0)) {
        goto block_6;
    }
  arg_sp88 = M2C_FIELD(&lbl_17_rodata_70, s32 *, 0);
   arg_sp8C = M2C_FIELD(&lbl_17_rodata_70, s32 *, 4);
    arg_sp90 = M2C_FIELD(&lbl_17_rodata_70, s32 *, 8);
    fn_80015884(&arg_sp94, &arg_sp88, arg0 + 0x3A0);
    memset(&lbl_17_bss_270, 0, 0x2C);
    M2C_FIELD(&lbl_17_bss_270, void **, 0) = arg0;
    M2C_FIELD(&lbl_17_bss_270, s32 *, 0x24) = 0x2F0;
    M2C_FIELD(&lbl_17_bss_270, s8 *, 0x20) = 1;
    M2C_FIELD(&lbl_17_bss_270, f32 *, 4) = arg_sp94;
    M2C_FIELD(&lbl_17_bss_270, f32 *, 8) = arg_sp98;
    M2C_FIELD(&lbl_17_bss_270, f32 *, 0xC) = arg_sp9C;
    M2C_FIELD(&lbl_17_bss_270, f32 *, 0x10) = (f32) lbl_17_rodata_1D8;
    M2C_FIELD(&lbl_17_bss_270, s16 *, 0x28) = 0x41;
    M2C_FIELD(&lbl_17_bss_270, s8 *, 0x2A) = 5;
    if (fn_80025494((u32) &lbl_17_bss_270, arg_sp9C) == 0) {
        goto block_6;
    }
    if ((u8) M2C_FIELD(arg0, u8 *, 0x381) == 0) {
        goto block_6;
    }
    fn_800D335C((u32) &arg_sp54, (u32) &lbl_80386170, 0U, 0x140U, (u32) &arg_sp94, 0U, 0U, 1U, lbl_17_rodata_1DC);
    arg_sp4C = M2C_FIELD(&lbl_80386170, s32 *, 0);
    arg_sp50 = M2C_FIELD(&lbl_80386170, s32 *, 4);
    fn_800D21CC(&arg_sp4C, 0);
    arg_sp44 = M2C_FIELD(&lbl_80386170, s32 *, 0);
    arg_sp48 = M2C_FIELD(&lbl_80386170, s32 *, 4);
    fn_800D1680(&arg_sp44, -1, (s32) &lbl_17_rodata_110);
    M2C_FIELD(arg0, u8 *, 0x381) = 0U;
block_6:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x378) != 3) {
        goto block_9;
    }
    if ((u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x37C), u8 *, 0x2D1) == 0) {
        goto block_9;
    }
    arg_sp7C = M2C_FIELD(&lbl_17_rodata_7C, s32 *, 0);
    arg_sp80 = M2C_FIELD(&lbl_17_rodata_7C, s32 *, 4);
    arg_sp84 = M2C_FIELD(&lbl_17_rodata_7C, s32 *, 8);
    fn_800D335C((u32) &arg_sp3C, (u32) (arg0 + 0x3E0), (u32) arg0, 0x1A1U, (u32) &arg_sp7C, 0U, 0U, 1U, lbl_17_rodata_10C);
    arg_sp34 = M2C_FIELD(arg0, s32 *, 0x3E0);
    arg_sp38 = M2C_FIELD(arg0, s32 *, 0x3E4);
    fn_800D2EF8(&arg_sp34, (s32) (arg0 + 0x3A0));
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x37C), u8 *, 0x2D1) = 0U;
block_9:
    if ((u8) M2C_FIELD(arg0, u8 *, 0x380) == 0) {
        goto block_11;
    }
    arg_sp70 = M2C_FIELD(&lbl_17_rodata_88, s32 *, 0);
    arg_sp74 = M2C_FIELD(&lbl_17_rodata_88, s32 *, 4);
    arg_sp78 = M2C_FIELD(&lbl_17_rodata_88, s32 *, 8);
    fn_800D335C((u32) &arg_sp2C, (u32) (arg0 + 0x3E8), (u32) arg0, 0x1A0U, (u32) &arg_sp70, 0U, 0U, 1U, lbl_17_rodata_10C);
    arg_sp24 = M2C_FIELD(arg0, s32 *, 0x3E8);
    arg_sp28 = M2C_FIELD(arg0, s32 *, 0x3EC);
    fn_800D2EF8(&arg_sp24, (s32) (arg0 + 0x3A0));
    M2C_FIELD(arg0, u8 *, 0x380) = 0U;
block_11:
    if ((u8) M2C_FIELD(arg0, u8 *, 0x383) == 0) {
        goto block_16;
    }
    fn_800D31D8(arg0 + 0x3E0, 1, (s32) &lbl_17_rodata_19C);
    fn_800D31D8(arg0 + 0x3E8, 1, (s32) &lbl_17_rodata_19C);
    arg_sp5C = 0;
    arg_sp60 = -1;
    arg_sp64 = M2C_FIELD(&lbl_17_rodata_94, s32 *, 0);
    arg_sp68 = M2C_FIELD(&lbl_17_rodata_94, s32 *, 4);
    arg_sp6C = M2C_FIELD(&lbl_17_rodata_94, s32 *, 8);
    fn_800D335C((u32) &arg_sp1C, (u32) &arg_sp5C, (u32) arg0, 7U, (u32) &arg_sp64, 0U, 0U, 1U, lbl_17_rodata_10C);
    arg_sp14 = arg_sp5C;
    arg_sp18 = arg_sp60;
    fn_800D2EF8(&arg_sp14, (s32) (arg0 + 0x3A0));
    M2C_FIELD(arg0, u8 *, 0x383) = 0U;
block_16:
    temp_r4 = M2C_FIELD(arg0, void **, 0x100);
    temp_r30 = M2C_FIELD(arg0, s32 *, 0x10C) * 0x2AAA;
    temp_f28 = M2C_FIELD(arg0, f32 *, 0x388) - M2C_FIELD(temp_r4, f32 *, 0x140);
    temp_f27 = M2C_FIELD(arg0, f32 *, 0x38C) - M2C_FIELD(temp_r4, f32 *, 0x144);
    temp_f31 = M2C_FIELD(arg0, f32 *, 0x390) - M2C_FIELD(temp_r4, f32 *, 0x148);
    temp_f29 = temp_f27 * fn_8015F068(temp_r30);
    temp_f30 = (temp_f28 * fn_8015EFD0(temp_r30)) - temp_f29;
    temp_f29_2 = temp_f27 * fn_8015EFD0(temp_r30);
    temp_f1 = (temp_f28 * fn_8015F068(temp_r30)) + temp_f29_2;
    if ((u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x37C), u8 *, 0x2D0) == 0) {
        goto block_36;
    }
    if (M2C_FIELD(arg0, s16 *, 0xDE) <= 0) {
        goto block_36;
    }
    var_f2 = (temp_f30 * temp_f30) + (temp_f31 * temp_f31);
    if (!(var_f2 > lbl_17_rodata_C0)) {
        goto block_20;
    }
    temp_f3 = __frsqrte(var_f2);
    temp_f3_2 = lbl_17_rodata_1E0 * temp_f3 * -(((f64) var_f2 * (temp_f3 * temp_f3)) - lbl_17_rodata_1E8);
    temp_f3_3 = lbl_17_rodata_1E0 * temp_f3_2 * -(((f64) var_f2 * (temp_f3_2 * temp_f3_2)) - lbl_17_rodata_1E8);
    var_f2 = (f32) ((f64) var_f2 * (lbl_17_rodata_1E0 * temp_f3_3 * -(((f64) var_f2 * (temp_f3_3 * temp_f3_3)) - lbl_17_rodata_1E8)));
    goto block_35;
block_20:
    if (!(var_f2 < lbl_17_rodata_C0)) {
        goto block_22;
    }
    var_f2 = lbl_80385AA8;
    goto block_35;
block_22:
    arg_sp10 = var_f2;
    temp_r3 = (*( s32 *)(void *)&(arg_sp10)) & 0x7F800000;
    if (temp_r3 == 0x7F800000) {
        goto block_26;
    }
    if (temp_r3 >= 0x7F800000) {
        goto block_32;
    }
    if (temp_r3 == 0) {
        goto block_29;
    }
    goto block_32;
block_26:
    if (!((*( s32 *)(void *)&(arg_sp10)) & 0x7FFFFF)) {
        goto block_28;
    }
    var_r0 = 1;
    goto block_33;
block_28:
    var_r0 = 2;
    goto block_33;
block_29:
    if (!((*( s32 *)(void *)&(arg_sp10)) & 0x7FFFFF)) {
        goto block_31;
    }
    var_r0 = 5;
    goto block_33;
block_31:
    var_r0 = 3;
    goto block_33;
block_32:
    var_r0 = 4;
block_33:
    if (var_r0 != 1) {
        goto block_35;
    }
    var_f2 = lbl_80385AA8;
block_35:
    var_r30 = fn_8015F1BC(temp_f1, var_f2, M2C_ERROR(/* Read from unset register $f3 */));
    /* add `extern f32 fn_8015F1BC(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r6 = fn_8015F1BC(temp_f30, temp_f31, M2C_ERROR(/* Read from unset register $f3 */));
    goto block_37;
block_36:
    var_r6 = 0;
    var_r30 = 0;
block_37:
    temp_r5 = M2C_FIELD(arg0, s32 *, 0x90);
    M2C_FIELD(arg0, s32 *, 0x90) = (s32) (temp_r5 + (s16) ((s32) ((s16) (var_r30 - temp_r5) * lbl_80385AFC) >> 0xA));
    M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) + (s16) ((s32) ((s16) (var_r6 - M2C_FIELD(arg0, s32 *, 0x94)) * lbl_80385AFC) >> 0xA));
block_38:
    return;
}
