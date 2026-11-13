#include "types.h"



extern "C" M2C_UNK DCFlushRange(void *, M2C_UNK);

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8015EFD0(M2C_UNK);
extern "C" M2C_UNK fn_8015F068(M2C_UNK);
extern "C" M2C_UNK fn_8016F2BC(M2C_UNK, void *);
extern "C" M2C_UNK fn_8017F550(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80181810(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80181854();
extern "C" M2C_UNK fn_80181D70(M2C_UNK);
extern "C" M2C_UNK fn_80182218(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80182458(M2C_UNK);
extern "C" M2C_UNK fn_80182604(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801849A4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80184F1C(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8018507C(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80185370(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801855BC(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801861BC(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801862C0(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80188110(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

extern "C" M2C_UNK fn_800D6DF4();                              /* extern */
extern "C" M2C_UNK fn_801819CC(void *);                     /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8021527C;
__declspec(section ".data") extern volatile s32 lbl_80215288;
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

extern "C" u32 fn_800ECC2C(u32 arg0, f32 farg0, f32 farg1) {
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    s32 temp_r27;
    s32 temp_r29;
    s32 temp_r30;
    s32 temp_r31;
    s32 temp_r3;
    s32 temp_r5;
    M2C_UNK *phi_r28;
    s32 phi_r29;

    fn_800D6DF4();
    if ((s8) lbl_8038623C == 0) {
        lbl_80386238 = 1U;
        lbl_8038623C = 1;
    }
    if ((u32) lbl_80386238 != 0U) {
        temp_f27 = lbl_80389820;
        temp_f29 = lbl_80389854;
        temp_f30 = lbl_80389818;
        temp_f31 = lbl_80389814;
        phi_r29 = 0;
        phi_r28 = &lbl_802D2AE0;
        do {
            temp_r27 = (s32) ((temp_f27 * (f32) phi_r29) / temp_f29);
            temp_f26 = fn_8015F068(temp_r27) * temp_f30;
            temp_r29 = phi_r29 + 1;
            M2C_FIELD(phi_r28, f32 *, 0) = (f32) (fn_8015EFD0(temp_r27) * temp_f30);
            M2C_FIELD(phi_r28, f32 *, 4) = temp_f31;
            M2C_FIELD(phi_r28, f32 *, 8) = temp_f26;
            phi_r29 = temp_r29;
            phi_r28 += 0xC;
        } while (temp_r29 < 0xC);
        lbl_80386238 = 0U;
        M2C_FIELD(&lbl_802D2AE0, f32 *, 0x90) = (f32) M2C_FIELD(&lbl_802D2AE0, f32 *, 0);
        M2C_FIELD(&lbl_802D2AE0, f32 *, 0x94) = (f32) M2C_FIELD(&lbl_802D2AE0, f32 *, 4);
        M2C_FIELD(&lbl_802D2AE0, f32 *, 0x98) = (f32) M2C_FIELD(&lbl_802D2AE0, f32 *, 8);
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
    fn_80181D70(0U);
    fn_801819CC(&lbl_8025B0D8);
    sp8 = 0x3C;
    fn_80188110(0, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, M2C_ERROR(/* Unable to find stack arg 0x0 in block */));
    fn_801849A4(4U, 0U, 0U, 1U, 0U, 0U, 2U, M2C_ERROR(/* Read from unset register $r10 */));
    fn_801849A4(5U, 0U, 0U, 0U, 0U, 0U, 2U, M2C_ERROR(/* Read from unset register $r10 */));
    fn_80182458(0);
    temp_r31 = M2C_FIELD(&lbl_8021527C, s32 *, 4);
    temp_r30 = lbl_80215288;
    sp18 = 0;
    fn_8016F2BC(0x01000014, &sp18);
    temp_r5 = sp18 | (temp_r31 | temp_r30);
    sp18 = temp_r5;
    fn_8017F550(0, 0x100001C2, temp_r5, 0);
    fn_80182604(1U, 1U, 1U, 0U, 0U, M2C_ERROR(/* Read from unset register $r8 */));
    fn_80182218(0U, 1U, 4U, 0U, 0x7DU);
    fn_801862C0(0, 0, 0, 4, 0xFF, 0xFF, 0xFF);
    sp8 = 1;
    spC = 0;
    fn_80185370(0U, 0xFU, 0xFU, 0xFU, 0xAU, 0U, 0U, 0U);
    sp8 = 1;
    spC = 0;
    sp10 = 0;
    sp14 = 0;
    fn_801855BC(0U, 7U, 4U, 5U, 7U, 0U, 0U, 0U);
    fn_801861BC(7U, 0U, 0U, 7U, 0U);
    fn_80184F1C(1U, 4U, 1U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
    fn_8018507C(1, 3, 0);
    temp_r3 = fn_80181854();
    lbl_80386234 = temp_r3;
    return DCFlushRange(&lbl_802D2BC0, temp_r3);
}
