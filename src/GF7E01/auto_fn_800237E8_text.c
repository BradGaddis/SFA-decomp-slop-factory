#include "types.h"

extern const s32 lbl_80386F98;
extern const s32 lbl_80386F9C;
extern const s32 lbl_80386FA0;
extern const s32 lbl_80386FA4;
extern const s32 lbl_80386FA8;
extern const s32 lbl_80386FAC;
extern const s32 lbl_80386FB0;
extern u8 lbl_80223B40[];

s32 fn_800237E8(void);

__declspec(section ".ctors") static s32 (*const ctor_800237E8)(void) = fn_800237E8;

s32 fn_800237E8(void) {
    volatile s32 sp20;
    volatile s32 sp1C;
    volatile s32 sp18;
    volatile s32 sp14;
    volatile s32 sp10;
    volatile s32 spC;
    volatile s32 sp8;

    sp20 = lbl_80386FA8;
    M2C_FIELD(lbl_80223B40, s32 *, 7) = (s32) lbl_80386FA8;
    sp10 = lbl_80386F9C;
    M2C_FIELD(lbl_80223B40, s32 *, 0x15) = (s32) lbl_80386F9C;
    sp1C = lbl_80386FA0;
    M2C_FIELD(lbl_80223B40, s32 *, 0x23) = (s32) lbl_80386FA0;
    sp14 = lbl_80386FA4;
    M2C_FIELD(lbl_80223B40, s32 *, 0x31) = (s32) lbl_80386FA4;
    sp18 = lbl_80386F98;
    M2C_FIELD(lbl_80223B40, s32 *, 0x3F) = (s32) lbl_80386F98;
    M2C_FIELD(lbl_80223B40, s32 *, 0x4D) = (s32) lbl_80386FA8;
    M2C_FIELD(lbl_80223B40, s32 *, 0x5B) = (s32) lbl_80386FA0;
    M2C_FIELD(lbl_80223B40, s32 *, 0x69) = (s32) lbl_80386F98;
    M2C_FIELD(lbl_80223B40, s32 *, 0x77) = (s32) lbl_80386FA4;
    M2C_FIELD(lbl_80223B40, s32 *, 0x85) = (s32) lbl_80386F9C;
    M2C_FIELD(lbl_80223B40, s32 *, 0x93) = (s32) lbl_80386FA8;
    spC = lbl_80386FB0;
    M2C_FIELD(lbl_80223B40, s32 *, 0xA1) = (s32) lbl_80386FB0;
    sp8 = lbl_80386FAC;
    M2C_FIELD(lbl_80223B40, s32 *, 0xAF) = (s32) lbl_80386FAC;
    M2C_FIELD(lbl_80223B40, s32 *, 0xBD) = (s32) lbl_80386FB0;
    M2C_FIELD(lbl_80223B40, s32 *, 0xCB) = (s32) lbl_80386FAC;
    M2C_FIELD(lbl_80223B40, s32 *, 0xD9) = (s32) lbl_80386FAC;
    M2C_FIELD(lbl_80223B40, s32 *, 0xE7) = (s32) lbl_80386FAC;
    M2C_FIELD(lbl_80223B40, s32 *, 0xF5) = (s32) lbl_80386FB0;
    M2C_FIELD(lbl_80223B40, s32 *, 0x103) = (s32) lbl_80386FB0;
    M2C_FIELD(lbl_80223B40, s32 *, 0x111) = (s32) lbl_80386FB0;
    M2C_FIELD(lbl_80223B40, s32 *, 0x11F) = (s32) lbl_80386FB0;
    M2C_FIELD(lbl_80223B40, s32 *, 0x12D) = (s32) lbl_80386FB0;
    M2C_FIELD(lbl_80223B40, s32 *, 0x13B) = (s32) lbl_80386FB0;
    M2C_FIELD(lbl_80223B40, s32 *, 0x149) = (s32) lbl_80386FB0;
    M2C_FIELD(lbl_80223B40, s32 *, 0x157) = (s32) lbl_80386FB0;
    M2C_FIELD(lbl_80223B40, s32 *, 0x165) = (s32) lbl_80386FB0;
    M2C_FIELD(lbl_80223B40, s32 *, 0x173) = (s32) lbl_80386FB0;
    M2C_FIELD(lbl_80223B40, s32 *, 0x181) = (s32) lbl_80386FB0;
    M2C_FIELD(lbl_80223B40, s32 *, 0x18F) = (s32) lbl_80386FB0;
    M2C_FIELD(lbl_80223B40, s32 *, 0x19D) = (s32) lbl_80386F98;
    return lbl_80386FB0;
}
