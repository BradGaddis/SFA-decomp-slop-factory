#include "types.h"

extern s32 fn_80135E0C();
extern void fn_801AAA9C();
extern void fn_801AADA4();
extern void fn_801AAD94();
extern void fn_801A5040();
extern void fn_801A510C();
extern void fn_801A5164();
extern void fn_801A5214();
extern void fn_801A5244();
extern void fn_801A5300();
extern void fn_801A536C();
extern void fn_801363C4();
extern void fn_8013684C();
extern void fn_801AAEE8();

__declspec(section ".data") extern volatile s32 lbl_80217B0C;
__declspec(section ".data") extern M2C_UNK lbl_802971C0;
__declspec(section ".data") extern M2C_UNK lbl_80350F48;

void fn_801A4E08(u32 arg0) {
    u16 s0;
    u8 *base = (u8 *) &lbl_80350F48;

    if ((s32) M2C_FIELD(base, s32 *, 4) == 0) {
        fn_801AAA9C(lbl_80217B0C);
        fn_801AADA4((s32) fn_801A536C, 0);
        fn_801AAD94((s32) fn_801A5300, 0);
        if (!arg0) {
            M2C_FIELD(&lbl_802971C0, u32 *, 0x10) = 0x10;
            M2C_FIELD(&lbl_802971C0, u32 *, 0x0) = 1;
            M2C_FIELD(&lbl_802971C0, u32 *, 0x4) = 8;
            M2C_FIELD(&lbl_802971C0, u32 *, 0x8) = 0xC;
            M2C_FIELD(&lbl_802971C0, u32 *, 0xC) = 0xE;
            M2C_FIELD(&lbl_802971C0, u32 *, 0x14) = 0x18;
        } else {
            M2C_FIELD(&lbl_802971C0, u32 *, 0x0) = M2C_FIELD(arg0, u32 *, 0x0);
            M2C_FIELD(&lbl_802971C0, u32 *, 0x4) = M2C_FIELD(arg0, u32 *, 0x4);
            M2C_FIELD(&lbl_802971C0, u32 *, 0x8) = M2C_FIELD(arg0, u32 *, 0x8);
            M2C_FIELD(&lbl_802971C0, u32 *, 0xC) = M2C_FIELD(arg0, u32 *, 0xC);
            M2C_FIELD(&lbl_802971C0, u32 *, 0x10) = M2C_FIELD(arg0, u32 *, 0x10);
            M2C_FIELD(&lbl_802971C0, u32 *, 0x14) = M2C_FIELD(arg0, u32 *, 0x14);
        }
        fn_801363C4((u32) (base + 0x970), (u32) fn_801A5214, 0U, (u32) (base + 0x6CB0 + 0x1000), 0x1000U, M2C_FIELD(&lbl_802971C0, u32 *, 0x4), 1U);
        fn_801363C4((u32) (base + 0x340), (u32) fn_801A5164, 0U, (u32) (base + 0x4CB0 + 0x2000), 0x2000U, M2C_FIELD(&lbl_802971C0, u32 *, 0x8), 1U);
        fn_801363C4((u32) (base + 0x658), (u32) fn_801A510C, 0U, (u32) (base + 0x2CB0 + 0x2000), 0x2000U, M2C_FIELD(&lbl_802971C0, u32 *, 0xc), 1U);
        fn_801363C4((u32) (base + 0x28), (u32) fn_801A5040, 0U, (u32) (base + 0xCB0 + 0x2000), 0x2000U, M2C_FIELD(&lbl_802971C0, u32 *, 0x14), 1U);
        M2C_FIELD(base, s32 *, 0x24) = fn_80135E0C();
        M2C_FIELD(base, s32 *, 0xC94) = 1;
        M2C_FIELD(base, s32 *, 0xCA4) = 1;
        M2C_FIELD(base, s32 *, 0xC9C) = 1;
        M2C_FIELD(base, s32 *, 0xCAC) = 1;
        M2C_FIELD(base, s32 *, 0xC90) = 0;
        M2C_FIELD(base, s32 *, 0xCA0) = 0;
        M2C_FIELD(base, s32 *, 0xC98) = 0;
        M2C_FIELD(base, s32 *, 0xCA8) = 0;
        M2C_FIELD(base, s32 *, 0xC8C) = 0;
        fn_8013684C((u32) (base + 0x340));
        fn_8013684C((u32) (base + 0x658));
        fn_8013684C((u32) (base + 0x28));
        fn_801AAEE8(6U, (u32) fn_801A5244, 0U);
    }
    M2C_FIELD(base, s32 *, 4) = (s32) (M2C_FIELD(base, s32 *, 4) + 1);
}
