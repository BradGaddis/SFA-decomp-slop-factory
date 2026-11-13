#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80017B64();
extern "C" M2C_UNK fn_80017B74();
extern "C" M2C_UNK fn_801603CC(void *, M2C_UNK);
extern "C" M2C_UNK fn_8017A6A8();
extern "C" M2C_UNK fn_8017A6CC();
extern "C" M2C_UNK fn_8017BAAC(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8018A740(M2C_UNK);
extern "C" M2C_UNK fn_8019557C(M2C_UNK);
extern "C" M2C_UNK fn_8019564C(M2C_UNK);
extern "C" M2C_UNK fn_801956E4(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80195794(M2C_UNK);
extern "C" M2C_UNK fn_801957A8(M2C_UNK);
extern "C" M2C_UNK fn_801959DC(M2C_UNK);
extern "C" M2C_UNK fn_801F7320(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

M2C_UNK memset(s32, M2C_UNK, s32);                  /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802119E4;
extern "C" f32 lbl_80389144;

extern "C" u32 fn_800C3824(u32 arg0) {
    M2C_UNK sp34;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    s16 temp_r3_2;
    s32 temp_r3;
    u32 temp_r30;

    fn_801603CC(&sp20, 0x14);
    sp20 = 0x700000;
    sp24 = 0x280;
    sp28 = 0x1C0;
    sp2C = 3;
    sp30 = 1;
    fn_8019557C(0U);
    spC = sp20;
    sp10 = 0x280;
    sp14 = 0x1C0;
    sp18 = 3;
    sp1C = 1;
    temp_r30 = fn_8019564C((u32) &spC);
    fn_8017A6A8();
    fn_8017A6CC();
    if ((u32) M2C_ERROR(/* Read from unset register $r3 */) < (u32) ((sp24 * sp28 * 8) + 0x800)) {
        return -1U;
    }
    fn_801956E4(0x11000000, 0x11000001);
    fn_8017BAAC(0x11000000U, (u32) &sp8, 0U);
    memset(sp8, 0, sp24 * sp28 * 4);
    fn_8017BAAC(0x11000001U, (u32) &sp8, 0U);
    memset(sp8, 0, sp24 * sp28 * 4);
    if ((u32) (fn_80017B74() + 0x140000) < temp_r30) {
        return -1U;
    }
    temp_r3 = fn_80017B64();
    sp8 = temp_r3;
    fn_80195794(temp_r3);
    fn_801F7320((u32) &sp34, (u32) &lbl_802119E4, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    temp_r3_2 = fn_8018A740(fn_801957A8((s32) &sp34));
    switch (temp_r3_2) {                            /* irregular */
    case 0:
        fn_801959DC(1);
        break;
    default:
    case 5:
        fn_801959DC(0);
        break;
    }
    M2C_FIELD(arg0, s32 *, 0xB0) = 1;
    M2C_FIELD(arg0, s32 *, 0x80) = 0;
    M2C_FIELD(arg0, s32 *, 0x84) = 1;
    M2C_FIELD(arg0, f32 *, 0x78) = (f32) lbl_80389144;
    return 0U;
}
