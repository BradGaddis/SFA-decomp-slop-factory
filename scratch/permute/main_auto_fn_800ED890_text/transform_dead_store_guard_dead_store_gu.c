#pragma ppc_unroll_factor_limit 1
#include "types.h"

M2C_UNK fn_800D6B68(void *, f32);                   /* extern */
M2C_UNK fn_800D6CA0(void *);                        /* extern */
M2C_UNK fn_800D6D7C(void *, void *, s32);           /* extern */
M2C_UNK fn_800D6DB4(void *);                        /* extern */
M2C_UNK fn_800ED308(void *, s32, f32, f32, f32);    /* extern */
extern M2C_UNK lbl_802152B0;
extern M2C_UNK lbl_802D2700;
extern M2C_UNK lbl_802FA2B0;
extern void *lbl_80385B10;
extern void *lbl_80386248;
extern s32 lbl_8038624C;
extern f32 lbl_80389864;
extern const f32 lbl_803898BC;
extern const f32 lbl_803898C8;

extern void *memcpy(...);
void fn_800ED890(void * __restrict arg0) {
    void *self = arg0;
    f32 temp_f0;
    M2C_UNK sp4;
    M2C_UNK *var_r30;
    M2C_UNK sp8;
    f32 temp_f0_2;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f31;
    f32 var_f1;
    s32 var_r29;
    u8 *temp_r3;
    void *temp_r3_2;
    u8 *temp_r4;
    void *temp_r4_2;
    u8 *temp_r4_3;

    if ((void *) lbl_80385B10 != NULL) {
        temp_r3 = (unsigned char *) (M2C_FIELD(self, void **, 4));
        temp_r3_2 = temp_r3 + 0x6C + M2C_FIELD(M2C_FIELD(temp_r3, u8 **, 0x6C), u8 *, 8);
        M2C_FIELD(temp_r3_2, f32 *, 0) = (f32) ((lbl_803898C8 * M2C_FIELD(lbl_80385B10, f32 *, 0xF0)) + M2C_FIELD(lbl_80385B10, f32 *, 0x100));
        M2C_FIELD(temp_r3_2, f32 *, 4) = (f32) ((lbl_803898C8 * M2C_FIELD(lbl_80385B10, f32 *, 0xF4)) + M2C_FIELD(lbl_80385B10, f32 *, 0x104));
        if (M2C_FIELD(temp_r3_2, f32 *, 4)) M2C_FIELD(temp_r3_2, f32 *, 8) = (f32) ((lbl_803898C8 * M2C_FIELD(lbl_80385B10, f32 *, 0xF8)) + M2C_FIELD(lbl_80385B10, f32 *, 0x108));
    } else {
        temp_r4 = (unsigned char *) (M2C_FIELD(self, void **, 4));
        temp_r4_2 = temp_r4 + 0x6C + M2C_FIELD(M2C_FIELD(temp_r4, u8 **, 0x6C), u8 *, 8);
        M2C_FIELD(temp_r4_2, f32 *, 0) = (f32) M2C_FIELD(&lbl_802D2700, f32 *, 0);
        M2C_FIELD(temp_r4_2, f32 *, 4) = (f32) M2C_FIELD(&lbl_802D2700, f32 *, 4);
        M2C_FIELD(temp_r4_2, f32 *, 8) = (f32) M2C_FIELD(&lbl_802D2700, f32 *, 8);
    }
    fn_800D6DB4(self);
    temp_r4_3 = (unsigned char *) (M2C_FIELD(self, void **, 0x3C));
    fn_800D6D7C(self, temp_r4_3 + 0x40, M2C_FIELD(temp_r4_3, s32 *, 0x38));
    fn_800D6D7C(self, lbl_80386248, lbl_8038624C);
    fn_800D6CA0(self);
    var_f1 = lbl_80389864;
    temp_f0 = (M2C_FIELD(&lbl_802FA2B0, f32 *, 8) * M2C_FIELD(&lbl_802FA2B0, f32 *, 8)) + ((M2C_FIELD(&lbl_802FA2B0, f32 *, 0) * M2C_FIELD(&lbl_802FA2B0, f32 *, 0)) + var_f1);
    if (temp_f0 != var_f1) {
        var_f1 = (f32) __frsqrte(temp_f0);
    }
    temp_f31 = M2C_FIELD(&lbl_802FA2B0, f32 *, 8) * var_f1;
    temp_f29 = M2C_FIELD(&lbl_802FA2B0, f32 *, 0) * var_f1;
    M2C_STRUCT_COPY((s32) &sp4 + 4, (s32) (&lbl_802152B0 - 4) + 4, 0x160);
    temp_f30 = -temp_f31;
    var_r30 = &sp8;
    var_r29 = 0;
    do {
        temp_f0_2 = M2C_FIELD(var_r30, f32 *, 4);
        temp_f2 = M2C_FIELD(var_r30, f32 *, 0);
        fn_800ED308(self, M2C_FIELD(var_r30, s32 *, 0xC), (temp_f29 * temp_f2) + (temp_f31 * temp_f0_2), (temp_f30 * temp_f2) + (temp_f29 * temp_f0_2), M2C_FIELD(var_r30, f32 *, 8));
        var_r29 += 1;
        var_r30 += 0x10;
    } while (var_r29 < 0x16);
    fn_800D6B68(self, lbl_803898BC);
}
