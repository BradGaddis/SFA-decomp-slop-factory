#include "types.h"



extern "C" M2C_UNK DCFlushRange(void *, M2C_UNK);

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800F5414(M2C_UNK);
extern "C" f32 fn_8015EFD0(s32);
extern "C" f32 fn_8015F068(s32);
extern "C" M2C_UNK fn_80181810(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80181854();
extern "C" M2C_UNK fn_80181D70(M2C_UNK, void *);
extern "C" M2C_UNK fn_80182218(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80182604(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801849A4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80184F1C(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8018507C(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80185370(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801855BC(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801861BC(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801862C0(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80188110(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801F9500();

extern "C" M2C_UNK fn_800D6DF4();                              /* extern */
extern "C" M2C_UNK fn_801819CC(void *);                     /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8021559C;
__declspec(section ".data") extern M2C_UNK lbl_8025B138;
__declspec(section ".data") extern M2C_UNK lbl_8025B178;
__declspec(section ".data") extern M2C_UNK lbl_802D2D40;
__declspec(section ".data") extern M2C_UNK lbl_802D3A00;
extern "C" M2C_UNK *lbl_80386248;
extern "C" s32 lbl_8038624C;
extern "C" u32 lbl_80386250;
extern "C" u8 lbl_80386254;
extern "C" const f32 lbl_80389864;
extern "C" const f32 lbl_80389878;
extern "C" const f32 lbl_8038987C;
extern "C" const f64 lbl_80389880;
extern "C" const f32 lbl_80389888;
extern "C" const f32 lbl_803898BC;
extern "C" const f32 lbl_803898DC;
extern "C" const f32 lbl_803898EC;

extern "C" u32 fn_800EDDC4(u32 arg0) {
    s32 sp14;
    s32 sp10;
    f32 temp_f25;
    f32 temp_f30;
    M2C_UNK *var_r31;
    f32 temp_f24;
    s32 spC;
    f32 temp_f26;
    f32 temp_f31;
    f32 temp_f27;
    f32 temp_f29;
    s32 sp8;
    f32 temp_f26_2;
    f32 temp_ret;
    f64 var_f0;
    s32 temp_r27;
    s32 temp_r3;
    s32 var_r28;

    fn_800D6DF4();
    if ((s8) lbl_80386254 != 0) {
        goto block_2;
    }
    lbl_80386250 = 1U;
    lbl_80386254 = 1;
block_2:
    if ((u32) lbl_80386250 == 0U) {
        goto block_4;
    }
    lbl_80386248 = &lbl_802D3A00;
    fn_80181810((s32) &lbl_802D3A00, 0xE0);
    fn_80181D70(0U, &lbl_8025B138);
    fn_801819CC(&lbl_8025B178);
    sp8 = 0x3C;
    fn_80188110(0, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, sp8);
    fn_80182604(1U, 1U, 1U, 0U, 0U);
    fn_80182218(0U, 1U, 4U, 0U, 0x7DU);
    fn_801862C0(0, 0, 0, 4, 0, 0, 5);
    fn_801849A4(4U, 0U, 0U, 1U, 0U, 0U, 2U);
    sp8 = 1;
    spC = 0;
    fn_80185370(0U, 0xFU, 0xFU, 0xFU, 0xAU, 0U, 0U, 0U, sp8, spC);
    sp8 = 1;
    spC = 0;
    sp10 = 0;
    sp14 = 0;
    fn_801855BC(0U, 7U, 5U, 4U, 7U, 0U, 0U, 0U, sp8, spC, sp10, sp14);
    fn_801861BC(7U, 0U, 0U, 7U, 0U);
    fn_80184F1C(1U, 4U, 5U, 0U);
    fn_8018507C(1, 3, 0);
    temp_r3 = fn_80181854();
    lbl_8038624C = temp_r3;
    DCFlushRange(&lbl_802D3A00, temp_r3);
    lbl_80386250 = 0U;
block_4:
    M2C_FIELD(arg0, f32 *, 0x10) = (f32) lbl_80389864;
    M2C_FIELD(arg0, f32 *, 0x14) = (f32) lbl_803898BC;
    M2C_FIELD(arg0, f32 *, 0x18) = (f32) lbl_80389864;
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) lbl_80389864;
    M2C_FIELD(arg0, f32 *, 0x20) = (f32) lbl_80389864;
    M2C_FIELD(arg0, f32 *, 0x24) = (f32) lbl_803898EC;
    M2C_FIELD(arg0, f32 *, 0x28) = (f32) lbl_80389864;
    M2C_FIELD(arg0, f32 *, 0x30) = (f32) lbl_803898DC;
    M2C_FIELD(arg0, f32 *, 0x34) = (f32) lbl_80389864;
    M2C_FIELD(arg0, f32 *, 0x38) = (f32) lbl_80389864;
    M2C_FIELD(arg0, u32 *, 0x3C) = fn_800F5414((u32) &lbl_8021559C);
    var_r31 = &lbl_802D2D40;
    temp_f29 = lbl_80389888;
    var_r28 = 0;
    temp_f30 = lbl_80389878;
    temp_f31 = lbl_80389864;
    temp_f27 = lbl_8038987C;
loop_5:
    if (temp_f31 != ((temp_f29 * (f32) fn_801F9500()) / temp_f30)) {
        goto block_7;
    }
    var_f0 = lbl_80389880;
    goto block_8;
block_7:
  var_f0 = __frsqrte((lbl_80389888 * (f32) fn_801F9500()) / lbl_80389878) * (f64) temp_f26;
     temp_f26 = (lbl_80389888 * (f32) fn_801F9500()) / lbl_80389878;
block_8:
    temp_f26_2 = (f32) var_f0;
    temp_r27 = (s32) (f32) ((fn_801F9500() << 0x10) / 32767);
    temp_f24 = temp_f26_2 * fn_8015EFD0(temp_r27);
    temp_f25 = (temp_f27 * (f32) fn_801F9500()) / temp_f30;
    /* add `extern f32 fn_8015F068(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_8015F068(temp_r27);
    var_r28 += 1;
    M2C_FIELD(var_r31, f32 *, 0) = (f32) (temp_f26_2 * temp_ret);
    M2C_FIELD(var_r31, f32 *, 4) = temp_f25;
    M2C_FIELD(var_r31, f32 *, 8) = temp_f24;
    var_r31 += 3;
    if (var_r28 < 0x3C) {
        goto loop_5;
    }
    return (*( u32 *)(void *)&(temp_ret));
}
