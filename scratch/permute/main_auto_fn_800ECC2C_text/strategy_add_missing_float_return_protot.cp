#include "types.h"



extern "C" M2C_UNK DCFlushRange(void *, M2C_UNK);

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800D6DF4();
extern "C" M2C_UNK fn_8016F2BC(M2C_UNK, void *);
extern "C" M2C_UNK fn_8017F550(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80181810(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80181854();
extern "C" M2C_UNK fn_80181D70(M2C_UNK, void *);
extern "C" M2C_UNK fn_80182218(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80182458(M2C_UNK);
extern "C" M2C_UNK fn_80182604(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801849A4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80184F1C(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8018507C(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80185370(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801855BC(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801861BC(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801862C0(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80188110(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

typedef struct {
    f32 x;
    f32 z;
    f32 y;
} Vec_800ECC2C;

M2C_UNK fn_800D6DF4();                              /* extern */
M2C_UNK fn_801819CC(M2C_UNK *);                     /* extern */
f32 fn_8015F068(s32);                               /* extern */
f32 fn_8015EFD0(s32);                               /* extern */
extern "C" M2C_UNK lbl_8021527C;
extern "C" s32 lbl_80215288;
__declspec(section ".data") extern M2C_UNK lbl_8025B098;
__declspec(section ".data") extern M2C_UNK lbl_8025B0D8;
__declspec(section ".data") extern M2C_UNK lbl_802D2AE0;
__declspec(section ".data") extern M2C_UNK lbl_802D2BC0;
extern "C" M2C_UNK *lbl_80386230;
extern "C" s32 lbl_80386234;
extern "C" u32 lbl_80386238;
extern "C" u8 lbl_8038623C;
extern "C" const f32 lbl_80389814;
extern "C" const f32 lbl_80389818;
extern "C" const f32 lbl_8038981C;
extern "C" const f32 lbl_80389820;
extern "C" const f32 lbl_80389854;
extern "C" const f64 lbl_80389838;

extern "C" u32 fn_800ECC2C(u32 arg0, f32 farg0, f32 farg1) {
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 var_r29;
    Vec_800ECC2C *var_r28;
    union {
        u64 u;
        f64 d;
    } cvt;
    f32 fval;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    s32 temp_r27;
    s32 temp_r30;
    s32 temp_r31;
    s32 temp_r3;
    s32 temp_r5;
    s32 sp8;

    fn_800D6DF4();
    if ((s8) lbl_8038623C == 0) {
        lbl_80386238 = 1U;
        lbl_8038623C = 1;
    }
    if ((u32) lbl_80386238 != 0U) {
        temp_f27 = lbl_80389820;
        var_r28 = (Vec_800ECC2C *) &lbl_802D2AE0;
        temp_f29 = lbl_80389854;
        var_r29 = 0;
        temp_f30 = lbl_80389818;
        temp_f31 = lbl_80389814;
        do {
            cvt.u = 0x4330000000000000ULL | (u64) ((u32) var_r29 ^ 0x80000000U);
            fval = (f32) (cvt.d - lbl_80389838);
            temp_r27 = (s32) ((temp_f27 * fval) / temp_f29);
            temp_f26 = fn_8015F068(temp_r27) * temp_f30;
            var_r29 += 1;
            var_r28->x = fn_8015EFD0(temp_r27) * temp_f30;
            var_r28->y = temp_f31;
            var_r28->z = temp_f26;
            var_r28++;
        } while (var_r29 < 0xC);
        lbl_80386238 = 0U;
        M2C_FIELD(&lbl_802D2AE0, f32 *, 0x90) = M2C_FIELD(&lbl_802D2AE0, f32 *, 0);
        M2C_FIELD(&lbl_802D2AE0, f32 *, 0x94) = M2C_FIELD(&lbl_802D2AE0, f32 *, 4);
        M2C_FIELD(&lbl_802D2AE0, f32 *, 0x98) = M2C_FIELD(&lbl_802D2AE0, f32 *, 8);
    }
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, f32 *, 0x14) = (f32) lbl_80389814;
    M2C_FIELD(arg0, s32 *, 0x20) = 0;
    M2C_FIELD(arg0, f32 *, 0x18) = (f32) lbl_80389814;
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    M2C_FIELD(arg0, f32 *, 0x24) = (f32) lbl_80389814;
    M2C_FIELD(arg0, f32 *, 0x28) = (f32) lbl_80389814;
    M2C_FIELD(arg0, f32 *, 0x2C) = (f32) lbl_80389814;
    M2C_FIELD(arg0, f32 *, 0x30) = (f32) lbl_8038981C;
    M2C_FIELD(arg0, f32 *, 0x34) = (f32) lbl_80389814;
    M2C_FIELD(arg0, f32 *, 0x38) = (f32) lbl_80389814;
    M2C_FIELD(arg0, f32 *, 0x3C) = (f32) lbl_80389814;
    M2C_FIELD(arg0, f32 *, 0x40) = (f32) lbl_8038981C;
    M2C_FIELD(arg0, f32 *, 0x44) = (f32) lbl_80389814;
    M2C_FIELD(arg0, f32 *, 0x48) = (f32) lbl_80389814;
    M2C_FIELD(arg0, f32 *, 0x4C) = (f32) lbl_80389814;
    M2C_FIELD(arg0, f32 *, 0x50) = (f32) lbl_8038981C;
    M2C_FIELD(arg0, f32 *, 0x54) = (f32) lbl_80389814;
    M2C_FIELD(arg0, f32 *, 0x58) = (f32) lbl_80389814;
    M2C_FIELD(arg0, f32 *, 0x5C) = (f32) lbl_80389814;
    M2C_FIELD(arg0, f32 *, 0x60) = (f32) lbl_8038981C;
    lbl_80386230 = &lbl_802D2BC0;
    fn_80181810((s32) &lbl_802D2BC0, 0x180);
    fn_80181D70(0U, &lbl_8025B098);
    fn_801819CC((M2C_UNK *)(&lbl_8025B0D8));
    sp8 = 0x3C;
    fn_80188110(0, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, sp8);
    fn_801849A4(4U, 0U, 0U, 1U, 0U, 0U, 2U);
    fn_801849A4(5U, 0U, 0U, 0U, 0U, 0U, 2U);
    fn_80182458(0);
    temp_r31 = M2C_FIELD(&lbl_8021527C, s32 *, 4);
    temp_r30 = lbl_80215288;
    sp18 = 0;
    fn_8016F2BC(0x01000014, &sp18);
    temp_r5 = sp18 | (temp_r31 | temp_r30);
    sp18 = temp_r5;
    fn_8017F550(0, 0x100001C2, temp_r5, 0);
    fn_80182604(1U, 1U, 1U, 0U, 0U);
    fn_80182218(0U, 1U, 4U, 0U, 0x7DU);
    fn_801862C0(0, 0, 0, 4, 0xFF, 0xFF, 0xFF);
    sp8 = 1;
    spC = 0;
    fn_80185370(0U, 0xFU, 0xFU, 0xFU, 0xAU, 0U, 0U, 0U, sp8, spC);
    sp8 = 1;
    spC = 0;
    sp10 = 0;
    sp14 = 0;
    fn_801855BC(0U, 7U, 4U, 5U, 7U, 0U, 0U, 0U, sp8, spC, sp10, sp14);
    fn_801861BC(7U, 0U, 0U, 7U, 0U);
    fn_80184F1C(1U, 4U, 1U, 0U);
    fn_8018507C(1, 3, 0);
    /* add `extern f32 fn_80181854(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3 = fn_80181854();
    lbl_80386234 = temp_r3;
    return DCFlushRange(&lbl_802D2BC0, temp_r3);
}
