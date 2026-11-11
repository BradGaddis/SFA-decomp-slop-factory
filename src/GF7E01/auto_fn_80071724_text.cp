#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8001A050(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8001A0C8(M2C_UNK);
extern "C" M2C_UNK fn_80068904(M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_8022A2D0;
__declspec(section ".data") extern M2C_UNK lbl_802BD11C;
__declspec(section ".data") extern s16 lbl_802BD134;
extern "C" s32 lbl_80385DCC;
extern "C" s32 lbl_80385DD0;
extern "C" s32 lbl_80385E48;
extern "C" s32 lbl_80385E4C;
extern "C" s32 lbl_80385E50;
extern "C" s32 lbl_80385E54;
extern "C" s32 lbl_80385E58;
extern "C" s32 lbl_80385E5C;
extern "C" s32 lbl_80385E60;

extern "C" u32 fn_80071724(s32 arg0) {
    s32 temp_r0;
    s32 temp_r28;
    s32 temp_r28_2;
    s32 temp_r31;
    s32 temp_r6;
    u8 *temp_r29;

    if ((arg0 < 0) || (arg0 >= 0x20)) {
        return -1U;
    }
    if ((s32) lbl_80385E60 != 0) {
        return -1U;
    }
    if ((s32) lbl_80385E4C >= 6) {
        return -1U;
    }
    temp_r28 = arg0 * 4;
    temp_r29 = (u8 *) &lbl_8022A2D0;
    lbl_80385E5C = 0;
    temp_r31 = (fn_8001A0C8( (M2C_UNK)(M2C_FIELD(temp_r29, u32 *, temp_r28)) ) + 0x1F) & 0xFFFFFFE0;
    if (temp_r31 >= (s32) (lbl_80385E58 - lbl_80385E54)) {
        lbl_80385E5C |= 0x80;
        return -1U;
    }
    temp_r28_2 = lbl_80385E48 + lbl_80385E54;
    fn_8001A050( (M2C_UNK)(M2C_FIELD(temp_r29, u32 *, temp_r28)) , temp_r28_2, temp_r31);
    temp_r6 = lbl_80385E4C * 4;
    M2C_FIELD(&lbl_802BD11C, u32 *, temp_r6) = temp_r28_2;
    (&lbl_802BD134)[lbl_80385E4C] = (s16) arg0;
    lbl_80385DD0 = lbl_80385E48;
    fn_80068904( (M2C_UNK) (*((volatile u32 *) ((u8 *) &lbl_802BD11C + temp_r6))) );
    temp_r0 = lbl_80385E4C + 1;
    lbl_80385E54 += temp_r31;
    lbl_80385DCC = (s32) lbl_802BD134;
    lbl_80385E4C = temp_r0;
    lbl_80385E50 = temp_r0;
    return 0U;
}
