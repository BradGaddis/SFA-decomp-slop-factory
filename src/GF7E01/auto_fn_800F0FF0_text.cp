#include "types.h"

class SfaBase {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
};


M2C_UNK fn_800D6B68(void *, void *, f32);           /* extern */
M2C_UNK fn_800D6CA0(void *);                        /* extern */
M2C_UNK fn_800D6D7C(void *, void *, s32);           /* extern */
M2C_UNK fn_800D6DB4();                              /* extern */
M2C_UNK fn_800D7534();                              /* extern */
M2C_UNK fn_8015D8DC(void *, f32, f32, f32);         /* extern */
M2C_UNK fn_8018898C(M2C_UNK *, M2C_UNK);            /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802FA0B0;
extern void *lbl_80386274;
extern s32 lbl_80386278;
extern const f32 lbl_80389940;
extern const f32 lbl_8038994C;

extern "C" void fn_800F0FF0(void *arg0) {
    f32 temp_f1;
    u8 temp_r0;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r4;
    void *temp_r4_2;
    void *var_r4;
    void *p;

    fn_800D6DB4();
    temp_r4 = M2C_FIELD(arg0, void **, 0x20);
    fn_800D6D7C(arg0, (u8 *) temp_r4 + 0x40, M2C_FIELD(temp_r4, s32 *, 0x38));
    fn_800D6D7C(arg0, lbl_80386274, lbl_80386278);
    fn_800D6CA0(arg0);
    temp_r3 = M2C_FIELD(arg0, void **, 4);
    p = (u8 *) temp_r3 + 0x6C;
    temp_r0 = M2C_FIELD(M2C_FIELD(temp_r3, void **, 0x6C), u8 *, 7);
    if (temp_r0 != 0) {
        var_r4 = (u8 *) p + temp_r0;
    } else {
        var_r4 = NULL;
    }
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0) = (f32) M2C_FIELD(var_r4, f32 *, 0);
    M2C_FIELD(&lbl_802FA0B0, f32 *, 4) = (f32) M2C_FIELD(var_r4, f32 *, 4);
    M2C_FIELD(&lbl_802FA0B0, f32 *, 8) = (f32) M2C_FIELD(var_r4, f32 *, 8);
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0xC) = (f32) lbl_80389940;
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x10) = (f32) M2C_FIELD(var_r4, f32 *, 0xC);
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14) = (f32) M2C_FIELD(var_r4, f32 *, 0x10);
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x18) = (f32) M2C_FIELD(var_r4, f32 *, 0x14);
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x1C) = (f32) lbl_80389940;
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x20) = (f32) M2C_FIELD(var_r4, f32 *, 0x18);
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x24) = (f32) M2C_FIELD(var_r4, f32 *, 0x1C);
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) = (f32) M2C_FIELD(var_r4, f32 *, 0x20);
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x2C) = (f32) lbl_80389940;
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x30) = (f32) M2C_FIELD(var_r4, f32 *, 0x24);
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x34) = (f32) M2C_FIELD(var_r4, f32 *, 0x28);
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x38) = (f32) M2C_FIELD(var_r4, f32 *, 0x2C);
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x3C) = (f32) lbl_8038994C;
    temp_r3_2 = M2C_FIELD(arg0, void **, 4);
    temp_f1 = M2C_FIELD(temp_r3_2, f32 *, 0xE8);
    fn_8015D8DC(temp_r3_2, temp_f1, temp_f1, temp_f1);
    fn_800D7534();
    fn_8018898C(&lbl_802FA0B0, 0);
    ((SfaBase *) arg0)->v2C();
    temp_r4_2 = M2C_FIELD(arg0, void **, 4);
    fn_800D6B68(arg0, temp_r4_2, M2C_FIELD(temp_r4_2, f32 *, 0x188));
}
