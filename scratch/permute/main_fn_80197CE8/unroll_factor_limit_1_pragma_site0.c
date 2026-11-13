#pragma ppc_unroll_factor_limit 1
#include "types.h"
extern u32 fn_80197E50();
extern u32 fn_80197EC4();

M2C_UNK fn_8019EAB4();                              /* extern */
M2C_UNK fn_801A5E94();                              /* extern */
M2C_UNK fn_801A894C();                              /* extern */
M2C_UNK fn_801AAA9C();                              /* extern */
M2C_UNK memset(void *, M2C_UNK, M2C_UNK);           /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80216910;
__declspec(section ".data") extern volatile s32 lbl_80296F90;
__declspec(section ".data") extern M2C_UNK lbl_8034AEA0;

extern M2C_UNK fn_80197E2C;
extern M2C_UNK fn_80197EA0;
extern M2C_UNK fn_80197E74;
void fn_80197CE8(void) {
    M2C_FIELD(&lbl_8034AEA0, M2C_UNK **, 0xC14) = &lbl_80216910;
    if ((s32) M2C_FIELD(&lbl_8034AEA0, s32 *, 0) == 0) {
        fn_8019DBF0();
        fn_8019DBD0();
        fn_801AA5CC();
        fn_801AA4F8();
        fn_801A96C0();
        fn_8019EAB4();
        fn_801A1FB0();
        fn_801991E4();
        fn_801A5E94();
        fn_801A56D0();
        fn_801A894C();
        fn_801AAA9C();
        fn_801A5690();
        fn_801A8144((s32) fn_80197EC4, 0);
        memset((u8 *)&lbl_8034AEA0 + 0x14, 0, 0xC00);
        if ((fn_801A4DEC() == 1) && ((s32) lbl_80296F90 == 1)) {
            fn_801AAFEC(2U, 1U, (u32) fn_80197E50, 0U);
            M2C_FIELD(&lbl_8034AEA0, u32 *, 0xC) = fn_801AB2E8(4U, (u32) fn_80197E2C, 0U);
            M2C_FIELD(&lbl_8034AEA0, u32 *, 8) = fn_801AB2E8(5U, (u32) fn_80197EA0, 0U);
        } else {
            M2C_FIELD(&lbl_8034AEA0, u32 *, 8) = fn_801AB2E8(5U, (u32) fn_80197E74, 0U);
        }
        M2C_FIELD(&lbl_8034AEA0, s32 *, 0x10) = 0;
        fn_801A268C(0x3C);
        fn_8019DBB0();
    }
    M2C_FIELD(&lbl_8034AEA0, s32 *, 0) = (s32) (M2C_FIELD(&lbl_8034AEA0, s32 *, 0) + 1);
}
