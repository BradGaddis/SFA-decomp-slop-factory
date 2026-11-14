#include "types.h"



extern "C" M2C_UNK DCFlushRange(void *, M2C_UNK);

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800F5414(M2C_UNK);
extern "C" M2C_UNK fn_8015EFD0(M2C_UNK);
extern "C" M2C_UNK fn_8015F068(M2C_UNK);
extern "C" M2C_UNK fn_80181810(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80181854();
extern "C" M2C_UNK fn_80181D70(M2C_UNK);
extern "C" M2C_UNK fn_80182218(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80182604(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801849A4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80184F1C(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8018507C(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80185370(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801855BC(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801861BC(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801862C0(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80188110(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801F9500();

extern "C" M2C_UNK fn_800D6DF4();                              /* extern */
extern "C" M2C_UNK fn_801819CC(void *);                     /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80215610;
__declspec(section ".data") extern M2C_UNK lbl_8025B360;
__declspec(section ".data") extern M2C_UNK lbl_802D3BC0;
extern "C" s32 lbl_80385640;
extern "C" M2C_UNK *lbl_80386274;
extern "C" s32 lbl_80386278;
extern "C" u32 lbl_8038627C;
extern "C" u8 lbl_80386280;
extern "C" const f32 lbl_80389940;
extern "C" const f32 lbl_80389948;
extern "C" const f32 lbl_8038994C;
extern "C" const f32 lbl_80389954;
extern "C" f32 lbl_80389988;
extern "C" const f32 lbl_8038998C;
extern "C" const f32 lbl_80389990;

extern "C" u32 fn_800F1234(u32 arg0) {
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f30;
    s32 temp_r29;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 phi_r28;
    s32 phi_r27;
    u8 *phi_r26;
    temp_f27 = lbl_8038994C;
    temp_f28 = lbl_80389990;

    fn_800D6DF4();
    if ((s8) lbl_80386280 == 0) {
        lbl_8038627C = 1U;
        lbl_80386280 = 1;
    }
    if ((u32) lbl_8038627C != 0U) {
        lbl_80386274 = &lbl_802D3BC0;
        fn_80181810((s32) &lbl_802D3BC0, 0x180);
        fn_80181D70(0U);
        fn_801819CC(&lbl_8025B360);
        sp8 = 0x3C;
        fn_80188110(0, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, M2C_ERROR(/* Unable to find stack arg 0x0 in block */));
        fn_80182604(1U, 1U, 1U, 0U, 0U, M2C_ERROR(/* Read from unset register $r8 */));
        fn_80182218(0U, 1U, 4U, 0U, 0x7DU);
        fn_801862C0(0, 0, 0, 4, 0, 0, 5);
        fn_801849A4(4U, 0U, 0U, 1U, 0U, 0U, 2U, M2C_ERROR(/* Read from unset register $r10 */));
        sp8 = 1;
        spC = 0;
        fn_80185370(0U, 0xFU, 9U, 0xDU, 0xAU, 0U, 2U, 1U);
        sp8 = 1;
        spC = 0;
        sp10 = 0;
        sp14 = 0;
        fn_801855BC(0U, 7U, 4U, 5U, 7U, 0U, 0U, 0U);
        fn_801861BC(7U, 0U, 0U, 7U, 0U);
        fn_80184F1C(1U, 4U, 1U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
        fn_8018507C(1, 3, 0);
        /* add `extern f32 fn_80181854(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_r3_2 = fn_80181854();
        lbl_80386278 = temp_r3_2;
        DCFlushRange(&lbl_802D3BC0, temp_r3_2);
        lbl_8038627C = 0U;
    }
    M2C_FIELD(arg0, u32 *, 0x20) = fn_800F5414((u32) &lbl_80215610);
    M2C_FIELD(arg0, f32 *, 0x10) = (f32) lbl_80389940;
    temp_f29 = lbl_80389948;
    temp_f30 = lbl_80389954;
    M2C_FIELD(arg0, f32 *, 0x18) = (f32) ((f32) fn_801F9500() / lbl_80389988);
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) lbl_8038998C;
    M2C_FIELD(arg0, s32 *, 0x14) = (s32) lbl_80385640;
    phi_r28 = 0;
    phi_r27 = 0;
    phi_r26 = (unsigned char *) ((void *) arg0);
loop_6:
    temp_r3 = M2C_FIELD(arg0, s32 *, 0x14);
    if (phi_r28 < temp_r3) {
        temp_r29 = phi_r27 / (s32) (temp_r3 - 1);
        M2C_FIELD(phi_r26, f32 *, 0x24) = fn_8015F068(temp_r29);
        M2C_FIELD(phi_r26, f32 *, 0x28) = fn_8015EFD0(temp_r29);
        M2C_FIELD(phi_r26, f32 *, 0x2C) = temp_f27;
        M2C_FIELD(phi_r26, f32 *, 0x30) = (f32) ((f32) fn_801F9500() / temp_f28);
        M2C_FIELD(phi_r26, f32 *, 0x34) = (f32) (temp_f27 / (temp_f30 + ((temp_f29 * (f32) fn_801F9500()) / temp_f28)));
        phi_r28 += 1;
        phi_r27 += 0x8000;
        phi_r26 += 0x14;
        goto loop_6;
    }
    return (u32) temp_r3;
}
