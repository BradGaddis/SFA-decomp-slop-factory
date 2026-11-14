#include "types.h"

extern s32 fn_80135E0C();                                  /* extern */
extern M2C_UNK fn_801AAA9C();                           /* extern */
extern void fn_801A5040();
__declspec(section ".data") extern s32 lbl_80217B0C;
__declspec(section ".data") extern M2C_UNK lbl_802971C0;
__declspec(section ".data") extern M2C_UNK lbl_80350F48;

extern void *memcpy(...);
    extern M2C_UNK fn_801A5244;
    extern M2C_UNK fn_801A510C;
    extern M2C_UNK fn_801A5164;
    extern M2C_UNK fn_801A5214;
    extern M2C_UNK fn_801A5300;
    extern M2C_UNK fn_801A536C;
void fn_801A4E08(u32 arg0) {
    if ((s32) M2C_FIELD(&lbl_80350F48, s32 *, 4) == 0) {
        fn_801AAA9C(lbl_80217B0C);
        fn_801AADA4((s32) fn_801A536C, 0);
        fn_801AAD94((s32) fn_801A5300, 0);
        if (arg0 == 0) {
            M2C_FIELD(&lbl_802971C0, s32 *, 0x10) = 0x10;
            M2C_FIELD(&lbl_802971C0, s32 *, 0) = 1;
            if (M2C_FIELD(&lbl_802971C0, s32 *, 0)) M2C_FIELD(&lbl_802971C0, u32 *, 4) = 8U;
            M2C_FIELD(&lbl_802971C0, u32 *, 8) = 0xCU;
            M2C_FIELD(&lbl_802971C0, u32 *, 0xC) = 0xEU;
            M2C_FIELD(&lbl_802971C0, u32 *, 0x14) = 0x18U;
        } else {
            M2C_FIELD(&lbl_802971C0, s32 *, 0) = (s32) M2C_FIELD(arg0, s32 *, 0);
            M2C_FIELD(&lbl_802971C0, u32 *, 4) = (u32) M2C_FIELD(arg0, u32 *, 4);
            M2C_STRUCT_COPY(&lbl_802971C0, arg0, 0x10);
        }
        fn_801363C4((u32) ((u8 *)&lbl_80350F48 + 0x970), (u32) fn_801A5214, 0U, (u32) ((u8 *)&lbl_80350F48 + 0x6CB0 + 0x1000), 0x1000U, M2C_FIELD(&lbl_802971C0, u32 *, 4), 1U);
        fn_801363C4((u32) ((u8 *)&lbl_80350F48 + 0x340), (u32) fn_801A5164, 0U, (u32) ((u8 *)&lbl_80350F48 + 0x4CB0 + 0x2000), 0x2000U, M2C_FIELD(&lbl_802971C0, u32 *, 8), 1U);
        fn_801363C4((u32) ((u8 *)&lbl_80350F48 + 0x658), (u32) fn_801A510C, 0U, (u32) ((u8 *)&lbl_80350F48 + 0x2CB0 + 0x2000), 0x2000U, M2C_FIELD(&lbl_802971C0, u32 *, 0xC), 1U);
        fn_801363C4((u32) ((u8 *)&lbl_80350F48 + 0x28), (u32) &fn_801A5040, 0U, (u32) ((u8 *)&lbl_80350F48 + 0xCB0 + 0x2000), 0x2000U, M2C_FIELD(&lbl_802971C0, u32 *, 0x14), 1U);
        M2C_FIELD(&lbl_80350F48, s32 *, 0x24) = fn_80135E0C();
        M2C_FIELD(&lbl_80350F48, s32 *, 0xC94) = 1;
        M2C_FIELD(&lbl_80350F48, s32 *, 0xCA4) = 1;
        M2C_FIELD(&lbl_80350F48, s32 *, 0xC9C) = 1;
        M2C_FIELD(&lbl_80350F48, s32 *, 0xCAC) = 1;
        M2C_FIELD(&lbl_80350F48, s32 *, 0xC90) = 0;
        M2C_FIELD(&lbl_80350F48, s32 *, 0xCA0) = 0;
        M2C_FIELD(&lbl_80350F48, s32 *, 0xC98) = 0;
        M2C_FIELD(&lbl_80350F48, s32 *, 0xCA8) = 0;
        M2C_FIELD(&lbl_80350F48, s32 *, 0xC8C) = 0;
        fn_8013684C((u32) ((u8 *)&lbl_80350F48 + 0x340));
        fn_8013684C((u32) ((u8 *)&lbl_80350F48 + 0x658));
        fn_8013684C((u32) ((u8 *)&lbl_80350F48 + 0x28));
        fn_801AAEE8(6U, (u32) fn_801A5244, 0U);
    }
    M2C_FIELD(&lbl_80350F48, s32 *, 4) = (s32) (M2C_FIELD(&lbl_80350F48, s32 *, 4) + 1);
}
