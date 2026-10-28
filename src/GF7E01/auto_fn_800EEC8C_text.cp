#include "types.h"

extern "C" {
extern "C" M2C_UNK fn_800D6B68(void *, void *, f32);           /* extern */
extern "C" M2C_UNK fn_800D6CA0(void *);                        /* extern */
extern "C" M2C_UNK fn_800D6D7C(void *, void *, s32);           /* extern */
extern "C" M2C_UNK fn_800D6DB4(void *);                        /* extern */
extern "C" M2C_UNK fn_800D7534(M2C_UNK *, f32, f32);           /* extern */
extern "C" M2C_UNK fn_800EE27C(void *);                        /* extern */
extern "C" M2C_UNK fn_8018898C(M2C_UNK *, M2C_UNK);            /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80212980;
__declspec(section ".data") extern M2C_UNK lbl_802FA0B0;
extern void *lbl_8038625C;
extern s32 lbl_80386260;
extern const f32 lbl_803898F0;
extern const f32 lbl_80389910;
}

class UnkClass {
public:
    virtual u32 v00();
    virtual u32 v04();
};

extern "C" void fn_800EEC8C(void *arg0) {
    f32 temp_f1;
    u8 temp_r0;
    u8 *temp_r3;
    void *temp_r4_2;
    u8 *var_r4;

    if (((UnkClass *) arg0)->v04() != 0U) {
        fn_800D6DB4(arg0);
        temp_r3 = M2C_FIELD(arg0, u8 **, 0x30);
        fn_800D6D7C(arg0, temp_r3 + 0x40, M2C_FIELD(temp_r3, s32 *, 0x38));
        fn_800D6D7C(arg0, lbl_8038625C, lbl_80386260);
        fn_800D6CA0(arg0);
        var_r4 = M2C_FIELD(arg0, u8 **, 4) + 0x6C;
        temp_r0 = M2C_FIELD(M2C_FIELD(var_r4 - 0x6C, u8 **, 0x6C), u8 *, 7);
        if (temp_r0 != 0) {
            var_r4 += temp_r0;
        } else {
            var_r4 = (u8 *) NULL;
        }
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0) = (f32) M2C_FIELD(var_r4, f32 *, 0);
        M2C_FIELD(&lbl_802FA0B0, f32 *, 4) = (f32) M2C_FIELD(var_r4, f32 *, 4);
        M2C_FIELD(&lbl_802FA0B0, f32 *, 8) = (f32) M2C_FIELD(var_r4, f32 *, 8);
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0xC) = (f32) lbl_803898F0;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x10) = (f32) M2C_FIELD(var_r4, f32 *, 0xC);
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14) = (f32) M2C_FIELD(var_r4, f32 *, 0x10);
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x18) = (f32) M2C_FIELD(var_r4, f32 *, 0x14);
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x1C) = (f32) lbl_803898F0;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x20) = (f32) M2C_FIELD(var_r4, f32 *, 0x18);
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x24) = (f32) M2C_FIELD(var_r4, f32 *, 0x1C);
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) = (f32) M2C_FIELD(var_r4, f32 *, 0x20);
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x2C) = (f32) lbl_803898F0;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x30) = (f32) M2C_FIELD(var_r4, f32 *, 0x24);
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x34) = (f32) M2C_FIELD(var_r4, f32 *, 0x28);
        temp_f1 = M2C_FIELD(var_r4, f32 *, 0x2C);
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x38) = temp_f1;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x3C) = (f32) lbl_80389910;
        fn_800D7534(&lbl_802FA0B0, temp_f1, lbl_803898F0);
        fn_8018898C(&lbl_80212980, 0);
        fn_800EE27C(arg0);
        temp_r4_2 = M2C_FIELD(arg0, void **, 4);
        fn_800D6B68(arg0, temp_r4_2, M2C_FIELD(temp_r4_2, f32 *, 0x188));
    }
}
