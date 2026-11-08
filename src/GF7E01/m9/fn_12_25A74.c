#include "types.h"

extern u8 lbl_802A2B60[];
extern const f32 lbl_12_rodata_D54;
extern const f64 lbl_12_rodata_D60;
extern const f32 lbl_12_rodata_EB8;
extern const f32 lbl_12_rodata_E6C;
extern void fn_80162610(s32);
extern void fn_8001FD28(void *);
extern void fn_80177900(s32, s32);
extern void fn_8016106C(s32, s32);
extern void fn_8009338C(u32, void *, s16, void *, u32, f32);
extern void fn_80016D70(s32, void *, f32);
extern void fn_8001FCF0(void *);

void fn_12_25A74(u8 *self) {
    f32 f28;
    f32 f30;
    f32 f31;
    u8 *p;
    s32 i;

    if (*(u16 *) (lbl_802A2B60 + 0x14A) & 0x100) {
        return;
    }
    fn_80162610(1);
    if (*(u32 *) (self + 0x16C) == 0) {
        return;
    }
    if (*(u32 *) (self + 0x168) == 0) {
        return;
    }
    if (*(s16 *) (self + 0x14A) == 1) {
        return;
    }
    fn_8001FD28(self);
    fn_80177900(1, 0);
    fn_8016106C(0x164D, 2);
    fn_8009338C(0x164D, self + 0x114, 0xE,
                (void *) (*(u32 *) (self + 0x16C) + 0x38),
                *(u32 *) (self + 0x168) + 0x38, lbl_12_rodata_D54);
    fn_80177900(1, 2);
    fn_80016D70(0x1654, (void *) (*(u32 *) (self + 0x170) + 0x278),
                lbl_12_rodata_D54);
    fn_8001FCF0(self);
    if (*(s16 *) (self + 0x19A) != 3) {
        return;
    }
    fn_8016106C(0x164D, 3);
    f28 = lbl_12_rodata_E6C;
    f30 = __fres(lbl_12_rodata_EB8);
    f31 = lbl_12_rodata_D54;
    p = self + 0xC;
    for (i = 3; i < *(s16 *) (self + 0x198); i += 4) {
        fn_8009338C(0x164D, self + 0x114, 0xE,
                    (void *) (*(u32 *) (p + 0x174) + 0x38),
                    *(u32 *) (self + 0x168) + 0x38,
                    f28 * (f31 - (f32) i * f30));
        p += 0x10;
    }
}
