#include "types.h"



extern "C" M2C_UNK DCFlushRange(void *, M2C_UNK);

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800F5414(M2C_UNK);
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
extern "C" M2C_UNK fn_801F9500();

extern "C" M2C_UNK fn_800D6DF4();                              /* extern */
extern "C" M2C_UNK fn_801819CC(void *);                     /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8021569C;
__declspec(section ".data") extern M2C_UNK lbl_8025B4D8;
__declspec(section ".data") extern M2C_UNK lbl_802D3E20;
extern "C" M2C_UNK *lbl_80386298;
extern "C" s32 lbl_8038629C;
extern "C" u32 lbl_803862A0;
extern "C" u8 lbl_803862A4;
extern "C" const f32 lbl_80389A18;
extern "C" const f32 lbl_80389A68;
extern "C" const f32 lbl_80389AAC;

extern "C" u32 fn_800F4128(u32 arg0, f32 farg0, f32 farg1, f32 farg2) {
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 temp_r3_2;
    u32 temp_r3;

    fn_800D6DF4();
    if ((s8) lbl_803862A4 != 0) {
        goto block_2;
    }
    lbl_803862A0 = 1U;
    lbl_803862A4 = 1;
block_2:
    if ((u32) lbl_803862A0 == 0U) {
        goto block_4;
    }
    lbl_80386298 = &lbl_802D3E20;
    fn_80181810((s32) &lbl_802D3E20, 0x180);
    fn_80181D70(0U);
    fn_801819CC(&lbl_8025B4D8);
    sp8 = 0x3C;
    fn_80188110(0, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, M2C_ERROR(/* Unable to find stack arg 0x0 in block */));
    fn_80182604(1U, 1U, 1U, 0U, 0U, M2C_ERROR(/* Read from unset register $r8 */));
    fn_80182218(0U, 1U, 4U, 0U, 0x7DU);
    fn_801862C0(0, 0, 0, 4, 0, 0, 5);
    fn_801849A4(4U, 0U, 0U, 1U, 0U, 0U, 2U, M2C_ERROR(/* Read from unset register $r10 */));
    sp8 = 1;
    spC = 0;
    fn_80185370(0U, 0xFU, 8U, 0xAU, 0xFU, 0U, 0U, 0U);
    sp8 = 1;
    spC = 0;
    sp10 = 0;
    sp14 = 0;
    fn_801855BC(0U, 7U, 4U, 5U, 7U, 0U, 0U, 0U);
    fn_801861BC(7U, 0U, 0U, 7U, 0U);
    fn_80184F1C(1U, 4U, 1U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
    fn_8018507C(1, 3, 0);
    fn_80182458(0);
    temp_r3_2 = fn_80181854();
    *((s32 *) &lbl_8038629C) = temp_r3_2;
    DCFlushRange(&lbl_802D3E20, temp_r3_2);
    lbl_803862A0 = 0U;
block_4:
    M2C_FIELD(arg0, s32 *, 0x10) = 1;
    M2C_FIELD(arg0, f32 *, 0x14) = (f32) fn_801F9500();
    M2C_FIELD(arg0, s32 *, 0x1BC) = (s32) (arg0 + 0xCC);
    M2C_FIELD(arg0, f32 *, 0x18) = (f32) lbl_80389AAC;
    M2C_FIELD(arg0, f32 *, 0x24) = (f32) lbl_80389A68;
    M2C_FIELD(arg0, f32 *, 0x20) = (f32) lbl_80389A68;
    M2C_FIELD(arg0, f32 *, 0x28) = (f32) lbl_80389A18;
    M2C_FIELD(arg0, f32 *, 0x2C) = (f32) lbl_80389A18;
    M2C_FIELD(arg0, f32 *, 0x34) = (f32) lbl_80389A18;
    M2C_FIELD(arg0, f32 *, 0x30) = (f32) lbl_80389A18;
    M2C_FIELD(arg0, f32 *, 0x38) = (f32) lbl_80389A18;
    M2C_FIELD(arg0, f32 *, 0x3C) = (f32) lbl_80389A18;
    M2C_FIELD(arg0, s32 *, 0x40) = 0;
    M2C_FIELD(arg0, s32 *, 0x44) = -0x8000;
    M2C_FIELD(arg0, s32 *, 0x48) = 0;
    M2C_FIELD(arg0, s32 *, 0x4C) = 0x10000;
    M2C_FIELD(arg0, s32 *, 0x50) = 0xFFFF3334;
    M2C_FIELD(arg0, s32 *, 0x54) = 0;
    M2C_FIELD(arg0, s32 *, 0x58) = 0x2000;
    M2C_FIELD(arg0, s8 *, 0x5C) = 0x50;
    M2C_FIELD(arg0, s8 *, 0x5D) = 0x30;
    M2C_FIELD(arg0, s32 *, 0x60) = 0;
    M2C_FIELD(arg0, s32 *, 0x64) = 0x10000;
    M2C_FIELD(arg0, s32 *, 0x68) = 0;
    M2C_FIELD(arg0, s32 *, 0x6C) = 0x20000;
    M2C_FIELD(arg0, s32 *, 0x70) = 0xFFFF0000;
    M2C_FIELD(arg0, s32 *, 0x74) = 0;
    M2C_FIELD(arg0, s32 *, 0x78) = 0x1C71;
    M2C_FIELD(arg0, s8 *, 0x7C) = 0xDF;
    M2C_FIELD(arg0, s8 *, 0x7D) = 0x1F;
    M2C_FIELD(arg0, s32 *, 0x80) = 0;
    M2C_FIELD(arg0, s32 *, 0x84) = 0xFFFF5556;
    M2C_FIELD(arg0, s32 *, 0x88) = 0;
    M2C_FIELD(arg0, s32 *, 0x8C) = 0x14000;
    M2C_FIELD(arg0, s32 *, 0x90) = 0xFFFF4000;
    M2C_FIELD(arg0, s32 *, 0x94) = 0;
    M2C_FIELD(arg0, s32 *, 0x98) = 0x5555;
    M2C_FIELD(arg0, s8 *, 0x9C) = 0x80;
    M2C_FIELD(arg0, s8 *, 0x9D) = 0x20;
    M2C_FIELD(arg0, s32 *, 0xA0) = 0;
    M2C_FIELD(arg0, s32 *, 0xA4) = 0x6666;
    M2C_FIELD(arg0, s32 *, 0xA8) = 0;
    M2C_FIELD(arg0, s32 *, 0xAC) = 0x1B333;
    M2C_FIELD(arg0, s32 *, 0xB0) = 0xFFFF3334;
    M2C_FIELD(arg0, s32 *, 0xB4) = 0;
    M2C_FIELD(arg0, s32 *, 0xB8) = 0x2492;
    M2C_FIELD(arg0, s8 *, 0xBC) = 0xC0;
    M2C_FIELD(arg0, s8 *, 0xBD) = 0x20;
    temp_r3 = fn_800F5414((u32) &lbl_8021569C);
    M2C_FIELD(arg0, u32 *, 0x1C0) = temp_r3;
    return temp_r3;
}
